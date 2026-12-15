/**
 * @file
 * @brief 장면 이름별 색인 관리와 화면 전환 효과를 동반한 장면 교체 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "SceneManager.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 장면 전환과 조회에 사용하는 장면 서브시스템.
	 */
	SceneSubsystem* sceneSubsystem = nullptr;

	/**
	 * @brief 장면 이름별 빠른 조회를 위한 매핑 테이블.
	 */
	std::unordered_map<std::string, Scene*> scenesByName;

	/**
	 * @brief 장면 전환 간 유지되는 공용 전환 효과 컴포넌트.
	 */
	SceneTransition* sceneTransition = nullptr;

	/**
	 * @brief 장면 진입 시 전환 효과 컴포넌트를 준비하기 위한 리스너 식별자.
	 */
	Delegate<Scene*>::ListenerId enterSceneListenerId = 0;

	/**
	 * @brief 활성 전환 효과 컴포넌트를 반환하거나 지정한 장면에 새로 생성합니다.
	 * @param[in,out] scene 전환 효과 객체를 배치할 장면
	 * @return 사용 가능한 장면 전환 컴포넌트 포인터
	 * @retval nullptr 장면이 유효하지 않아 전환 객체를 생성할 수 없는 경우
	 */
	[[nodiscard]] SceneTransition* GetTransition(Scene* scene)
	{
		if (sceneTransition && !sceneTransition->IsDestroyed())
		{
			return sceneTransition;
		}

		sceneTransition = nullptr;
		if (!scene)
		{
			return nullptr;
		}

		GameObject* transitionObject = scene->Instantiate();
		transitionObject->SetName("Scene Transition");
		transitionObject->SetDontDestroyOnLoad(true);

		sceneTransition = transitionObject->AddComponent<SceneTransition>();
		return sceneTransition;
	}
}

void SceneManager::Initialize(SceneSubsystem* subsystem) noexcept
{
	ASSERT_FMT(subsystem, "월드 서브시스템이 nullptr입니다.");

	sceneSubsystem = subsystem;
	if (Scene* currentScene = sceneSubsystem->GetCurrentScene(); currentScene && currentScene->IsEntered())
	{
		[[maybe_unused]] SceneTransition* created = GetTransition(currentScene);
	}
	else
	{
		enterSceneListenerId = sceneSubsystem->OnEnterScene().AddListener(
			[](Scene* enteredScene)
			{
				[[maybe_unused]] SceneTransition* created = GetTransition(enteredScene);
			});
	}
}

void SceneManager::Release() noexcept
{
	if (sceneSubsystem && enterSceneListenerId != 0)
	{
		sceneSubsystem->OnEnterScene().RemoveListener(enterSceneListenerId);
		enterSceneListenerId = 0;
	}

	sceneTransition = nullptr;
	scenesByName.clear();
	sceneSubsystem = nullptr;
}

Scene* SceneManager::AddScene(std::string_view name, std::unique_ptr<Scene> scene)
{
	if (!sceneSubsystem)
	{
		return nullptr;
	}

	Scene* addedScene = sceneSubsystem->AddScene(std::move(scene));
	if (addedScene && !name.empty())
	{
		scenesByName.insert_or_assign(std::string(name), addedScene);
	}

	return addedScene;
}

Scene* SceneManager::FindSceneByName(std::string_view name) noexcept
{
	const auto result = scenesByName.find(std::string(name));
	return result != scenesByName.end() ? result->second : nullptr;
}

Scene* SceneManager::GetCurrentScene() noexcept
{
	return sceneSubsystem ? sceneSubsystem->GetCurrentScene() : nullptr;
}

bool SceneManager::LoadScene(Scene* targetScene, F32 duration)
{
	if (!sceneSubsystem)
	{
		return false;
	}

	if (duration <= 0.0f)
	{
		return sceneSubsystem->RequestSceneChange(targetScene);
	}

	SceneTransition* transition = GetTransition(sceneSubsystem->GetCurrentScene());
	return transition && transition->Go(targetScene, duration);
}

bool SceneManager::LoadScene(std::string_view name, F32 duration)
{
	Scene* targetScene = FindSceneByName(name);
	if (!targetScene)
	{
		LOG_ERROR("등록되지 않은 씬입니다: {}", name);
		return false;
	}

	return LoadScene(targetScene, duration);
}

bool SceneManager::IsTransitioning() noexcept
{
	return sceneTransition && sceneTransition->IsActive();
}
