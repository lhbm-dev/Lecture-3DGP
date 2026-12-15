/**
 * @file
 * @brief 활성 장면 전환과 프레임 갱신 및 렌더링을 관리하는 장면 시스템을 선언합니다.
 */

#pragma once

#include <concepts>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

#include "Scene.hpp"
#include "Singleton.hpp"

namespace TUK
{
	/**
	 * @class SceneSystem
	 * @brief 활성 장면의 전환과 프레임 처리를 관리합니다.
	 */
	class SceneSystem final : public Singleton<SceneSystem>
	{
	public:
		SceneSystem() = default;
		~SceneSystem() override = default;

		/**
		 * @brief 현재 활성 장면을 갱신합니다.
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		void Update(float deltaTime);

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 * @param fixedDeltaTime 고정 갱신 단계의 시간 간격
		 */
		void FixedUpdate(float fixedDeltaTime);

		/**
		 * @brief 현재 장면의 렌더링 처리를 실행합니다.
		 */
		void Render();

		/**
		 * @brief 지정한 이름으로 장면을 등록합니다.
		 * @param sceneName 장면을 등록할 이름
		 * @param[in] scene 해당 이름으로 등록할 장면
		 */
		void AddScene(std::wstring_view sceneName, std::unique_ptr<Scene> scene);

		/**
		 * @brief 지정한 이름에 해당하는 장면을 등록 목록에서 제거합니다.
		 * @param sceneName 등록을 해제할 장면의 이름
		 */
		void RemoveScene(std::wstring_view sceneName);

		/**
		 * @brief 지정한 이름의 등록된 장면을 다음 장면으로 예약합니다.
		 * @param sceneName 다음에 전환할 장면의 등록 이름
		 */
		void LoadScene(std::wstring_view sceneName);

		/**
		 * @brief 지정한 장면을 내리고 해당 장면의 전환 예약을 해제합니다.
		 * @param sceneName 현재 장면 또는 전환 예약에서 해제할 장면의 이름
		 */
		void UnloadScene(std::wstring_view sceneName);

	private:
		/**
		 * @brief 등록한 이름으로 장면을 조회하는 목록.
		 */
		std::unordered_map<std::wstring, std::unique_ptr<Scene>> scenes;

		/**
		 * @brief 다음 전환을 위해 예약한 장면.
		 */
		Scene* nextScene{ nullptr };

		/**
		 * @brief 현재 실행 중인 장면.
		 */
		Scene* currentScene{ nullptr };
	};
}
