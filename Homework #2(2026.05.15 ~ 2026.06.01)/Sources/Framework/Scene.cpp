/**
 * @file
 * @brief 장면 내 게임 객체 생성·제거와 배치 렌더링·광선 피킹 루프를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Scene.hpp"

#include <unordered_map>

#include "Camera.hpp"
#include "Collider.hpp"
#include "Light.hpp"
#include "Logger.hpp"
#include "Material.hpp"
#include "Mesh.hpp"
#include "MeshRenderer.hpp"
#include "PhysicsSystem.hpp"
#include "Quaternion.hpp"
#include "RenderSystem.hpp"
#include "Transform.hpp"

namespace TUK
{
	void Scene::Load()
	{
		if (isLoaded)
		{
			return;
		}

		OnLoad();
		PhysicsSystem::GetInstance().RegisterStaticObjectsToGrid();
		isLoaded = true;
	}

	void Scene::Unload()
	{
		if (!isLoaded)
		{
			return;
		}

		PhysicsSystem::GetInstance().Clear();
		OnUnload();

		gameObjects.clear();
		cameras.clear();
		lights.clear();
		destroyQueue.clear();

		isLoaded = false;
	}

	void Scene::Update(float deltaTime)
	{
		if (!isLoaded)
		{
			return;
		}

		for (const std::unique_ptr<GameObject>& go : gameObjects)
		{
			if (go->IsDestroyed())
			{
				continue;
			}

			go->Update(deltaTime);
		}

		ProcessDestroyQueue();
	}

	void Scene::FixedUpdate(float fixedDeltaTime)
	{
		if (!isLoaded)
		{
			return;
		}

		PhysicsSystem::GetInstance().Update(fixedDeltaTime);

		for (const std::unique_ptr<GameObject>& go : gameObjects)
		{
			if (go->IsDestroyed())
			{
				continue;
			}

			go->FixedUpdate(fixedDeltaTime);
		}
	}

	void Scene::Render()
	{
		if (!isLoaded)
		{
			return;
		}

		for (Camera* const& camera : cameras)
		{
			if (camera == nullptr)
			{
				continue;
			}

			GameObject* cameraOwner{ camera->GetOwner() };
			if (cameraOwner == nullptr || cameraOwner->IsDestroyed() || !cameraOwner->IsActive())
			{
				continue;
			}

			RenderSystem::GetInstance().SetCamera(camera);
			RenderSystem::GetInstance().SetLights(lights);

			RenderSystem::GetInstance().SetPipelineState(RenderSystem::GetInstance().GetDefaultPipelineState());

			/**
			 * @struct BatchKey
			 * @brief 한 배치로 렌더링할 요청을 묶는 식별 값을 정의합니다.
			 */
			struct BatchKey final
			{
				/**
				 * @brief 메시.
				 */
				Mesh* mesh;

				/**
				 * @brief 머티리얼.
				 */
				Material* material;

				bool operator==(const BatchKey& other) const noexcept
				{
					return mesh == other.mesh && material == other.material;
				}
			};

			/**
			 * @struct BatchKeyHash
			 * @brief 배치 식별 값을 해시 컨테이너에서 사용할 수 있게 변환합니다.
			 */
			struct BatchKeyHash final
			{
				std::size_t operator()(const BatchKey& newKey) const noexcept
				{
					const std::size_t meshHash{ std::hash<Mesh*>{}(newKey.mesh) };
					const std::size_t materialHash{ std::hash<Material*>{}(newKey.material) };
					return meshHash ^ (materialHash << 1);
				}
			};

			std::unordered_map<BatchKey, std::vector<Matrix4x4>, BatchKeyHash> batches;
			std::vector<GameObject*>                                           fallbackRenderObjects;

			for (const std::unique_ptr<GameObject>& gameObject : gameObjects)
			{
				if (gameObject == nullptr || !gameObject->IsActive() || gameObject->IsDestroyed() ||
					gameObject->GetTag() == L"UI")
				{
					continue;
				}

				bool inFrustum{ true };
				if (Collider* col{ gameObject->GetComponent<Collider>() }; col != nullptr)
				{
					inFrustum = col->IsIntersects(camera->GetFrustum());
				}

				if (!inFrustum)
				{
					continue;
				}

				if (MeshRenderer* meshRenderer{ gameObject->GetComponent<MeshRenderer>() }; meshRenderer != nullptr)
				{
					Mesh* const      mesh{ meshRenderer->GetMesh() };
					Material* const  material{ meshRenderer->GetMaterial() };
					Transform* const transform{ gameObject->GetComponent<Transform>() };

					if (mesh != nullptr && material != nullptr && transform != nullptr)
					{
						batches[{ mesh, material }].emplace_back(transform->GetWorldMatrix());
						continue;
					}
				}

				fallbackRenderObjects.emplace_back(gameObject.get());
			}

			for (auto& [key, transforms] : batches)
			{
				RenderSystem::GetInstance().DrawMeshInstanced(key.mesh, key.material, transforms);
			}

			for (GameObject* gameObject : fallbackRenderObjects)
			{
				if (gameObject != nullptr)
				{
					gameObject->Render();
				}
			}

			RenderSystem::GetInstance().ExecuteLightingPass();

			RenderSystem::GetInstance().SetRenderTargetToBackBuffer();
			RenderSystem::GetInstance().SetPipelineState(RenderSystem::GetInstance().GetUIPipelineState());
			for (const std::unique_ptr<GameObject>& gameObject : gameObjects)
			{
				if (gameObject == nullptr || !gameObject->IsActive() || gameObject->IsDestroyed() ||
					gameObject->GetTag() != L"UI")
				{
					continue;
				}

				gameObject->Render();
			}
		}
	}

