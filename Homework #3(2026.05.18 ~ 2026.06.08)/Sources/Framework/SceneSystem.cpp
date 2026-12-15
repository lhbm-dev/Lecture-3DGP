/**
 * @file
 * @brief 장면 등록, 전환 및 프레임별 갱신·렌더링 호출을 정의합니다.
 */

#include "Precompiled.hpp"
#include "SceneSystem.hpp"

#include "Camera.hpp"
#include "ColorRGBA.hpp"
#include "PhysicsSystem.hpp"
#include "RenderSystem.hpp"

namespace TUK
{
	void SceneSystem::Release()
	{
		if (currentScene != nullptr)
		{
			currentScene->Unload();
			currentScene = nullptr;
		}

		nextScene = nullptr;
		scenes.clear();
		quitRequested = false;
	}

	void SceneSystem::Update()
	{
		if (nextScene != nullptr)
		{
			if (currentScene != nullptr)
			{
				currentScene->Unload();
			}

			currentScene = nextScene;
			nextScene = nullptr;

			PhysicsSystem::GetInstance().Clear();
			currentScene->Load();
		}

		if (currentScene != nullptr)
		{
			currentScene->Update();
			currentScene->LateUpdate();
		}
	}

	void SceneSystem::FixedUpdate()
	{
		if (currentScene != nullptr)
		{
			currentScene->FixedUpdate();
		}
	}

	void SceneSystem::Render()
	{
		if (currentScene == nullptr)
		{
			return;
		}

		RenderSystem::GetInstance().PreRender();

		ColorRGBA                      clearColor{ 0.1f, 0.15f, 0.2f, 1.0f };
		const std::span<Camera* const> cameras{ currentScene->GetCameras() };
		if (!cameras.empty() && cameras.front() != nullptr)
		{
			clearColor = cameras.front()->GetClearColor();
		}

		RenderSystem::GetInstance().Clear(clearColor);
		currentScene->Render();
		RenderSystem::GetInstance().Render();
		RenderSystem::GetInstance().PostRender();
		RenderSystem::GetInstance().Present();
	}

	void SceneSystem::AddScene(std::wstring_view sceneName, std::unique_ptr<Scene> scene)
	{
		scenes.emplace(sceneName, std::move(scene));
	}

	void SceneSystem::RemoveScene(std::wstring_view sceneName)
	{
		const std::unordered_map<std::wstring, std::unique_ptr<Scene>>::iterator it{ scenes.find(
			std::wstring(sceneName)) };
		if (it != scenes.end())
		{
			if (currentScene == it->second.get())
			{
				currentScene->Unload();
				currentScene = nullptr;
			}

			if (nextScene == it->second.get())
			{
				nextScene = nullptr;
			}

			scenes.erase(it);
		}
	}

	void SceneSystem::LoadScene(std::wstring_view sceneName)
	{
		const std::unordered_map<std::wstring, std::unique_ptr<Scene>>::iterator it{ scenes.find(
			std::wstring(sceneName)) };
		if (it != scenes.end())
		{
			nextScene = it->second.get();
		}
	}

	void SceneSystem::UnloadScene(std::wstring_view sceneName)
	{
		const std::unordered_map<std::wstring, std::unique_ptr<Scene>>::iterator it{ scenes.find(
			std::wstring(sceneName)) };
		if (it != scenes.end())
		{
			if (currentScene == it->second.get())
			{
				currentScene->Unload();
				currentScene = nullptr;
			}

			if (nextScene == it->second.get())
			{
				nextScene = nullptr;
			}
		}
	}

	void SceneSystem::RequestQuit() noexcept
	{
		quitRequested = true;
	}

	bool SceneSystem::IsQuitRequested() const noexcept
	{
		return quitRequested;
	}
}
