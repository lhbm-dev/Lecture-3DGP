#pragma once

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

namespace TUK
{
	class GPUCommandBuffer;
	class Scene;

	/**
	 * @class SceneSubsystem
	 * @brief 활성 장면의 생명주기와 장면 전환을 조정합니다.
	 */
	class SceneSubsystem : public AppSubsystem
	{
	public:
		SceneSubsystem() noexcept;
		~SceneSubsystem() noexcept override;

		/**
		 * @brief 장면을 추가합니다.
		 * @param scene 장면
		 * @return 처리 결과가 가리키는 대상의 포인터
		 */
		Scene* AddScene(std::unique_ptr<Scene> scene);

		/**
		 * @brief 장면 퇴장을 처리합니다.
		 */
		void ExitScene();

		/**
		 * @brief 요청 장면 change를 처리합니다.
		 * @param targetScene 대상 장면
		 * @return 지정한 장면으로의 전환 요청 수락 여부
		 */
		[[nodiscard]] bool RequestSceneChange(Scene* targetScene) noexcept;

		/**
		 * @brief 장면 진입을 알리는 이벤트에 대응합니다.
		 * @return 결과에 접근할 참조
		 */
		[[nodiscard]] Delegate<Scene*>& OnEnterScene() noexcept;

		/**
		 * @brief 장면 퇴장을 알리는 이벤트에 대응합니다.
		 * @return 결과에 접근할 참조
		 */
		[[nodiscard]] Delegate<Scene*>& OnExitScene() noexcept;

		/**
		 * @brief 현재 장면을 반환합니다.
		 * @return 현재 장면 포인터
		 */
		[[nodiscard]] Scene* GetCurrentScene() noexcept;

		/**
		 * @brief 현재 장면을 반환합니다.
		 * @return 현재 장면 포인터
		 */
		[[nodiscard]] const Scene* GetCurrentScene() const noexcept;

		/**
		 * @brief 렌더링에 앞서 필요한 상태를 준비합니다.
		 * @param commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void PreRender(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief `SceneSubsystem`를 렌더링합니다.
		 * @param commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void Render(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void PostRender(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 시작 장면을 선택했으면 계속 진행, 등록된 장면이 없으면 실패
		 */
		SystemStatus OnStartup() override;

		/**
		 * @brief 앱의 프레임 갱신이 시작될 때 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnEarlyUpdate() override;

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnFixedUpdate() override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnUpdate() override;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnLateUpdate() override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 */
		void OnShutdown() override;

	private:
		/**
		 * @brief exit 현재 장면을 처리합니다.
		 */
		void ExitCurrentScene();

		/**
		 * @brief 장면에서 나갔을 때 관련 리스너에 알립니다.
		 * @param scene 장면
		 */
		void NotifyIfSceneExited(Scene* scene);

		/**
		 * @brief 이 객체가 소유하는 `scenes`.
		 */
		std::vector<std::unique_ptr<Scene>> scenes;

		/**
		 * @brief 현재 장면.
		 */
		Scene* currentScene = nullptr;

		/**
		 * @brief 다음 장면.
		 */
		Scene* nextScene = nullptr;

		/**
		 * @brief 장면 진입 이벤트.
		 */
		Delegate<Scene*> onEnterScene;

		/**
		 * @brief 장면 퇴장 이벤트.
		 */
		Delegate<Scene*> onExitScene;
	};

	inline SceneSubsystem::SceneSubsystem() noexcept
		: AppSubsystem(20)
		, scenes()
	{
	}

	inline Delegate<Scene*>& SceneSubsystem::OnEnterScene() noexcept
	{
		return onEnterScene;
	}

	inline Delegate<Scene*>& SceneSubsystem::OnExitScene() noexcept
	{
		return onExitScene;
	}

	inline Scene* SceneSubsystem::GetCurrentScene() noexcept
	{
		return currentScene;
	}

	inline const Scene* SceneSubsystem::GetCurrentScene() const noexcept
	{
		return currentScene;
	}
}