	GameObject* Scene::Instantiate()
	{
		std::unique_ptr<GameObject> newObject{ std::make_unique<GameObject>() };
		newObject->scene = this;
		newObject->SetName(L"New GameObject");
		newObject->SetTag(L"Untagged");

		Transform* transform{ newObject->AddComponent<Transform>() };
		transform->SetLocalPosition(Vector3D::GetZero());
		transform->SetLocalRotation(Quaternion::GetIdentity());
		transform->SetLocalScale(Vector3D::GetOne());
		transform->SetParent(nullptr);

		GameObject* newObjectPtr{ newObject.get() };
		gameObjects.push_back(std::move(newObject));
		Logger::Trace(
			L"[Scene] Instantiate: scene_ptr=0x{:X}, object_ptr=0x{:X}, name={}",
			static_cast<unsigned long long>(reinterpret_cast<std::uintptr_t>(this)),
			static_cast<unsigned long long>(reinterpret_cast<std::uintptr_t>(newObjectPtr)),
			newObjectPtr->GetName());

		return newObjectPtr;
	}

	GameObject* Scene::Instantiate(const Vector3D& position, const Quaternion& rotation)
	{
		GameObject* newObject{ Instantiate() };
		if (newObject == nullptr)
		{
			return nullptr;
		}

		if (Transform* transform{ newObject->GetComponent<Transform>() }; transform != nullptr)
		{
			transform->SetWorldPosition(position);
			transform->SetWorldRotation(rotation);
		}

		return newObject;
	}

	GameObject* Scene::Instantiate(const Vector3D& position)
	{
		return Instantiate(position, Quaternion::GetIdentity());
	}

	GameObject* Scene::Instantiate(const Quaternion& rotation)
	{
		return Instantiate(Vector3D::GetZero(), rotation);
	}

	GameObject* Scene::Instantiate(Transform* parent)
	{
		GameObject* newObject{ Instantiate() };
		if (newObject == nullptr)
		{
			return nullptr;
		}

		if (Transform* transform{ newObject->GetComponent<Transform>() }; transform != nullptr)
		{
			transform->SetParent(parent);
		}

		return newObject;
	}

	GameObject* Scene::Instantiate(const Vector3D& position, const Quaternion& rotation, Transform* parent)
	{
		GameObject* newObject{ Instantiate(position, rotation) };
		if (newObject == nullptr)
		{
			return nullptr;
		}

		if (Transform* transform{ newObject->GetComponent<Transform>() }; transform != nullptr)
		{
			transform->SetParent(parent);
		}

		return newObject;
	}

