/**
 * @file
 * @brief 장면 내 객체와 카메라 등록, 갱신 및 렌더링 루프를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Scene.hpp"

#include "Object.hpp"
#include "Renderer.hpp"
#include "Transform.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	const std::vector<Camera*>& Scene::GetCameras() const
	{
		return cameras;
	}

	void Scene::AddCamera(Camera* newCamera)
	{
		cameras.push_back(newCamera);
	}

	void Scene::RemoveCamera(Camera* newCamera)
	{
		cameras.erase(std::remove(cameras.begin(), cameras.end(), newCamera), cameras.end());
	}

	const std::vector<std::unique_ptr<Object>>& Scene::GetObjects() const
	{
		return objects;
	}

	Object* Scene::AddObject()
	{
		std::unique_ptr<Object> newObject = std::make_unique<Object>();
		newObject->SetCurrentScene(this);
		newObject->SetName("New Object");
		newObject->SetTag("Untagged");

		Transform* transform = newObject->AddComponent<Transform>();
		transform->SetWorldPosition(Vector3D::GetZero());
		transform->SetWorldRotation(Quaternion::GetIdentity());
		transform->SetWorldScale(Vector3D::GetOne());

		objects.push_back(std::move(newObject));
		return objects.back().get();
	}

	void Scene::RemoveObject(Object* inputObject)
	{
		objects.erase(
			std::remove_if(
				objects.begin(),
				objects.end(),
				[inputObject](const std::unique_ptr<Object>& object)
				{
					return object.get() == inputObject;
				}),
			objects.end());
	}

	void Scene::Load()
	{
		OnLoad();
	}

	void Scene::Update()
	{
		for (auto iter = objects.begin(); iter != objects.end();)
		{
			if ((*iter)->IsDestroyed())
			{
				iter = objects.erase(iter);
			}
			else
			{
				++iter;
			}
		}

		const size_t updateCount = objects.size();
		for (size_t i = 0; i < updateCount; ++i)
		{
			Object* object = objects[i].get();
			if (object && object->IsActive())
			{
				object->Update();
			}
		}

		OnUpdate();
	}

	void Scene::Render()
	{
		for (Camera* camera : cameras)
		{
			Renderer::SetCamera(camera);

			for (const std::unique_ptr<Object>& object : objects)
			{
				if (object->IsActive())
				{
					Renderer::SetObject(object.get());
					object->Render();
				}
			}
		}

		OnRender();
	}

	void Scene::Unload()
	{
		OnUnload();

		for (const std::unique_ptr<Object>& object : objects)
		{
			object->Destroy();
		}
	}
}
