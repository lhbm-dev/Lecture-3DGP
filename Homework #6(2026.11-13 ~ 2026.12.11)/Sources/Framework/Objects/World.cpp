/**
 * @file
 * @brief 엔티티·카메라·광원의 관리와 월드 생명주기 및 렌더링 실행 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World.hpp"

#include <utility>

#include "../Content/ModelAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "../Graphics/Camera.hpp"
#include "../Graphics/DirectionalLight.hpp"
#include "../Graphics/GPUCommandBuffer.hpp"
#include "../Graphics/GPUConstants.hpp"
#include "../Graphics/GPUTarget.hpp"
#include "../Graphics/MeshRenderer.hpp"
#include "../Graphics/PointLight.hpp"
#include "../Graphics/RenderSubsystem.hpp"

#include "Entity.hpp"
#include "Transform.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 카메라 뷰포트와 시저 사각형, 렌더 타깃 경계의 교집합으로 클리어 영역을 계산합니다.
		 * @param[in] viewport 카메라 뷰포트
		 * @param[in] scissor 카메라 시저 사각형
		 * @param[in] targetBounds 활성 렌더 타깃 경계
		 * @return 유효한 클리어 영역 사각형
		 */
		[[nodiscard]] D3D12_RECT ComputeClearRect(
			const D3D12_VIEWPORT& viewport,
			const D3D12_RECT&     scissor,
			const D3D12_RECT&     targetBounds) noexcept
		{
			const F32 targetWidth = static_cast<F32>(targetBounds.right);
			const F32 targetHeight = static_cast<F32>(targetBounds.bottom);
			return {
				std::max(scissor.left, static_cast<LONG>(std::floor(std::clamp(viewport.TopLeftX, 0.0f, targetWidth)))),
				std::max(scissor.top, static_cast<LONG>(std::floor(std::clamp(viewport.TopLeftY, 0.0f, targetHeight)))),
				std::min(
					scissor.right,
					static_cast<LONG>(std::ceil(std::clamp(viewport.TopLeftX + viewport.Width, 0.0f, targetWidth)))),
				std::min(
					scissor.bottom,
					static_cast<LONG>(std::ceil(std::clamp(viewport.TopLeftY + viewport.Height, 0.0f, targetHeight))))
			};
		}

		/**
		 * @brief 월드 광원의 셰이더 조명 상수를 구성합니다.
		 * @param[in] view 점광원 위치를 뷰 공간으로 변환할 행렬
		 * @param[in] mainLight 주 방향광, 없으면 기본 조명 값 사용
		 * @param[in] pointLights 등록된 점광원 목록
		 * @return 구성된 조명 상수
		 */
		[[nodiscard]] LightingConstants BuildLightingConstants(
			const Matrix4x4<F32>& view,
			const DirectionalLight* mainLight,
			std::span<PointLight* const> pointLights) noexcept
		{
			LightingConstants constants{};

			if (mainLight)
			{
				constants.lightDirection = mainLight->GetDirection();
				constants.lightIntensity = mainLight->GetIntensity();
				constants.lightColor = mainLight->GetColor();
				constants.ambientLightColor = mainLight->GetAmbientColor();
			}

			for (const PointLight* light : pointLights)
			{
				const Entity* owner = light->GetOwner();
				const bool    isActive = light->IsEnabled() && !light->IsDestroyed() &&
				                         owner->IsEnabled() && !owner->IsDestroyed();
				if (!isActive)
				{
					continue;
				}

				const F32 range = light->GetRange();
				if (range <= 0.0f || light->GetIntensity() <= 0.0f)
				{
					continue;
				}

				constants.pointLights[constants.pointLightCount] = {
					.position = view.MultiplyPoint(light->GetPosition()),
					.range = range,
					.color = light->GetEffectiveColor()
				};
				++constants.pointLightCount;

				if (constants.pointLightCount == LightingConstants::MAX_POINT_LIGHT_COUNT)
				{
					break;
				}
			}

			return constants;
		}
	}

	template <class TCallback>
	void World::ForEachEntity(TCallback callback)
	{
		const USize count = entities.size();
		for (USize index = 0; index < count && IsEntered(); ++index)
		{
			Entity& entity = *entities[index];
			if (!entity.IsDestroyed())
			{
				callback(entity);
			}
		}
	}

	bool World::Enter(SystemContext& context)
	{
		if (state != State::IDLE)
		{
			return false;
		}

		this->context = &context;
		state = State::ENTER;
		OnEnter(context);

		if (state != State::ENTER)
		{
			return false;
		}

		EnterComplete();
		return true;
	}

	void World::EnterComplete()
	{
		state = State::ENTER_COMPLETE;
	}

	void World::AttachToSubsystem(WorldSubsystem* subsystem) noexcept
	{
		ASSERT_FMT(subsystem && !worldSubsystem, "월드는 유효한 서브시스템에 한 번만 등록할 수 있습니다.");

		worldSubsystem = subsystem;
	}

	bool World::IsRegisteredWith(const WorldSubsystem* subsystem) const noexcept
	{
		return subsystem && worldSubsystem == subsystem;
	}

	SystemContext& World::GetSystemContext() const noexcept
	{
		ASSERT_FMT(context, "World has no system context.");

		return *context;
	}

	void World::EarlyUpdate()
	{
		if (IsEntered())
		{
			DestroyEntities();
		}
	}

	void World::FixedUpdate()
	{
		UpdateEntities(&World::OnFixedUpdate, &Entity::FixedUpdate);
	}

	void World::Update()
	{
		UpdateEntities(&World::OnUpdate, &Entity::Update);
	}

	void World::LateUpdate()
	{
		UpdateEntities(&World::OnLateUpdate, &Entity::LateUpdate);
	}

	void World::PreRender(SystemContext& context)
	{
		if (IsEntered())
		{
			RenderEntities(&Entity::PreRender, context);
		}
	}

	void World::Render(SystemContext& context)
	{
		if (!IsEntered())
		{
			return;
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		// 렌더 콜백에서 카메라를 활성화하거나 비활성화할 수 있습니다.
		const auto cameras = activeCameras;
		for (const Camera* activeCamera : cameras)
		{
			ASSERT_FMT(activeCamera, "활성화된 카메라가 nullptr입니다.");

			if (!IsEntered())
			{
				break;
			}

			if (!activeCamera->IsEnabled() || activeCamera->IsDestroyed())
			{
				continue;
			}

			const Entity* owner = activeCamera->GetOwner();
			ASSERT_FMT(owner, "활성화된 카메라의 소유자가 nullptr입니다.");

			if (!owner->IsEnabled() || owner->IsDestroyed())
			{
				continue;
			}

			if (commandBuffer.GetActiveTargetFormat() == DXGI_FORMAT_UNKNOWN)
			{
				LOG_ERROR("카메라를 적용하기 전에 렌더 타깃을 설정해야 합니다.");
				continue;
			}

			const auto& viewport = activeCamera->GetViewport();
			const auto& scissor = activeCamera->GetScissorRect();
			if (viewport.Width <= 0.0f || viewport.Height <= 0.0f)
			{
				continue;
			}

			const D3D12_RECT clearRect =
				ComputeClearRect(viewport, scissor, commandBuffer.GetActiveTargetBounds());
			if (clearRect.left >= clearRect.right || clearRect.top >= clearRect.bottom)
			{
				continue;
			}

			const CameraConstants cameraConstants{
				.view = activeCamera->GetViewMatrix(),
				.projection = activeCamera->GetProjectionMatrix()
			};

			if (auto uploaded = commandBuffer.SetGraphicsConstants(cameraConstants); !uploaded)
			{
				LOG_ERROR("월드의 카메라 상수 설정에 실패했습니다: {}", uploaded.error());
				continue;
			}

			const LightingConstants lightingConstants =
				BuildLightingConstants(cameraConstants.view, GetMainLight(), activePointLights);

			if (auto uploaded = commandBuffer.SetGraphicsConstants(lightingConstants); !uploaded)
			{
				LOG_ERROR("월드의 조명 상수 설정에 실패했습니다: {}", uploaded.error());
				continue;
			}

			commandBuffer.SetViewport(viewport);
			commandBuffer.SetScissorRect(scissor);
			const auto& clearColor = activeCamera->GetClearColor();
			const F32   color[]{ clearColor.GetR(), clearColor.GetG(), clearColor.GetB(), clearColor.GetA() };
			commandBuffer.ClearRenderTarget(color, clearRect);
			commandBuffer.ClearDepthStencil(GPUTarget::DEPTH_CLEAR_VALUE, clearRect);

			const BoundingFrustum  FRUSTUM = Camera::CreateFrustum(cameraConstants.view, cameraConstants.projection);
			const BoundingFrustum* previousFrustum = std::exchange(renderFrustum, &FRUSTUM);
			RenderEntities(&Entity::Render, context);
			renderFrustum = previousFrustum;
#ifdef _DEBUG
			RenderEntities(&Entity::DrawGizmos, context);
#endif
		}
	}

	const BoundingFrustum* World::GetRenderFrustum() const noexcept
	{
		return renderFrustum;
	}

	void World::PostRender(SystemContext& context)
	{
		if (IsEntered())
		{
			RenderEntities(&Entity::PostRender, context);
		}
	}

	bool World::Exit() noexcept
	{
		if (state != State::ENTER && state != State::ENTER_COMPLETE)
		{
			return false;
		}

		state = State::EXIT;
		return true;
	}

	void World::ExitComplete()
	{
		if (state != State::EXIT)
		{
			return;
		}

		state = State::EXIT_COMPLETE;
		OnExit(GetSystemContext());
		ClearEntities();
		state = State::IDLE;
	}

	void World::UpdateEntities(WorldCallback worldCallback, EntityCallback entityCallback)
	{
		ASSERT_FMT(worldCallback, "worldCallback이 nullptr입니다.");
		ASSERT_FMT(entityCallback, "entityCallback이 nullptr입니다.");

		if (!IsEntered())
		{
			return;
		}

		DestroyEntities();
		if (!IsEntered())
		{
			return;
		}

		(this->*worldCallback)(GetSystemContext());
		ForEachEntity(
			[entityCallback](Entity& entity)
			{
				(entity.*entityCallback)();
			});
	}

	void World::RenderEntities(RenderCallback callback, SystemContext& context)
	{
		ASSERT_FMT(callback, "callback이 비어 있습니다.");

		ForEachEntity(
			[callback, &context](Entity& entity)
			{
				(entity.*callback)(context);
			});
	}

	Entity* World::Instantiate()
	{
		ASSERT_FMT(IsEntered(), "진입하지 않은 월드에는 엔티티를 추가할 수 없습니다.");

		auto    entity = std::make_unique<Entity>(this);
		Entity* result = entity.get();
		entities.push_back(std::move(entity));
		result->AddComponent<Transform>();
		return result;
	}

	Entity* World::Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation)
	{
		return Instantiate(position, rotation, nullptr);
	}

	Entity* World::Instantiate(const Vector3D<F32>& position)
	{
		Entity* entity = Instantiate();
		entity->GetTransform()->SetLocalPosition(position);
		return entity;
	}

	Entity* World::Instantiate(const Quaternion<F32>& rotation)
	{
		Entity* entity = Instantiate();
		entity->GetTransform()->SetLocalRotation(rotation);
		return entity;
	}

	Entity* World::Instantiate(Transform* parent)
	{
		Entity* entity = Instantiate();
		entity->GetTransform()->SetParent(parent);
		return entity;
	}

	Entity* World::Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation, Transform* parent)
	{
		Entity*    entity = Instantiate(parent);
		Transform* transform = entity->GetTransform();
		transform->SetLocalPosition(position);
		transform->SetLocalRotation(rotation);
		return entity;
	}

	Entity* World::Instantiate(const ModelAsset* model)
	{
		return Instantiate(model, static_cast<Transform*>(nullptr));
	}

	Entity* World::Instantiate(const ModelAsset* model, const Vector3D<F32>& position, const Quaternion<F32>& rotation)
	{
		return Instantiate(model, position, rotation, nullptr);
	}

	Entity* World::Instantiate(const ModelAsset* model, const Vector3D<F32>& position)
	{
		Entity* entity = Instantiate(model);
		if (entity)
		{
			entity->GetTransform()->SetLocalPosition(position);
		}

		return entity;
	}

	Entity* World::Instantiate(const ModelAsset* model, const Quaternion<F32>& rotation)
	{
		Entity* entity = Instantiate(model);
		if (entity)
		{
			entity->GetTransform()->SetLocalRotation(rotation);
		}

		return entity;
	}

	Entity* World::Instantiate(const ModelAsset* modelAsset, Transform* parent)
	{
		ASSERT_FMT(modelAsset, "인스턴스화할 모델이 nullptr입니다.");

		const ModelAsset& model = *modelAsset;

		const std::span<const Submodel> submodels = model.GetSubmodels();
		if (submodels.empty())
		{
			LOG_ERROR("모델에 서브모델이 없습니다: {}", model.GetName());
			return nullptr;
		}

		for (const Submodel& submodel : submodels)
		{
			if ((submodel.mesh != nullptr) != (submodel.material != nullptr))
			{
				LOG_ERROR("모델 노드의 메시와 머티리얼은 함께 지정해야 합니다: {}", submodel.name);
				return nullptr;
			}
		}

		std::vector<Entity*>    nodeObjects(submodels.size(), nullptr);
		std::vector<Transform*> nodeTransforms(submodels.size(), nullptr);
		for (USize index = 0; index < submodels.size(); ++index)
		{
			const Submodel& node = submodels[index];

			Entity* entity = Instantiate();
			entity->SetName(index == 0 ? model.GetName() : std::string_view(node.name));

			Transform* transform = entity->GetTransform();
			if (node.parentIndex >= 0 && static_cast<USize>(node.parentIndex) < index)
			{
				transform->SetParent(nodeTransforms[static_cast<USize>(node.parentIndex)]);
			}
			else if (parent)
			{
				transform->SetParent(parent);
			}

			transform->SetLocalPosition(node.localPosition);
			transform->SetLocalRotation(node.localRotation);
			transform->SetLocalScale(node.localScale);

			if (node.mesh && node.material)
			{
				MeshRenderer* renderer = entity->AddComponent<MeshRenderer>();
				renderer->SetMesh(node.mesh);
				renderer->SetMaterial(node.material);
			}

			nodeObjects[index] = entity;
			nodeTransforms[index] = transform;
		}

		return nodeObjects.front();
	}

	Entity* World::Instantiate(
		const ModelAsset*      model,
		const Vector3D<F32>&   position,
		const Quaternion<F32>& rotation,
		Transform*             parent)
	{
		Entity* entity = Instantiate(model, parent);
		if (entity)
		{
			Transform* transform = entity->GetTransform();
			transform->SetLocalPosition(position);
			transform->SetLocalRotation(rotation);
		}

		return entity;
	}

	void World::Destroy(Entity* entity) noexcept
	{
		ASSERT_FMT(entity, "삭제할 엔티티가 nullptr입니다.");

		entity->Destroy();
	}

	void World::DestroyEntities()
	{
		if (!IsEntered())
		{
			return;
		}

		const auto destroyedCount = std::ranges::count_if(
			entities,
			[](const auto& entity)
			{
				return entity->IsDestroyed();
			});
		if (destroyedCount == 0)
		{
			return;
		}

		std::vector<std::unique_ptr<Entity>> destroyed;
		destroyed.reserve(static_cast<USize>(destroyedCount));

		USize remainingCount = 0;
		for (USize index = 0; index < entities.size(); ++index)
		{
			if (entities[index]->IsDestroyed())
			{
				destroyed.push_back(std::move(entities[index]));
			}
			else
			{
				if (remainingCount != index)
				{
					entities[remainingCount] = std::move(entities[index]);
				}

				++remainingCount;
			}
		}

		entities.resize(remainingCount);
	}

	void World::ClearEntities()
	{
		if (entities.empty())
		{
			activeCameras.clear();
			activeLights.clear();
			activePointLights.clear();
			return;
		}

		std::vector<std::unique_ptr<Entity>> removing = std::move(entities);
		entities.clear();

		for (const auto& entity : removing)
		{
			entity->Destroy();
		}

		for (auto& entity : removing | std::views::reverse)
		{
			entity.reset();
		}

		activeCameras.clear();
		activeLights.clear();
		activePointLights.clear();
	}

	void World::AddCamera(Camera* camera)
	{
		ASSERT_FMT(camera, "등록할 카메라가 nullptr입니다.");

		if (camera && std::ranges::find(activeCameras, camera) == activeCameras.end())
		{
			activeCameras.push_back(camera);
		}
	}

	void World::RemoveCamera(const Camera* camera)
	{
		ASSERT_FMT(camera, "등록 해제할 카메라가 nullptr입니다.");

		std::erase(activeCameras, camera);
	}

	void World::AddDirectionalLight(DirectionalLight* light)
	{
		ASSERT_FMT(light, "등록할 라이트가 nullptr입니다.");

		if (light && std::ranges::find(activeLights, light) == activeLights.end())
		{
			activeLights.push_back(light);
		}
	}

	void World::RemoveDirectionalLight(const DirectionalLight* light)
	{
		ASSERT_FMT(light, "등록 해제할 라이트가 nullptr입니다.");

		std::erase(activeLights, light);
	}

	void World::AddPointLight(PointLight* light)
	{
		ASSERT_FMT(light, "등록할 점광원이 nullptr입니다.");

		if (!light || std::ranges::find(activePointLights, light) != activePointLights.end())
		{
			return;
		}

		activePointLights.push_back(light);
	}

	void World::RemovePointLight(const PointLight* light)
	{
		ASSERT_FMT(light, "등록 해제할 점광원이 nullptr입니다.");

		std::erase(activePointLights, light);
	}

	DirectionalLight* World::GetMainLight() noexcept
	{
		for (DirectionalLight* light : activeLights)
		{
			if (light && light->IsEnabled() && !light->IsDestroyed())
			{
				const Entity* owner = light->GetOwner();
				if (owner->IsEnabled() && !owner->IsDestroyed())
				{
					return light;
				}
			}
		}

		return nullptr;
	}

	const DirectionalLight* World::GetMainLight() const noexcept
	{
		for (const DirectionalLight* light : activeLights)
		{
			if (light && light->IsEnabled() && !light->IsDestroyed())
			{
				const Entity* owner = light->GetOwner();
				if (owner->IsEnabled() && !owner->IsDestroyed())
				{
					return light;
				}
			}
		}

		return nullptr;
	}

	std::vector<std::unique_ptr<Entity>> World::ExtractPersistentEntities()
	{
		const auto shouldPersist = [](const Transform* node)
		{
			for (; node; node = node->GetParent())
			{
				if (node->GetOwner()->ShouldDontDestoryOnLoad())
				{
					return true;
				}
			}

			return false;
		};

		std::vector<std::unique_ptr<Entity>> extracted;
		for (auto& entity : entities)
		{
			Transform* transform = entity->GetTransform();
			if (entity->IsDestroyed() || !shouldPersist(transform))
			{
				continue;
			}

			if (const Transform* parent = transform->GetParent(); parent && !shouldPersist(parent))
			{
				const auto position = transform->GetWorldPosition();
				const auto rotation = transform->GetWorldRotation();
				const auto scale = transform->GetWorldScale();
				transform->SetParent(nullptr);
				transform->SetLocalPosition(position);
				transform->SetLocalRotation(rotation);
				transform->SetLocalScale(scale);
			}

			for (Component* component : entity->GetComponents())
			{
				if (auto* camera = dynamic_cast<Camera*>(component))
				{
					RemoveCamera(camera);
				}

				if (auto* light = dynamic_cast<DirectionalLight*>(component))
				{
					RemoveDirectionalLight(light);
				}

				if (auto* light = dynamic_cast<PointLight*>(component))
				{
					RemovePointLight(light);
				}
			}

			extracted.push_back(std::move(entity));
		}

		std::erase_if(
			entities,
			[](const auto& entity)
			{
				return !entity;
			});
		return extracted;
	}

	void World::AdoptEntities(std::vector<std::unique_ptr<Entity>>&& adopted)
	{
		for (std::unique_ptr<Entity>& entity : adopted)
		{
			if (!entity)
			{
				continue;
			}

			entity->world = this;
			for (Component* component : entity->GetComponents())
			{
				if (!component->IsEnabled() || component->IsDestroyed())
				{
					continue;
				}

				if (auto* camera = dynamic_cast<Camera*>(component))
				{
					AddCamera(camera);
				}

				if (auto* light = dynamic_cast<DirectionalLight*>(component))
				{
					AddDirectionalLight(light);
				}

				if (auto* light = dynamic_cast<PointLight*>(component))
				{
					AddPointLight(light);
				}
			}

			entities.push_back(std::move(entity));
		}
	}

	Entity* World::FindEntityByName(std::string_view name) noexcept
	{
		for (const std::unique_ptr<Entity>& entity : entities)
		{
			if (!entity->IsDestroyed() && entity->GetName() == name)
			{
				return entity.get();
			}
		}

		return nullptr;
	}

	const Entity* World::FindEntityByName(std::string_view name) const noexcept
	{
		for (const std::unique_ptr<Entity>& entity : entities)
		{
			if (!entity->IsDestroyed() && entity->GetName() == name)
			{
				return entity.get();
			}
		}

		return nullptr;
	}

	std::vector<Entity*> World::FindEntitiesByName(std::string_view name)
	{
		std::vector<Entity*> result;
		for (const std::unique_ptr<Entity>& entity : entities)
		{
			if (!entity->IsDestroyed() && entity->GetName() == name)
			{
				result.push_back(entity.get());
			}
		}

		return result;
	}

	std::vector<const Entity*> World::FindEntitiesByName(std::string_view name) const
	{
		std::vector<const Entity*> result;
		for (const std::unique_ptr<Entity>& entity : entities)
		{
			if (!entity->IsDestroyed() && entity->GetName() == name)
			{
				result.push_back(entity.get());
			}
		}

		return result;
	}

	Entity* World::FindEntityByTag(std::string_view tag) noexcept
	{
		for (const std::unique_ptr<Entity>& entity : entities)
		{
			if (!entity->IsDestroyed() && entity->CompareTag(tag))
			{
				return entity.get();
			}
		}

		return nullptr;
	}

	const Entity* World::FindEntityByTag(std::string_view tag) const noexcept
	{
		for (const std::unique_ptr<Entity>& entity : entities)
		{
			if (!entity->IsDestroyed() && entity->CompareTag(tag))
			{
				return entity.get();
			}
		}

		return nullptr;
	}

	std::vector<Entity*> World::FindEntitiesByTag(std::string_view tag)
	{
		std::vector<Entity*> result;
		for (const std::unique_ptr<Entity>& entity : entities)
		{
			if (!entity->IsDestroyed() && entity->CompareTag(tag))
			{
				result.push_back(entity.get());
			}
		}

		return result;
	}

	std::vector<const Entity*> World::FindEntitiesByTag(std::string_view tag) const
	{
		std::vector<const Entity*> result;
		for (const std::unique_ptr<Entity>& entity : entities)
		{
			if (!entity->IsDestroyed() && entity->CompareTag(tag))
			{
				result.push_back(entity.get());
			}
		}

		return result;
	}
}
