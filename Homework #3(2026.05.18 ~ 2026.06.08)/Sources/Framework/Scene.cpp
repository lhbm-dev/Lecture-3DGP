/**
 * @file
 * @brief 장면 내 게임 객체 생성·제거와 갱신·렌더링 루프를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Scene.hpp"

#include <cstdint>
#include <format>
#include <unordered_map>

#include "Camera.hpp"
#include "Light.hpp"
#include "Logger.hpp"
#include "Material.hpp"
#include "MeshRenderer.hpp"
#include "Model.hpp"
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
		isLoaded = true;
	}

	void Scene::Unload()
	{
		if (!isLoaded)
		{
			return;
		}

		OnUnload();

		gameObjects.clear();
		addObjects.clear();
		cameras.clear();
		lights.clear();
		destroyObjects.clear();

		isLoaded = false;
	}

	void Scene::Update()
	{
		if (!isLoaded)
		{
			return;
		}

		const std::size_t gameObjectCount{ gameObjects.size() };
		for (std::size_t index{ 0 }; index < gameObjectCount; ++index)
		{
			if (index >= gameObjects.size())
			{
				break;
			}

			GameObject* const gameObject{ gameObjects[index].get() };
			if (gameObject->IsDestroyed())
			{
				continue;
			}

			gameObject->Update();
		}

		OnUpdate();
	}

	void Scene::LateUpdate()
	{
		if (!isLoaded)
		{
			return;
		}

		const std::size_t gameObjectCount{ gameObjects.size() };
		for (std::size_t index{ 0 }; index < gameObjectCount; ++index)
		{
			if (index >= gameObjects.size())
			{
				break;
			}

			GameObject* const gameObject{ gameObjects[index].get() };
			if (gameObject->IsDestroyed())
			{
				continue;
			}

			gameObject->LateUpdate();
		}
	}

	void Scene::FixedUpdate()
	{
		if (!isLoaded)
		{
			return;
		}

		FlushPendingObjects();
		FlushDestroyObjects();

		const std::size_t gameObjectCount{ gameObjects.size() };
		for (std::size_t index{ 0 }; index < gameObjectCount; ++index)
		{
			if (index >= gameObjects.size())
			{
				break;
			}

			GameObject* const gameObject{ gameObjects[index].get() };
			if (gameObject->IsDestroyed())
			{
				continue;
			}

			gameObject->FixedUpdate();
		}

		OnFixedUpdate();
	}

	void Scene::Render()
	{
		if (!isLoaded)
		{
			return;
		}

		Camera* const camera{ cameras.empty() ? nullptr : cameras.front() };
		if (camera != nullptr)
		{
			camera->UpdateFrustum();

			CameraConstants cameraData{};
			cameraData.viewMatrix = camera->GetViewMatrix();
			cameraData.projectionMatrix = camera->GetProjectionMatrix();
			cameraData.viewProjectionMatrix = camera->GetViewProjectionMatrix();
			RenderSystem::GetInstance().SetCameraConstants(cameraData);
		}

		LightConstants lightData{};
		if (!lights.empty() && lights.front() != nullptr)
		{
			lightData.lightDirection = lights.front()->GetLightDirection();
			lightData.lightColor = lights.front()->GetColor();
		}

		RenderSystem::GetInstance().SetLightConstants(lightData);

		const std::size_t gameObjectCount{ gameObjects.size() };
		for (std::size_t index{ 0 }; index < gameObjectCount; ++index)
		{
			if (index >= gameObjects.size())
			{
				break;
			}

			GameObject* const gameObject{ gameObjects[index].get() };
			if (gameObject == nullptr || gameObject->IsDestroyed())
			{
				continue;
			}

			gameObject->Render();
		}
	}

	void Scene::OnUpdate()
	{
	}

	void Scene::OnFixedUpdate()
	{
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
		addObjects.push_back(std::move(newObject));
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

	GameObject* Scene::Instantiate(const Model* model)
	{
		if (model == nullptr)
		{
			return nullptr;
		}

		const std::vector<ModelNodeData>& nodes{ model->GetNodes() };
		if (nodes.empty())
		{
			Logger::Critical(L"[Scene] Instantiate failed: model has no nodes. model={}", model->GetModelName());
			return nullptr;
		}

		std::vector<GameObject*> createdObjects(nodes.size(), nullptr);

		for (std::size_t i{ 0 }; i < nodes.size(); ++i)
		{
			const ModelNodeData& node{ nodes[i] };

			GameObject* const gameObject{ Instantiate() };
			if (gameObject == nullptr)
			{
				Logger::Critical(
					L"[Scene] Instantiate failed: Instantiate returned null. model={}, node={}",
					model->GetModelName(),
					node.name);
				return nullptr;
			}

			gameObject->SetName(node.name);
			createdObjects[i] = gameObject;
		}

		for (std::size_t i{ 0 }; i < nodes.size(); ++i)
		{
			const ModelNodeData& node{ nodes[i] };
			GameObject* const    gameObject{ createdObjects[i] };
			Transform* const     transform{ gameObject->GetComponent<Transform>() };
			if (transform == nullptr)
			{
				Logger::Critical(
					L"[Scene] Instantiate failed: node has no Transform. model={}, node={}",
					model->GetModelName(),
					node.name);
				return nullptr;
			}

			if (node.parentIndex >= 0)
			{
				const std::size_t parentIndex{ static_cast<std::size_t>(node.parentIndex) };
				if (parentIndex >= createdObjects.size() || createdObjects[parentIndex] == nullptr)
				{
					Logger::Critical(
						L"[Scene] Instantiate failed: invalid parent index. model={}, node={}, parent={}",
						model->GetModelName(),
						node.name,
						node.parentIndex);
					return nullptr;
				}

				Transform* const parentTransform{ createdObjects[parentIndex]->GetComponent<Transform>() };
				transform->SetParent(parentTransform);
			}

			transform->SetLocalPosition(node.localPosition);
			transform->SetLocalRotation(node.localRotation);
			transform->SetLocalScale(node.localScale);

			for (std::size_t rendererIndex{ 0 }; rendererIndex < node.renderers.size(); ++rendererIndex)
			{
				const ModelRendererData& renderer{ node.renderers[rendererIndex] };

				GameObject* const rendererObject{ Instantiate(transform) };
				if (rendererObject == nullptr)
				{
					Logger::Critical(
						L"[Scene] Instantiate failed: renderer object creation failed. model={}, node={}",
						model->GetModelName(),
						node.name);
					return nullptr;
				}

				rendererObject->SetName(std::format(L"{}_Renderer{}", node.name, rendererIndex));

				MeshRenderer* const meshRenderer{ rendererObject->AddComponent<MeshRenderer>() };
				meshRenderer->SetMesh(renderer.mesh);
				meshRenderer->SetMaterial(renderer.material);
			}
		}

		for (GameObject* object : createdObjects)
		{
			if (object == nullptr)
			{
				continue;
			}

			Transform* const transform{ object->GetComponent<Transform>() };
			if (transform != nullptr && transform->GetParent() == nullptr)
			{
				return object;
			}
		}

		return createdObjects.front();
	}

	GameObject* Scene::Instantiate(const Model* model, const Vector3D& position, const Quaternion& rotation)
	{
		GameObject* const root{ Instantiate(model) };
		if (root == nullptr)
		{
			return nullptr;
		}

		if (Transform* const transform{ root->GetComponent<Transform>() }; transform != nullptr)
		{
			transform->SetWorldPosition(position);
			transform->SetWorldRotation(rotation);
		}

		return root;
	}

	GameObject* Scene::Instantiate(const Model* model, const Vector3D& position)
	{
		return Instantiate(model, position, Quaternion::GetIdentity());
	}

	GameObject* Scene::Instantiate(const Model* model, const Quaternion& rotation)
	{
		return Instantiate(model, Vector3D::GetZero(), rotation);
	}

	GameObject* Scene::Instantiate(const Model* model, Transform* parent)
	{
		GameObject* const root{ Instantiate(model) };
		if (root == nullptr)
		{
			return nullptr;
		}

		if (Transform* const transform{ root->GetComponent<Transform>() }; transform != nullptr)
		{
			transform->SetParent(parent);
		}

		return root;
	}

	GameObject* Scene::Instantiate(
		const Model*      model,
		const Vector3D&   position,
		const Quaternion& rotation,
		Transform*        parent)
	{
		GameObject* const root{ Instantiate(model, position, rotation) };
		if (root == nullptr)
		{
			return nullptr;
		}

		if (Transform* const transform{ root->GetComponent<Transform>() }; transform != nullptr)
		{
			transform->SetParent(parent);
		}

		return root;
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

			current->isDestroyPending = true;
			current->SetActive(false);
			if (std::find(destroyObjects.begin(), destroyObjects.end(), current) == destroyObjects.end())
			{
				destroyObjects.emplace_back(current);
			}
		}
	}

	GameObject* Scene::FindObjectByName(std::wstring_view name)
	{
		std::vector<std::unique_ptr<GameObject>>::iterator result{ std::ranges::find_if(
			gameObjects,
			[name](const std::unique_ptr<GameObject>& go)
			{
				return go->GetName() == name;
			}) };

		if (result != gameObjects.end())
		{
			return result->get();
		}

		return nullptr;
	}

	std::vector<GameObject*> Scene::FindObjectsByName(std::wstring_view name)
	{
		std::vector<GameObject*> results;
		for (const std::unique_ptr<GameObject>& gameObject :
			 gameObjects | std::views::filter(
							   [name](const std::unique_ptr<GameObject>& go)
							   {
								   return go != nullptr && !go->IsDestroyed() && go->GetName() == name;
							   }))
		{
			results.emplace_back(gameObject.get());
		}

		return results;
	}

	std::vector<const GameObject*> Scene::FindObjectsByName(std::wstring_view name) const
	{
		std::vector<const GameObject*> results;
		for (const std::unique_ptr<GameObject>& gameObject :
			 gameObjects | std::views::filter(
							   [name](const std::unique_ptr<GameObject>& go)
							   {
								   return go != nullptr && !go->IsDestroyed() && go->GetName() == name;
							   }))
		{
			results.emplace_back(gameObject.get());
		}

		return results;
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

	std::vector<GameObject*> Scene::FindObjectsByTag(std::wstring_view tag)
	{
		std::vector<GameObject*> results;
		for (const std::unique_ptr<GameObject>& gameObject :
			 gameObjects | std::views::filter(
							   [tag](const std::unique_ptr<GameObject>& go)
							   {
								   return go != nullptr && !go->IsDestroyed() && go->GetTag() == tag;
							   }))
		{
			results.emplace_back(gameObject.get());
		}

		return results;
	}

	std::vector<const GameObject*> Scene::FindObjectsByTag(std::wstring_view tag) const
	{
		std::vector<const GameObject*> results;
		for (const std::unique_ptr<GameObject>& gameObject :
			 gameObjects | std::views::filter(
							   [tag](const std::unique_ptr<GameObject>& go)
							   {
								   return go != nullptr && !go->IsDestroyed() && go->GetTag() == tag;
							   }))
		{
			results.emplace_back(gameObject.get());
		}

		return results;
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

	void Scene::AddLight(Light* light)
	{
		lights.push_back(light);
	}

	void Scene::RemoveLight(Light* light)
	{
		lights.erase(std::remove(lights.begin(), lights.end(), light), lights.end());
	}

	void Scene::FlushPendingObjects()
	{
		if (addObjects.empty())
		{
			return;
		}

		for (std::unique_ptr<GameObject>& gameObject : addObjects)
		{
			if (gameObject == nullptr)
			{
				continue;
			}
		}

		for (std::unique_ptr<GameObject>& gameObject : addObjects)
		{
			gameObjects.push_back(std::move(gameObject));
		}

		addObjects.clear();
	}

	void Scene::FlushDestroyObjects()
	{
		if (destroyObjects.empty())
		{
			return;
		}

		PhysicsSystem::GetInstance().ApplyPendingColliderChanges();

		for (GameObject* gameObject : destroyObjects)
		{
			if (gameObject == nullptr)
			{
				continue;
			}

			gameObject->Destroy();
		}

		std::erase_if(
			gameObjects,
			[](const std::unique_ptr<GameObject>& gameObject)
			{
				return gameObject == nullptr || gameObject->IsDestroyPending() || gameObject->IsDestroyed();
			});

		std::erase_if(
			addObjects,
			[](const std::unique_ptr<GameObject>& gameObject)
			{
				return gameObject == nullptr || gameObject->IsDestroyPending() || gameObject->IsDestroyed();
			});

		destroyObjects.clear();
	}
}