	void Scene::Destroy(GameObject* newGameObject)
	{
		if (newGameObject == nullptr || newGameObject->IsDestroyed())
		{
			return;
		}

		std::vector<GameObject*> pending;
		pending.emplace_back(newGameObject);

		while (!pending.empty())
		{
			GameObject* current{ pending.back() };
			pending.pop_back();

			if (current == nullptr || current->IsDestroyed())
			{
				continue;
			}

			if (Transform* transform{ current->GetComponent<Transform>() }; transform != nullptr)
			{
				for (Transform* childTransform : transform->GetChildren())
				{
					if (childTransform == nullptr)
					{
						continue;
					}

					GameObject* childOwner{ childTransform->GetOwner() };
					if (childOwner != nullptr && !childOwner->IsDestroyed())
					{
						pending.emplace_back(childOwner);
					}
				}
			}

			current->Destroy();
			if (std::find(destroyQueue.begin(), destroyQueue.end(), current) == destroyQueue.end())
			{
				destroyQueue.emplace_back(current);
			}
		}
	}

	GameObject* Scene::Pick(const Vector3D& rayOrigin, const Vector3D& rayDir, float* distance)
	{
		return PhysicsSystem::GetInstance().Raycast(rayOrigin, rayDir, distance);
	}

	GameObject* Scene::FindObjectByName(std::wstring_view name)
	{
		std::vector<std::unique_ptr<GameObject>>::iterator found{ std::ranges::find_if(
			gameObjects,
			[name](const std::unique_ptr<GameObject>& go)
			{
				return go->GetName() == name;
			}) };

		if (found != gameObjects.end())
		{
			return found->get();
		}

		return nullptr;
	}

	GameObject* Scene::FindObjectByTag(std::wstring_view tag)
	{
		std::vector<std::unique_ptr<GameObject>>::iterator found{ std::ranges::find_if(
			gameObjects,
			[tag](const std::unique_ptr<GameObject>& go)
			{
				return go->GetTag() == tag;
			}) };

		if (found != gameObjects.end())
		{
			return found->get();
		}

		return nullptr;
	}

	std::span<const std::unique_ptr<GameObject>> Scene::GetGameObjects() const noexcept
	{
		return gameObjects;
	}

	std::span<Camera* const> Scene::GetCameras()
	{
		return cameras;
	}

	std::span<const Camera* const> Scene::GetCameras() const
	{
		return cameras;
	}

	std::span<Light* const> Scene::GetLights()
	{
		return lights;
	}

	std::span<const Light* const> Scene::GetLights() const
	{
		return lights;
	}

	void Scene::AddCamera(Camera* newCamera)
	{
		cameras.push_back(newCamera);
	}

	void Scene::RemoveCamera(Camera* newCamera)
	{
		cameras.erase(std::remove(cameras.begin(), cameras.end(), newCamera), cameras.end());
	}

	void Scene::AddLight(Light* newLight)
	{
		lights.push_back(newLight);
	}

	void Scene::RemoveLight(Light* newLight)
	{
		lights.erase(std::remove(lights.begin(), lights.end(), newLight), lights.end());
	}

	void Scene::ProcessDestroyQueue()
	{
		if (destroyQueue.empty())
		{
			return;
		}

		for (GameObject* gameObject : destroyQueue)
		{
			if (gameObject == nullptr)
			{
				continue;
			}

			cameras.erase(
				std::remove_if(
					cameras.begin(),
					cameras.end(),
					[gameObject](Camera* camera)
					{
						return camera == nullptr || camera->GetOwner() == gameObject;
					}),
				cameras.end());

			lights.erase(
				std::remove_if(
					lights.begin(),
					lights.end(),
					[gameObject](Light* light)
					{
						return light == nullptr || light->GetOwner() == gameObject;
					}),
				lights.end());
		}

		std::erase_if(
			gameObjects,
			[](const std::unique_ptr<GameObject>& go)
			{
				return go == nullptr || go->IsDestroyed();
			});

		destroyQueue.clear();
	}
}
