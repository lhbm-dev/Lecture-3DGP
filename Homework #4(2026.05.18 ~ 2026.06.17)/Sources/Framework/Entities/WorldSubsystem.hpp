/**
 * @file
 * @brief 월드 전환과 프레임 실행을 관리하는 `WorldSubsystem` 클래스를 선언합니다.
 */

#pragma once

#include <memory>
#include <vector>

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

namespace TUK
{
	class GPUCommandBuffer;
	class World;

	/**
	 * @class WorldSubsystem
	 * @brief 월드 등록과 전환을 관리하고 현재 월드의 프레임을 진행합니다.
	 */
	class WorldSubsystem : public AppSubsystem
	{
	public:
		WorldSubsystem() noexcept;
		~WorldSubsystem() noexcept override;

		/**
		 * @brief 지정한 월드를 해당 서브시스템에 등록합니다.
		 * @param[in,out] world 해당 서브시스템에 등록할 월드
		 * @return 등록한 월드 참조
		 */
		World& AddWorld(std::unique_ptr<World> world);

		/**
		 * @brief 현재 활성 월드를 퇴장 처리하고 소유 엔티티를 비웁니다.
		 */
		void ExitWorld();

		/**
		 * @brief 지정한 인덱스의 월드로 다음 전환을 예약합니다.
		 * @param[in] index 전환할 월드의 등록 인덱스
		 */
		void RequestWorld(USize index) noexcept;

		/**
		 * @brief 현재 월드를 종료하고 앱 실행 중단을 요청합니다.
		 */
		void RequestExit() noexcept;

		/**
		 * @brief 현재 실행 중인 월드를 반환합니다.
		 * @return 현재 실행 중인 월드의 포인터
		 * @retval nullptr 활성 월드가 없는 경우
		 */
		[[nodiscard]] World* GetCurrentWorld() noexcept;

		/**
		 * @brief 현재 실행 중인 월드의 읽기 전용 포인터를 반환합니다.
		 * @return 현재 실행 중인 월드의 상수 포인터
		 * @retval nullptr 활성 월드가 없는 경우
		 */
		[[nodiscard]] const World* GetCurrentWorld() const noexcept;

		/**
		 * @brief 렌더링에 앞서 필요한 상태를 준비합니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void PreRender(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 현재 월드의 렌더링을 실행합니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void Render(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void PostRender(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 시작 월드를 선택했으면 계속 진행, 등록된 월드가 없으면 실패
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
		 * @brief 해당 서브시스템에 등록한 월드 목록.
		 */
		std::vector<std::unique_ptr<World>> worlds;

		/**
		 * @brief 현재 실행 중인 월드.
		 */
		World* currentWorld = nullptr;

		/**
		 * @brief 다음 전환을 위해 예약한 월드.
		 */
		World* nextWorld = nullptr;

		/**
		 * @brief 종료가 요청되었는지 여부.
		 */
		bool exitRequested = false;
	};

	inline WorldSubsystem::WorldSubsystem() noexcept
		: AppSubsystem(20)
		, worlds()
	{
	}

	inline World* WorldSubsystem::GetCurrentWorld() noexcept
	{
		return currentWorld;
	}

	inline const World* WorldSubsystem::GetCurrentWorld() const noexcept
	{
		return currentWorld;
	}
}
