/**
 * @file
 * @brief 창별 스왑 체인 관리와 프레임 렌더링 명령 기록 인터페이스를 선언합니다.
 */

#pragma once

#include <optional>
#include <span>

#include <wrl/client.h>

#include "../Core/Delegate.hpp"
#include "../Core/EngineSubsystem.hpp"

#include "../Platform/Display.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUConstants.hpp"
#include "GPUDevice.hpp"
#include "GPUFence.hpp"
#include "GPUGraphicsPipeline.hpp"
#include "GPUSwapChain.hpp"
#include "GPUTarget.hpp"
#include "GPUTexture2D.hpp"

namespace TUK
{
	struct DisplayCreateEvent;
	struct DisplayCloseEvent;
	class LightBase;
	class TrailRenderer;
	class WorldBase;

	/**
	 * @class RenderSubsystem
	 * @brief 창별 스왑 체인 관리와 프레임 렌더링 명령 기록 기능을 제공합니다.
	 */
	class RenderSubsystem : public EngineSubsystem
	{
		friend class TrailRenderer;

	public:
		/**
		 * @brief 메시 데칼을 합성할 컬러 타깃의 형식.
		 */
		static constexpr DXGI_FORMAT MESH_DECAL_TARGET_FORMAT = DXGI_FORMAT_R8G8B8A8_UNORM;

		RenderSubsystem() noexcept;

		/**
		 * @brief 메시 데칼 파이프라인을 처음 사용할 때 생성합니다.
		 * @param[in,out] context 셰이더 에셋을 불러올 실행 컨텍스트
		 * @return 파이프라인을 사용할 수 있으면 참
		 */
		[[nodiscard]] bool PrepareMeshDecalPipeline(SystemContext& context);

		/**
		 * @brief 준비된 메시 데칼 파이프라인을 반환합니다.
		 * @return 해당 서브시스템이 소유한 파이프라인, 아직 준비되지 않았으면 널 값
		 */
		[[nodiscard]] const GPUGraphicsPipeline* GetMeshDecalPipeline() const noexcept;

		/**
		 * @brief 주 방향광에서 불투명 메시의 깊이를 기록합니다.
		 * @param[in,out] context 깊이 셰이더를 불러올 실행 컨텍스트
		 * @param[in] world 지형과 그림자를 드리울 메시가 있는 월드
		 * @return 해당 월드의 광원 뷰·투영 행렬, 그림자 맵을 생성하지 못하면 빈 값
		 */
		[[nodiscard]] std::optional<Matrix4x4<F32>> RenderDirectionalShadowMap(
			SystemContext& context,
			const WorldBase& world);

		/**
		 * @brief 지형을 그릴 때 바인딩할 주 방향광 깊이 텍스처를 반환합니다.
		 * @return 준비한 깊이 텍스처, 자원이 없으면 널 값
		 */
		[[nodiscard]] const GPUTexture2D* GetDirectionalShadowMap() const noexcept;

		/**
		 * @brief 등록된 광원의 상수 배열을 현재 그래픽 명령 버퍼에 바인딩합니다.
		 * @param[in] view 점광원 위치를 뷰 공간으로 변환할 행렬
		 * @param[in] lights 월드에 등록된 광원 목록
		 * @param[in] shadowViewProjection 해당 월드에서 기록한 광원 뷰·투영 행렬
		 * @return 바인딩에 성공하면 빈 결과, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> BindLights(
			const Matrix4x4<F32>& view,
			std::span<const LightBase* const> lights,
			const std::optional<Matrix4x4<F32>>& shadowViewProjection = std::nullopt);

		/**
		 * @brief 화면 가장자리 블러의 입력으로 사용할 장면 컬러 타깃을 바인딩합니다.
		 * @param[in,out] context 후처리 셰이더를 불러올 실행 컨텍스트
		 * @return 장면 컬러 타깃을 바인딩했는지 여부
		 * @note 성공하면 장면을 그린 뒤 EndEdgeBlur를 호출해야 합니다.
		 */
		[[nodiscard]] bool BeginEdgeBlur(SystemContext& context);

