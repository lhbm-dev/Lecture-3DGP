/**
 * @file
 * @brief 장면 등록, 전환 및 프레임별 갱신·렌더링 호출을 정의합니다.
 */

#include "Precompiled.hpp"
#include "SceneSystem.hpp"

#include "RenderSystem.hpp"

namespace TUK
{
	void SceneSystem::Update(float deltaTime)
	{
		if (nextScene != nullptr)
		{
			if (currentScene != nullptr)
			{
				currentScene->Unload();
			}

			currentScene = nextScene;
			nextScene = nullptr;

			currentScene->Load();
		}

		if (currentScene != nullptr)
		{
			currentScene->Update(deltaTime);
		}
	}

	void SceneSystem::FixedUpdate(float fixedDeltaTime)
	{
		if (currentScene != nullptr)
		{
			currentScene->FixedUpdate(fixedDeltaTime);
		}
	}

	void SceneSystem::Render()
	{
		if (currentScene == nullptr)
		{
			return;
		}

		currentScene->Render();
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
}
