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
		 * @brief 리스너를 추가합니다.
		 * @tparam TListener 리스너에 사용할 타입
		 * @param listener 리스너
		 * @param callback 콜백
		 */
		template <class TListener>
		void AddListener(TListener* listener, void (TListener::*callback)(GPUCommandBuffer&));

		/**
		 * @brief 리스너를 추가합니다.
		 * @tparam TListener 리스너에 사용할 타입
		 * @param[in] listener 리스너
		 * @param callback 콜백
		 */
		template <class TListener>
		void AddListener(const TListener* listener, void (TListener::*callback)(GPUCommandBuffer&) const);

		/**
		 * @brief 디스플레이 created를 알리는 이벤트에 대응합니다.
		 * @param[in] event 이벤트
		 */
		void OnDisplayCreated(const DisplayCreateEvent& event);

		/**
		 * @brief 디스플레이 closed를 알리는 이벤트에 대응합니다.
		 * @param[in] event 이벤트
		 */
		void OnDisplayClosed(const DisplayCloseEvent& event);

		/**
		 * @brief 화면을 그리는 데 사용하는 그래픽 장치를 반환합니다.
		 * @return 렌더링 자원을 만들고 명령을 실행하는 그래픽 장치
		 */
		[[nodiscard]] GPUDevice& GetDevice() noexcept;

		/**
		 * @brief 화면을 그리는 데 사용하는 그래픽 장치를 반환합니다.
		 * @return 렌더링 자원을 만들고 명령을 실행하는 그래픽 장치
		 */
		[[nodiscard]] const GPUDevice& GetDevice() const noexcept;

	private:
		/**
		 * @brief 리스너를 추가합니다.
		 * @param callback 콜백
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
		 * @brief `listeners` 목록.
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
		AddListener([listener, callback](GPUCommandBuffer& commandBuffer)
		{
			(listener->*callback)(commandBuffer);
		});
	}

	template <class TInstance>
	void RenderSubsystem::AddListener(const TInstance* listener, void (TInstance::*callback)(GPUCommandBuffer&) const)
	{
		AddListener([listener, callback](GPUCommandBuffer& commandBuffer)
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