		/**
		 * @brief 지정한 영역의 장면 색상에 블러를 적용해 백 버퍼에 합성합니다.
		 * @param[in] region 해당 카메라가 그린 화면 영역
		 * @param[in] strength 0부터 1 사이의 블러 강도
		 * @pre BeginEdgeBlur로 장면 컬러 타깃을 바인딩해야 합니다.
		 */
		void EndEdgeBlur(const D3D12_RECT& region, F32 strength);

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 렌더링 자원 생성 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus OnStartup([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 프레임의 엔진 처리 시작 시 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 계속 진행 상태
		 */
		SystemStatus OnPreTick([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 앱의 프레임 갱신에 앞서 엔진의 일반 처리 단계에서 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 계속 진행 상태
		 */
		SystemStatus OnTick([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 앱의 프레임 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 렌더링을 마치면 계속 진행, 명령 처리에 실패하면 실패
		 */
		SystemStatus OnPostTick([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnShutdown([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 렌더링 명령을 기록하는 프레임 콜백을 등록할 수 있게 합니다.
		 * @return 현재 실행 컨텍스트를 전달하는 델리게이트
		 */
		[[nodiscard]] Delegate<SystemContext&>& OnRender() noexcept;

		/**
		 * @brief 새로 만들어진 디스플레이에 렌더링 자원을 준비합니다.
		 * @param[in] event 렌더링 자원을 준비할 디스플레이의 생성 이벤트
		 */
		void OnDisplayCreate(const DisplayCreateEvent& event);

		/**
		 * @brief 닫힌 디스플레이의 렌더링 자원을 정리합니다.
		 * @param[in] event 렌더링 자원을 정리할 디스플레이의 닫힘 이벤트
		 */
		void OnDisplayClose(const DisplayCloseEvent& event);

		/**
		 * @brief 화면을 그리는 데 사용하는 그래픽 장치를 반환합니다.
		 * @return 렌더링 자원을 만들고 명령을 실행하는 그래픽 장치
		 */
		[[nodiscard]] GPUDevice& GetGPUDevice() noexcept;

		/**
		 * @brief 화면을 그리는 데 사용하는 그래픽 장치를 반환합니다.
		 * @return 렌더링 자원을 만들고 명령을 실행하는 그래픽 장치
		 */
		[[nodiscard]] const GPUDevice& GetGPUDevice() const noexcept;

		/**
		 * @brief 현재 렌더링 명령을 기록할 커맨드 버퍼를 반환합니다.
		 * @pre 렌더링 콜백에서 명령을 기록하는 동안 호출해야 합니다.
		 * @return 현재 프레임의 렌더링 명령을 기록하는 커맨드 버퍼
		 */
		[[nodiscard]] GPUCommandBuffer& GetGPUCommandBuffer() noexcept;

	private:
		/**
		 * @struct DirectionalShadowTarget
		 * @brief 주 방향광 깊이 패스에 필요한 GPU 자원을 정의합니다.
		 */
		struct DirectionalShadowTarget
		{
			/**
			 * @brief 깊이 기록 후 지형 셰이더가 읽는 텍스처.
			 */
			GPUTexture2D depth;

			/**
			 * @brief 깊이 스텐실 뷰를 소유한 디스크립터 힙.
			 */
			Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvHeap;

			/**
			 * @brief 불투명 메시의 깊이를 기록하는 파이프라인.
			 */
			GPUGraphicsPipeline pipeline;
		};

		/**
		 * @struct EdgeBlurTarget
		 * @brief 화면 가장자리 블러에 필요한 GPU 자원을 정의합니다.
		 */
		struct EdgeBlurTarget
		{
			/**
			 * @brief 장면 색상을 기록하고 샘플링할 텍스처.
			 */
			GPUTexture2D sceneColor;

			/**
			 * @brief 장면 컬러 렌더 타깃 뷰를 보유하는 디스크립터 힙.
			 */
			Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvHeap;

			/**
			 * @brief 장면을 백 버퍼에 합성할 파이프라인.
			 */
			GPUGraphicsPipeline pipeline;

			/**
			 * @brief 해당 장면 타깃의 첫 블러 그리기 명령을 로그에 기록했는지 여부.
			 */
			bool hasLoggedDraw = false;
		};

		/**
		 * @brief 지정한 컬러 타깃 형식의 공용 트레일 파이프라인을 준비하고 반환합니다.
		 * @param[in,out] context 셰이더를 불러올 컨텍스트
		 * @param[in] format 활성 컬러 타깃의 형식
		 * @return 서브시스템이 소유한 파이프라인, 생성할 수 없으면 널 포인터
		 */
		[[nodiscard]] const GPUGraphicsPipeline* GetTrailPipeline(SystemContext& context, DXGI_FORMAT format);

		/**
		 * @brief 주 방향광 깊이 텍스처와 파이프라인을 생성합니다.
		 * @param[in,out] context 깊이 셰이더를 불러올 실행 컨텍스트
		 * @return 생성한 깊이 패스 자원, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<DirectionalShadowTarget, std::string> CreateDirectionalShadowTarget(
			SystemContext& context);

		/**
		 * @brief 백 버퍼 크기에 맞는 장면 컬러 타깃과 블러 파이프라인을 생성합니다.
		 * @param[in,out] context 후처리 셰이더를 불러올 실행 컨텍스트
		 * @param[in] backBufferDescription 장면 컬러 타깃 크기와 형식의 기준
		 * @return 생성한 GPU 자원, 준비에 실패하면 빈 값
		 */
		[[nodiscard]] std::optional<EdgeBlurTarget> CreateEdgeBlurTarget(
			SystemContext& context,
			const D3D12_RESOURCE_DESC& backBufferDescription);

		/**
		 * @brief 하드웨어 어댑터를 탐색해 그래픽 장치와 공용 루트 시그니처를 생성합니다.
		 * @return 그래픽 장치를 생성한 결과, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUDevice, std::string> CreateDevice() const;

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
		 * @brief 디스플레이별 장면 컬러 타깃과 후처리 자원.
		 */
		std::unordered_map<Display::ID, std::optional<EdgeBlurTarget>> edgeBlurTargets;

		/**
		 * @brief 현재 렌더링 콜백이 합성할 백 버퍼 타깃.
		 */
		const GPUTarget* activeBackBuffer = nullptr;

		/**
		 * @brief 현재 디스플레이에 사용할 가장자리 블러 자원 캐시.
		 */
		std::optional<EdgeBlurTarget>* activeEdgeBlurTarget = nullptr;

		/**
		 * @brief 렌더링 명령의 실행 완료를 확인하는 펜스.
		 */
		std::optional<GPUFence> fence;

		/**
		 * @brief 모든 메시 데칼 드로우에 재사용하는 그래픽스 파이프라인.
		 */
		std::optional<GPUGraphicsPipeline> meshDecalPipeline;

		/**
		 * @brief 컬러 타깃 형식별 트레일 파이프라인과 생성 실패 기록.
		 */
		std::unordered_map<DXGI_FORMAT, std::optional<GPUGraphicsPipeline>> trailPipelines;

		/**
		 * @brief 카메라들이 공유하는 주 방향광 깊이 패스 자원.
		 */
		std::optional<DirectionalShadowTarget> directionalShadowTarget;

		/**
		 * @brief 렌더 타깃을 설정한 뒤 등록된 렌더링 콜백을 호출하는 델리게이트.
		 */
		Delegate<SystemContext&> onRender;
	};

	inline RenderSubsystem::RenderSubsystem() noexcept
		: EngineSubsystem(20)
	{
	}

	inline Delegate<SystemContext&>& RenderSubsystem::OnRender() noexcept
	{
		return onRender;
	}

	inline GPUDevice& RenderSubsystem::GetGPUDevice() noexcept
	{
		return *device;
	}

	inline const GPUDevice& RenderSubsystem::GetGPUDevice() const noexcept
	{
		return *device;
	}

	inline GPUCommandBuffer& RenderSubsystem::GetGPUCommandBuffer() noexcept
	{
		return *commandBuffer;
	}
}
