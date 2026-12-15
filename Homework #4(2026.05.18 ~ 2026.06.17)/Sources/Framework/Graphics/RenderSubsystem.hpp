/**
 * @file
 * @brief 창별 스왑 체인과 프레임 렌더링을 조율하는 `RenderSubsystem` 클래스를 선언합니다.
 */

#pragma once

#include <functional>
#include <memory_resource>
#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../Core/Common.hpp"
#include "../Core/EngineSubsystem.hpp"

#include "../Platform/Display.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUDevice.hpp"
#include "GPUFence.hpp"
#include "GPUSwapChain.hpp"

namespace TUK
{
	struct DisplayCreateEvent;
	struct DisplayCloseEvent;

	/**
	 * @class RenderSubsystem
	 * @brief 창별 스왑 체인을 관리하고 프레임의 렌더 명령 기록을 배치합니다.
	 */
	class RenderSubsystem : public EngineSubsystem
	{
	public:
		/**
		 * @brief 렌더링 단계 호출용 콜백 타입을 정의합니다.
		 */
		using RenderCallback = std::function<void(GPUCommandBuffer&)>;

		RenderSubsystem() noexcept;
		~RenderSubsystem() noexcept override = default;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 렌더링 자원 생성 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus OnStartup() override;

		/**
		 * @brief 프레임의 엔진 처리 시작 시 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnPreTick() override;

		/**
		 * @brief 앱의 프레임 갱신에 앞서 엔진의 일반 처리 단계에서 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnTick() override;

		/**
		 * @brief 앱의 프레임 갱신이 끝난 뒤 호출됩니다.
		 * @return 렌더링을 마치면 계속 진행, 명령 처리에 실패하면 실패
		 */
		SystemStatus OnPostTick() override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 */
		void OnShutdown() override;

		/**
		 * @brief 렌더링 콜백을 수신할 객체와 멤버 함수 포인터를 리스너로 등록합니다.
		 * @tparam TListener 리스너 객체 형식
		 * @param[in,out] listener 콜백을 수신할 리스너 객체 포인터
		 * @param[in] callback 프레임 렌더링 시 호출할 멤버 함수 포인터
		 */
		template <class TListener>
		void AddListener(TListener* listener, void (TListener::*callback)(GPUCommandBuffer&));

		/**
		 * @brief 렌더링 콜백을 수신할 상수 객체와 멤버 함수 포인터를 리스너로 등록합니다.
		 * @tparam TListener 리스너 객체 형식
		 * @param[in] listener 콜백을 수신할 상수 리스너 객체 포인터
		 * @param[in] callback 프레임 렌더링 시 호출할 상수 멤버 함수 포인터
		 */
		template <class TListener>
		void AddListener(const TListener* listener, void (TListener::*callback)(GPUCommandBuffer&) const);

		/**
		 * @brief 새 디스플레이가 생성되었을 때 해당 디스플레이용 스왑 체인을 생성합니다.
		 * @param[in] event 디스플레이 생성 이벤트 정보
		 */
		void OnDisplayCreated(const DisplayCreateEvent& event);

		/**
		 * @brief 디스플레이가 닫혔을 때 연결된 스왑 체인을 제거하고 GPU 완료를 대기합니다.
		 * @param[in] event 디스플레이 닫힘 이벤트 정보
		 */
		void OnDisplayClosed(const DisplayCloseEvent& event);

		/**
		 * @brief 화면을 그리는 데 사용하는 그래픽 장치를 반환합니다.
		 * @return 렌더링 자원을 만들고 명령을 실행하는 그래픽 장치 참조
		 */
		[[nodiscard]] GPUDevice& GetDevice() noexcept;

		/**
		 * @brief 화면을 그리는 데 사용하는 그래픽 장치의 읽기 전용 참조를 반환합니다.
		 * @return 렌더링 자원을 만들고 명령을 실행하는 그래픽 장치 상수 참조
		 */
		[[nodiscard]] const GPUDevice& GetDevice() const noexcept;

	private:
		/**
		 * @brief 프레임 렌더링 시 실행할 콜백 함수를 등록합니다.
		 * @param[in] callback 등록할 렌더링 콜백
		 */
		void AddListener(RenderCallback callback);

		/**
		 * @brief 렌더링 자원을 생성하고 명령을 실행하는 그래픽 장치.
		 */
		std::optional<GPUDevice> device;

		/**
		 * @brief 그래픽 장치 명령을 기록할 커맨드 버퍼.
		 */
		std::optional<GPUCommandBuffer> commandBuffer;

		/**
		 * @brief 디스플레이 식별자별 스왑 체인 목록.
		 */
		std::unordered_map<Display::ID, GPUSwapChain> swapChains;

		/**
		 * @brief 렌더링 명령의 실행 완료를 확인하는 펜스.
		 */
		std::optional<GPUFence> fence;

		/**
		 * @brief 프레임마다 순서대로 호출할 렌더링 콜백 목록.
		 */
		std::vector<RenderCallback> listeners;
	};

	inline RenderSubsystem::RenderSubsystem() noexcept
		: EngineSubsystem(20)
	{
	}

	template <class TInstance>
	void RenderSubsystem::AddListener(TInstance* listener, void (TInstance::*callback)(GPUCommandBuffer&))
	{
		AddListener(
			[listener, callback](GPUCommandBuffer& commandBuffer)
			{
				(listener->*callback)(commandBuffer);
			});
	}

	template <class TInstance>
	void RenderSubsystem::AddListener(const TInstance* listener, void (TInstance::*callback)(GPUCommandBuffer&) const)
	{
		AddListener(
			[listener, callback](GPUCommandBuffer& commandBuffer)
			{
				(listener->*callback)(commandBuffer);
			});
	}

	inline GPUDevice& RenderSubsystem::GetDevice() noexcept
	{
		return *device;
	}

	inline const GPUDevice& RenderSubsystem::GetDevice() const noexcept
	{
		return *device;
	}
}
