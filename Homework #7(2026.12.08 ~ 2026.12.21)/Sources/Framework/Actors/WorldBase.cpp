/**
 * @file
 * @brief 액터·카메라·광원의 관리와 월드 생명주기 및 렌더링 실행 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "WorldBase.hpp"

#include "../Content/ModelAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "../Graphics/Camera.hpp"
#include "../Graphics/GPUCommandBuffer.hpp"
#include "../Graphics/GPUConstants.hpp"
#include "../Graphics/GPUTarget.hpp"
#include "../Graphics/LightBase.hpp"
#include "../Graphics/MeshRenderer.hpp"
#include "../Graphics/RenderSubsystem.hpp"
#include "../Graphics/TrailRenderer.hpp"

#include "Actor.hpp"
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
	}

	template <class TCallback>
	void WorldBase::ForEachActor(TCallback callback)
	{
		const USize count = actors.size();
		for (USize index = 0; index < count && IsEntered(); ++index)
		{
			Actor& actor = *actors[index];
			if (!actor.IsDestroyed())
			{
				callback(actor);
			}
		}
	}

	bool WorldBase::Enter(SystemContext& context)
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

	void WorldBase::EnterComplete()
	{
		state = State::ENTER_COMPLETE;
	}

	void WorldBase::AttachToSubsystem(WorldSubsystem* subsystem) noexcept
	{
		ASSERT_FMT(subsystem && !worldSubsystem, "월드는 유효한 서브시스템에 한 번만 등록할 수 있습니다.");

		worldSubsystem = subsystem;
	}

	bool WorldBase::IsRegisteredWith(const WorldSubsystem* subsystem) const noexcept
	{
		return subsystem && worldSubsystem == subsystem;
	}

	SystemContext& WorldBase::GetSystemContext() const noexcept
	{
		ASSERT_FMT(context, "WorldBase has no system context.");

		return *context;
	}

	void WorldBase::EarlyUpdate()
	{
		if (IsEntered())
		{
			DestroyActors();
		}
	}

	void WorldBase::FixedUpdate()
	{
		UpdateActors(&WorldBase::OnFixedUpdate, &Actor::FixedUpdate);
	}

	void WorldBase::Update()
	{
		UpdateActors(&WorldBase::OnUpdate, &Actor::Update);
	}

	void WorldBase::LateUpdate()
	{
		UpdateActors(&WorldBase::OnLateUpdate, &Actor::LateUpdate);
	}

	void WorldBase::PreRender(SystemContext& context)
	{
		if (IsEntered())
		{
			RenderActors(&Actor::PreRender, context);
		}
	}

	void WorldBase::Render(SystemContext& context)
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
		if (cameras.empty())
		{
			return;
		}

		const auto shadowViewProjection = renderSubsystem->RenderDirectionalShadowMap(context, *this);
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

			const Actor* owner = activeCamera->GetOwner();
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

			const auto cameraUploaded = commandBuffer.SetGraphicsConstants(cameraConstants);
			if (!cameraUploaded)
			{
				LOG_ERROR("월드의 카메라 상수 설정에 실패했습니다: {}", cameraUploaded.error());
				continue;
			}

			const auto lightsUploaded = renderSubsystem->BindLights(
				cameraConstants.view,
				GetLights(),
				activeCamera->IsDirectionalShadowsEnabled() ? shadowViewProjection : std::nullopt);
			if (!lightsUploaded)
			{
				LOG_ERROR("월드의 조명 상수 설정에 실패했습니다: {}", lightsUploaded.error());
				continue;
			}

			const F32 BLUR_STRENGTH = activeCamera->GetEdgeBlurStrength();
			const bool APPLY_BLUR = BLUR_STRENGTH > 0.0f && renderSubsystem->BeginEdgeBlur(context);

			commandBuffer.SetViewport(viewport);
			commandBuffer.SetScissorRect(scissor);
			const auto& clearColor = activeCamera->GetClearColor();
			const F32   color[]{ clearColor.GetR(), clearColor.GetG(), clearColor.GetB(), clearColor.GetA() };
			commandBuffer.ClearRenderTarget(color, clearRect);
			commandBuffer.ClearDepthStencil(GPUTarget::DEPTH_CLEAR_VALUE, clearRect);

			const BoundingFrustum  FRUSTUM = Camera::CreateFrustum(cameraConstants.view, cameraConstants.projection);
			const BoundingFrustum* previousFrustum = std::exchange(renderFrustum, &FRUSTUM);
			const Camera*          previousCamera = std::exchange(renderCamera, activeCamera);
			RenderActors(&Actor::Render, context);
			TrailRenderer::DrawWorld(*this, context);
			OnRenderTransparent(context);
			if (APPLY_BLUR)
			{
				renderSubsystem->EndEdgeBlur(clearRect, BLUR_STRENGTH);
				commandBuffer.SetViewport(viewport);
				commandBuffer.SetScissorRect(scissor);
			}

			OnRenderOverlay(context);
#ifdef _DEBUG
			if (activeCamera->GetProjectionType() != CameraProjectionType::ORTHOGRAPHIC)
			{
				RenderActors(&Actor::DrawGizmos, context);
			}
#endif
			renderCamera = previousCamera;
			renderFrustum = previousFrustum;
		}
	}

	const BoundingFrustum* WorldBase::GetRenderFrustum() const noexcept
	{
		return renderFrustum;
	}

	const Camera* WorldBase::GetRenderCamera() const noexcept
	{
		return renderCamera;
	}

	void WorldBase::PostRender(SystemContext& context)
	{
		if (!IsEntered())
		{
			return;
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		const D3D12_RECT  bounds = commandBuffer.GetActiveTargetBounds();
		if (bounds.right > bounds.left && bounds.bottom > bounds.top)
		{
			const CD3DX12_VIEWPORT fullViewport(
				static_cast<F32>(bounds.left),
				static_cast<F32>(bounds.top),
				static_cast<F32>(bounds.right - bounds.left),
				static_cast<F32>(bounds.bottom - bounds.top));
			commandBuffer.SetViewport(fullViewport);
			commandBuffer.SetScissorRect(bounds);
		}

		RenderActors(&Actor::PostRender, context);
	}

	bool WorldBase::Exit() noexcept
	{
		if (state != State::ENTER && state != State::ENTER_COMPLETE)
		{
			return false;
		}

		state = State::EXIT;
		return true;
	}

	void WorldBase::ExitComplete()
	{
		if (state != State::EXIT)
		{
			return;
		}

		state = State::EXIT_COMPLETE;
		OnExit(GetSystemContext());
		ClearActors();
		state = State::IDLE;
	}

	void WorldBase::UpdateActors(WorldCallback worldCallback, ActorCallback actorCallback)
	{
		ASSERT_FMT(worldCallback, "worldCallback이 nullptr입니다.");
		ASSERT_FMT(actorCallback, "actorCallback이 nullptr입니다.");

		if (!IsEntered())
		{
			return;
		}

		DestroyActors();
		if (!IsEntered())
		{
			return;
		}

		(this->*worldCallback)(GetSystemContext());
		ForEachActor(
			[actorCallback](Actor& actor)
			{
				(actor.*actorCallback)();
			});
	}

	void WorldBase::RenderActors(RenderCallback callback, SystemContext& context)
	{
		ASSERT_FMT(callback, "callback이 비어 있습니다.");

		ForEachActor(
			[callback, &context](Actor& actor)
			{
				(actor.*callback)(context);
			});
	}

	Actor* WorldBase::Instantiate()
	{
		return Instantiate<Actor>();
	}

	void WorldBase::RegisterActor(std::unique_ptr<Actor> actor)
	{
		Actor* result = actor.get();
		actors.push_back(std::move(actor));
		result->AddComponent<Transform>();
	}

	Actor* WorldBase::Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation)
	{
		return Instantiate(position, rotation, nullptr);
	}

	Actor* WorldBase::Instantiate(const Vector3D<F32>& position)
	{
		Actor* actor = Instantiate();
		actor->GetTransform()->SetLocalPosition(position);
		return actor;
	}

	Actor* WorldBase::Instantiate(const Quaternion<F32>& rotation)
	{
		Actor* actor = Instantiate();
		actor->GetTransform()->SetLocalRotation(rotation);
		return actor;
	}

	Actor* WorldBase::Instantiate(Transform* parent)
	{
		Actor* actor = Instantiate();
		actor->GetTransform()->SetParent(parent);
		return actor;
	}

	Actor* WorldBase::Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation, Transform* parent)
	{
		Actor*     actor = Instantiate(parent);
		Transform* transform = actor->GetTransform();
		transform->SetLocalPosition(position);
		transform->SetLocalRotation(rotation);
		return actor;
	}

	Actor* WorldBase::Instantiate(const ModelAsset* model)
	{
		return Instantiate(model, static_cast<Transform*>(nullptr));
	}

	Actor* WorldBase::Instantiate(const ModelAsset* model, const Vector3D<F32>& position, const Quaternion<F32>& rotation)
	{
		return Instantiate(model, position, rotation, nullptr);
	}

	Actor* WorldBase::Instantiate(const ModelAsset* model, const Vector3D<F32>& position)
	{
		Actor* actor = Instantiate(model);
		if (actor)
		{
			actor->GetTransform()->SetLocalPosition(position);
		}

		return actor;
	}

	Actor* WorldBase::Instantiate(const ModelAsset* model, const Quaternion<F32>& rotation)
	{
		Actor* actor = Instantiate(model);
		if (actor)
		{
			actor->GetTransform()->SetLocalRotation(rotation);
		}

		return actor;
	}

	Actor* WorldBase::Instantiate(const ModelAsset* model, Transform* parent)
	{
		ASSERT_FMT(model, "인스턴스화할 모델이 nullptr입니다.");

		const Func<Actor*> spawnRoot = [this]()
		{
			return Instantiate();
		};

		return InstantiateModel(*model, parent, spawnRoot);
	}

	Actor* WorldBase::InstantiateModel(const ModelAsset& model, Transform* parent, const Func<Actor*>& spawnRoot)
	{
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

		std::vector<Actor*>     nodeObjects(submodels.size(), nullptr);
		std::vector<Transform*> nodeTransforms(submodels.size(), nullptr);
		for (USize index = 0; index < submodels.size(); ++index)
		{
			const Submodel& node = submodels[index];

			Actor* actor = index == 0 ? spawnRoot() : Instantiate();
			actor->SetName(index == 0 ? model.GetName() : std::string_view(node.name));

			Transform* transform = actor->GetTransform();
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
				MeshRenderer* renderer = actor->AddComponent<MeshRenderer>();
				renderer->SetMesh(node.mesh);
				renderer->SetMaterial(node.material);
			}

			nodeObjects[index] = actor;
			nodeTransforms[index] = transform;
		}

		return nodeObjects.front();
	}

	Actor* WorldBase::Instantiate(
		const ModelAsset*      model,
		const Vector3D<F32>&   position,
		const Quaternion<F32>& rotation,
		Transform*             parent)
	{
		Actor* actor = Instantiate(model, parent);
		if (actor)
		{
			Transform* transform = actor->GetTransform();
			transform->SetLocalPosition(position);
			transform->SetLocalRotation(rotation);
		}

		return actor;
	}

	void WorldBase::Destroy(Actor* actor) noexcept
	{
		ASSERT_FMT(actor, "삭제할 액터가 nullptr입니다.");

		actor->Destroy();
	}

	void WorldBase::DestroyActors()
	{
		if (!IsEntered())
		{
			return;
		}

		const auto destroyedCount = std::ranges::count_if(
			actors,
			[](const auto& actor)
			{
				return actor->IsDestroyed();
			});
		if (destroyedCount == 0)
		{
			return;
		}

		std::vector<std::unique_ptr<Actor>> destroyed;
		destroyed.reserve(static_cast<USize>(destroyedCount));

		USize remainingCount = 0;
		for (USize index = 0; index < actors.size(); ++index)
		{
			if (actors[index]->IsDestroyed())
			{
				destroyed.push_back(std::move(actors[index]));
			}
			else
			{
				if (remainingCount != index)
				{
					actors[remainingCount] = std::move(actors[index]);
				}

				++remainingCount;
			}
		}

		actors.resize(remainingCount);

		SystemContext& context = GetSystemContext();
		for (const auto& actor : destroyed)
		{
			actor->OnDestroy(context);
		}
	}

	void WorldBase::ClearActors()
	{
		if (actors.empty())
		{
			activeCameras.clear();
			activeLights.clear();
			return;
		}

		std::vector<std::unique_ptr<Actor>> removing = std::move(actors);
		actors.clear();

		for (const auto& actor : removing)
		{
			actor->Destroy();
		}

		SystemContext& context = GetSystemContext();
		for (const auto& actor : removing | std::views::reverse)
		{
			actor->OnDestroy(context);
		}

		for (auto& actor : removing | std::views::reverse)
		{
			actor.reset();
		}

		activeCameras.clear();
		activeLights.clear();
	}

	void WorldBase::AddCamera(Camera* camera)
	{
		ASSERT_FMT(camera, "등록할 카메라가 nullptr입니다.");

		if (camera && std::ranges::find(activeCameras, camera) == activeCameras.end())
		{
			activeCameras.push_back(camera);
		}
	}

	void WorldBase::RemoveCamera(const Camera* camera)
	{
		ASSERT_FMT(camera, "등록 해제할 카메라가 nullptr입니다.");

		std::erase(activeCameras, camera);
	}

	void WorldBase::AddLight(LightBase* light)
	{
		ASSERT_FMT(light, "등록할 광원이 nullptr입니다.");

		if (!light || std::ranges::find(activeLights, light) != activeLights.end())
		{
			return;
		}

		activeLights.push_back(light);
	}

	void WorldBase::RemoveLight(const LightBase* light)
	{
		ASSERT_FMT(light, "등록 해제할 광원이 nullptr입니다.");

		std::erase(activeLights, light);
	}

	std::vector<std::unique_ptr<Actor>> WorldBase::ExtractPersistentActors()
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

		std::vector<std::unique_ptr<Actor>> extracted;
		for (auto& actor : actors)
		{
			Transform* transform = actor->GetTransform();
			if (actor->IsDestroyed() || !shouldPersist(transform))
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

			for (ComponentBase* component : actor->GetComponents())
			{
				if (auto* camera = dynamic_cast<Camera*>(component))
				{
					RemoveCamera(camera);
				}

				if (auto* light = dynamic_cast<LightBase*>(component))
				{
					RemoveLight(light);
				}
			}

			extracted.push_back(std::move(actor));
		}

		std::erase_if(
			actors,
			[](const auto& actor)
			{
				return !actor;
			});
		return extracted;
	}

	void WorldBase::AdoptActors(std::vector<std::unique_ptr<Actor>>&& adopted)
	{
		for (std::unique_ptr<Actor>& actor : adopted)
		{
			if (!actor)
			{
				continue;
			}

			actor->world = this;
			for (ComponentBase* component : actor->GetComponents())
			{
				if (!component->IsEnabled() || component->IsDestroyed())
				{
					continue;
				}

				if (auto* camera = dynamic_cast<Camera*>(component))
				{
					AddCamera(camera);
				}

				if (auto* light = dynamic_cast<LightBase*>(component))
				{
					AddLight(light);
				}
			}

			actors.push_back(std::move(actor));
		}
	}

	Actor* WorldBase::FindActorByName(std::string_view name) noexcept
	{
		for (const std::unique_ptr<Actor>& actor : actors)
		{
			if (!actor->IsDestroyed() && actor->GetName() == name)
			{
				return actor.get();
			}
		}

		return nullptr;
	}

	const Actor* WorldBase::FindActorByName(std::string_view name) const noexcept
	{
		for (const std::unique_ptr<Actor>& actor : actors)
		{
			if (!actor->IsDestroyed() && actor->GetName() == name)
			{
				return actor.get();
			}
		}

		return nullptr;
	}

	std::vector<Actor*> WorldBase::FindActorsByName(std::string_view name)
	{
		std::vector<Actor*> result;
		for (const std::unique_ptr<Actor>& actor : actors)
		{
			if (!actor->IsDestroyed() && actor->GetName() == name)
			{
				result.push_back(actor.get());
			}
		}

		return result;
	}

	std::vector<const Actor*> WorldBase::FindActorsByName(std::string_view name) const
	{
		std::vector<const Actor*> result;
		for (const std::unique_ptr<Actor>& actor : actors)
		{
			if (!actor->IsDestroyed() && actor->GetName() == name)
			{
				result.push_back(actor.get());
			}
		}

		return result;
	}

	Actor* WorldBase::FindActorByTag(std::string_view tag) noexcept
	{
		for (const std::unique_ptr<Actor>& actor : actors)
		{
			if (!actor->IsDestroyed() && actor->CompareTag(tag))
			{
				return actor.get();
			}
		}

		return nullptr;
	}

	const Actor* WorldBase::FindActorByTag(std::string_view tag) const noexcept
	{
		for (const std::unique_ptr<Actor>& actor : actors)
		{
			if (!actor->IsDestroyed() && actor->CompareTag(tag))
			{
				return actor.get();
			}
		}

		return nullptr;
	}

	std::vector<Actor*> WorldBase::FindActorsByTag(std::string_view tag)
	{
		std::vector<Actor*> result;
		for (const std::unique_ptr<Actor>& actor : actors)
		{
			if (!actor->IsDestroyed() && actor->CompareTag(tag))
			{
				result.push_back(actor.get());
			}
		}

		return result;
	}

	std::vector<const Actor*> WorldBase::FindActorsByTag(std::string_view tag) const
	{
		std::vector<const Actor*> result;
		for (const std::unique_ptr<Actor>& actor : actors)
		{
			if (!actor->IsDestroyed() && actor->CompareTag(tag))
			{
				result.push_back(actor.get());
			}
		}

		return result;
	}
}
