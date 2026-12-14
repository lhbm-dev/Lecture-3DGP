/**
 * @file
 * @brief 그래픽 장치 명령 기록, 리소스 바인딩과 제출 인터페이스를 선언합니다.
 */

#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

#include "GPUBuffer.hpp"
#include "GPUGraphicsPipelineState.hpp"

namespace TUK
{
	class GPUDevice;
	class GPUTarget;
	class GPUTexture2D;

	/**
	 * @struct GPUCommandBufferCreateInfo
	 * @brief 명령 기록에 필요한 디바이스, 할당자와 Direct3D 12 명령 목록을 정의합니다.
	 */
	struct GPUCommandBufferCreateInfo final
	{
		/**
		 * @brief 해당 명령 버퍼의 그래픽 리소스를 제공하는 장치.
		 */
		const GPUDevice* device = nullptr;

		/**
		 * @brief Direct3D 12 명령 목록.
		 */
		Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList10> d3dCommandList;

		/**
		 * @brief Direct3D 12 명령 할당자.
		 */
		Microsoft::WRL::ComPtr<ID3D12CommandAllocator> d3dCommandAllocator;
	};

	/**
	 * @class GPUCommandBuffer
	 * @brief 그래픽 장치 명령 기록, 리소스 바인딩과 명령 제출을 제공합니다.
	 */
	class GPUCommandBuffer
	{
	public:
		/**
		 * @brief 한 번의 바인딩에 사용할 수 있는 최대 텍스처 슬롯 개수.
		 */
		static constexpr U32 TEXTURE_SLOT_COUNT = 8;

		/**
		 * @brief 그래픽 루트 시그니처에서 루트 상수를 연결하는 슬롯 번호.
		 */
		static constexpr U32 ROOT_CONSTANT_SLOT = 4;

		/**
		 * @brief 루트 상수 슬롯에 설정할 수 있는 최대 32비트 값 개수.
		 */
		static constexpr U32 ROOT_CONSTANT_COUNT = 4;

		/**
		 * @brief 지정한 생성 정보로 명령을 기록할 목록과 할당자를 구성합니다.
		 * @param[in,out] createInfo 명령을 기록할 목록과 할당자를 정할 생성 정보
		 */
		explicit GPUCommandBuffer(GPUCommandBufferCreateInfo&& createInfo) noexcept;

		GPUCommandBuffer(const GPUCommandBuffer&) = delete;
		GPUCommandBuffer& operator=(const GPUCommandBuffer&) = delete;

		GPUCommandBuffer(GPUCommandBuffer&&) noexcept = default;
		GPUCommandBuffer& operator=(GPUCommandBuffer&&) noexcept = default;

		/**
		 * @brief 명령 할당자와 명령 목록을 초기화해 새 프레임 기록을 준비합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> Reset();

		/**
		 * @brief 기록한 그래픽 명령을 닫고 실행 큐에 제출합니다.
		 * @return 제출에 성공하면 성공 상태, 명령 목록을 닫지 못하면 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> Submit();

		/**
		 * @brief 지정한 상수 데이터를 그래픽 셰이더에서 읽을 수 있도록 바인딩합니다.
		 * @tparam T 셰이더에 전달할 상수 데이터의 타입
		 * @param[in] rootSlot 상수 버퍼를 연결할 루트 매개변수 슬롯
		 * @param[in] constants 그래픽 셰이더에 전달할 상수 데이터
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		template <class T>
		[[nodiscard]] std::expected<void, std::string> SetGraphicsConstants(U32 rootSlot, const T& constants);

		/**
		 * @brief 지정한 상수 데이터를 그래픽 셰이더에서 읽을 수 있도록 바인딩합니다.
		 * @tparam T 셰이더에 전달할 상수 데이터의 타입
		 * @param[in] constants 그래픽 셰이더에 전달할 상수 데이터
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		template <class T>
		[[nodiscard]] std::expected<void, std::string> SetGraphicsConstants(const T& constants);

		/**
		 * @brief 지정한 상수 데이터를 그래픽 셰이더에서 읽을 수 있도록 바인딩합니다.
		 * @param[in] rootSlot 상수 버퍼를 연결할 루트 매개변수 슬롯
		 * @param[in] bytes 그래픽 셰이더에 전달할 상수 데이터의 바이트열
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> SetGraphicsConstants(
			U32                        rootSlot,
			std::span<const std::byte> bytes);

		/**
		 * @brief 지정한 슬롯과 위치에 그래픽 셰이더의 루트 상수를 설정합니다.
		 * @param[in] rootSlot 상수를 기록할 루트 매개변수 슬롯
		 * @param[in] bytes 루트 상수에 기록할 데이터
		 * @param[in] offset 슬롯 안에서 기록을 시작할 위치
		 */
		void SetGraphicsRootConstants(U32 rootSlot, std::span<const std::byte> bytes, U32 offset = 0) noexcept;

		/**
		 * @brief 이후 그리기 명령에 사용할 그래픽 파이프라인 상태를 설정합니다.
		 * @param[in] pipelineState 바인딩할 그래픽 파이프라인 상태
		 */
		void SetGPUGraphicsPipelineState(const GPUGraphicsPipelineState& pipelineState) noexcept;

		/**
		 * @brief 셰이더에서 참조할 텍스처 배열을 디스크립터 테이블 슬롯에 바인딩합니다.
		 * @param[in] textures 각 슬롯에 바인딩할 2차원 텍스처 포인터 배열
		 * @param[in] firstView 첫 번째 슬롯에 기본 텍스처 대신 적용할 셰이더 리소스 뷰 설명
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> BindTextures(
			std::span<const GPUTexture2D* const, TEXTURE_SLOT_COUNT> textures,
			const D3D12_SHADER_RESOURCE_VIEW_DESC*                   firstView = nullptr);

		/**
		 * @brief 지정한 텍스처를 다음 사용에 필요한 리소스 상태로 전환합니다.
		 * @param[in] texture 상태를 전환할 텍스처
		 * @param[in] stateBefore 텍스처의 현재 리소스 상태
		 * @param[in] stateAfter 텍스처의 다음 리소스 상태
		 */
		void Transition(
			const GPUTexture2D&   texture,
			D3D12_RESOURCE_STATES stateBefore,
			D3D12_RESOURCE_STATES stateAfter);

		/**
		 * @brief 지정한 버퍼를 다음 사용에 필요한 리소스 상태로 전환합니다.
		 * @param[in] buffer 상태를 전환할 그래픽 장치 버퍼
		 * @param[in] stateBefore 버퍼의 현재 리소스 상태
		 * @param[in] stateAfter 버퍼의 다음 리소스 상태
		 */
		void Transition(const GPUBuffer& buffer, D3D12_RESOURCE_STATES stateBefore, D3D12_RESOURCE_STATES stateAfter);

		/**
		 * @brief 지정한 바이트 수만큼 원본 버퍼에서 대상 버퍼로 복사하는 명령을 기록합니다.
		 * @param[in] destination 복사한 데이터를 받을 버퍼
		 * @param[in] destinationOffset 대상 버퍼에서 쓰기를 시작할 바이트 위치
		 * @param[in] source 복사할 데이터가 들어 있는 버퍼
		 * @param[in] sourceOffset 원본 버퍼에서 읽기를 시작할 바이트 위치
		 * @param[in] sizeInBytes 복사할 바이트 수
		 */
		void CopyGPUBuffer(
			const GPUBuffer& destination,
			U64              destinationOffset,
			const GPUBuffer& source,
			U64              sourceOffset,
			U64              sizeInBytes);

		/**
		 * @brief 프리미티브 토폴로지를 지정합니다.
		 * @param[in] primitive 그리기 명령에 적용할 프리미티브 토폴로지
		 */
		void SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY primitive) noexcept;

		/**
		 * @brief 뷰포트를 지정합니다.
		 * @param[in] viewport 클립 공간을 화면 좌표에 매핑할 뷰포트
		 */
		void SetViewport(const D3D12_VIEWPORT& viewport) noexcept;

		/**
		 * @brief 가위 영역 사각형을 지정합니다.
		 * @param[in] scissorRect 렌더링을 허용하는 화면 사각형
		 */
		void SetScissorRect(const D3D12_RECT& scissorRect) noexcept;

		/**
		 * @brief 지정한 슬롯에 그리기 명령에서 읽을 정점 버퍼를 연결합니다.
		 * @param[in] slot 정점 버퍼를 연결할 입력 슬롯
		 * @param[in] view 정점 데이터의 범위와 간격을 담은 버퍼 뷰
		 */
		void SetVertexBuffer(U32 slot, const D3D12_VERTEX_BUFFER_VIEW& view) noexcept;

		/**
		 * @brief 인덱스 그리기 명령에서 읽을 인덱스 버퍼를 연결합니다.
		 * @param[in] view 인덱스 데이터의 범위와 형식을 담은 버퍼 뷰
		 */
		void SetIndexBuffer(const D3D12_INDEX_BUFFER_VIEW& view) noexcept;

		/**
		 * @brief 비인덱스 정점 범위를 그리는 명령을 기록합니다.
		 * @param[in] vertexCount 그릴 정점 개수
		 * @param[in] firstVertex 정점 버퍼에서 읽기를 시작할 정점 인덱스
		 */
		void Draw(U32 vertexCount, U32 firstVertex = 0);

		/**
		 * @brief 지정한 인덱스 범위를 사용해 정점을 그리는 명령을 기록합니다.
		 * @param[in] indexCount 그리기 명령에서 읽을 인덱스 수
		 * @param[in] firstIndex 인덱스 버퍼에서 읽기를 시작할 위치
		 * @param[in] baseVertex 각 인덱스에 더할 정점 오프셋
		 */
		void DrawIndexed(U32 indexCount, U32 firstIndex = 0, I32 baseVertex = 0);

		/**
		 * @brief 지정한 정점 범위를 여러 인스턴스로 그리는 명령을 기록합니다.
		 * @param[in] vertexCountPerInstance 인스턴스 하나를 그릴 정점 수
		 * @param[in] instanceCount 그릴 인스턴스 수
		 * @param[in] firstVertex 정점 버퍼에서 읽기를 시작할 위치
		 * @param[in] firstInstance 인스턴스 데이터에서 읽기를 시작할 위치
		 */
		void DrawInstanced(U32 vertexCountPerInstance, U32 instanceCount, U32 firstVertex = 0, U32 firstInstance = 0);

		/**
		 * @brief 인덱스 버퍼를 사용해 여러 인스턴스를 그리는 명령을 기록합니다.
		 * @param[in] indexCountPerInstance 인스턴스 하나를 그릴 인덱스 수
		 * @param[in] instanceCount 그릴 인스턴스 수
		 * @param[in] firstIndex 인덱스 버퍼에서 읽기를 시작할 위치
		 * @param[in] baseVertex 각 인덱스에 더할 정점 오프셋
		 * @param[in] firstInstance 인스턴스 데이터에서 읽기를 시작할 위치
		 */
		void DrawIndexedInstanced(
			U32 indexCountPerInstance,
			U32 instanceCount,
			U32 firstIndex = 0,
			I32 baseVertex = 0,
			U32 firstInstance = 0);

		/**
		 * @brief 지정한 사각형 안의 렌더 타깃을 지정한 색으로 채웁니다.
		 * @param[in] color 렌더 타깃을 채울 적색·녹색·청색·투명도 값
		 * @param[in] rect 초기화할 렌더 타깃 영역
		 */
		void ClearRenderTarget(const F32 (&color)[4], const D3D12_RECT& rect) noexcept;

		/**
		 * @brief 지정한 사각형 안의 깊이·스텐실 버퍼를 초기화합니다.
		 * @param[in] depth 깊이 버퍼에 기록할 초기 깊이 값
		 * @param[in] rect 깊이·스텐실을 초기화할 영역
		 */
		void ClearDepthStencil(F32 depth, const D3D12_RECT& rect) noexcept;

		/**
		 * @brief 지정한 렌더링 대상을 이후 그리기 명령에 연결합니다.
		 * @param[in] target 이후 그리기 명령의 색상과 깊이 출력을 받을 대상
		 */
		void SetGPUTarget(const GPUTarget& target) noexcept;

		/**
		 * @brief 현재 렌더 타깃이 사용하는 픽셀 형식을 반환합니다.
		 * @return 현재 렌더 타깃의 픽셀 저장 형식
		 */
		[[nodiscard]] DXGI_FORMAT GetActiveTargetFormat() const noexcept;

		/**
		 * @brief 활성 대상 경계를 반환합니다.
		 * @return 활성 대상 경계 참조
		 */
		[[nodiscard]] const D3D12_RECT& GetActiveTargetBounds() const noexcept;

		/**
		 * @brief 활성 뷰포트를 반환합니다.
		 * @return 활성 뷰포트 참조
		 */
		[[nodiscard]] const D3D12_VIEWPORT& GetActiveViewport() const noexcept;

		/**
		 * @brief Direct3D 12 명령 목록을 반환합니다.
		 * @return Direct3D 12 명령 목록 참조
		 */
		[[nodiscard]] ID3D12GraphicsCommandList10& GetD3DCommandList() const noexcept;

		/**
		 * @brief Direct3D 12 명령 할당자를 반환합니다.
		 * @return Direct3D 12 명령 할당자 참조
		 */
		[[nodiscard]] ID3D12CommandAllocator& GetD3DCommandAllocator() const noexcept;

	private:
		/**
		 * @brief 상수 바이트열을 업로드 버퍼 페이지에 복사하고 할당된 위치를 반환합니다.
		 * @param[in] bytes 업로드할 상수 데이터의 바이트 뷰
		 * @return 할당된 상수 버퍼 포인터와 오프셋 쌍, 실패 시 오류 문자열
		 */
		[[nodiscard]] std::expected<std::pair<const GPUBuffer*, U64>, std::string> UploadConstants(
			std::span<const std::byte> bytes);

		/**
		 * @brief 해당 명령 버퍼의 그래픽 리소스를 제공하는 장치.
		 */
		const GPUDevice* device;

		/**
		 * @brief Direct3D 12 명령 목록.
		 */
		Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList10> d3dCommandList;

		/**
		 * @brief Direct3D 12 명령 할당자.
		 */
		Microsoft::WRL::ComPtr<ID3D12CommandAllocator> d3dCommandAllocator;

		/**
		 * @brief 상수 버퍼 페이지 목록.
		 */
		std::vector<GPUBuffer> constantBufferPages;

		/**
		 * @brief 현재 사용 중인 상수 버퍼 페이지 인덱스.
		 */
		USize constantBufferPageIndex = 0;

		/**
		 * @brief 현재 상수 버퍼 페이지 내 다음 쓰기 오프셋.
		 */
		U64 constantBufferOffset = 0;

		/**
		 * @brief 텍스처 디스크립터 힙 페이지 목록.
		 */
		std::vector<Microsoft::WRL::ComPtr<ID3D12DescriptorHeap>> textureDescriptorPages;

		/**
		 * @brief 텍스처 디스크립터 개수.
		 */
		USize textureDescriptorCount = 0;

		/**
		 * @brief 활성 대상 형식.
		 */
		DXGI_FORMAT activeTargetFormat = DXGI_FORMAT_UNKNOWN;

		/**
		 * @brief 활성 렌더 타깃 뷰.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE activeRTV{};

		/**
		 * @brief 활성 깊이 스텐실 뷰.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE activeDSV{};

		/**
		 * @brief 활성 대상 경계.
		 */
		D3D12_RECT activeTargetBounds{};

		/**
		 * @brief 활성 뷰포트.
		 */
		D3D12_VIEWPORT activeViewport{};
	};

	inline GPUCommandBuffer::GPUCommandBuffer(GPUCommandBufferCreateInfo&& createInfo) noexcept
		: device(createInfo.device)
		, d3dCommandList(std::move(createInfo.d3dCommandList))
		, d3dCommandAllocator(std::move(createInfo.d3dCommandAllocator))
	{
		ASSERT_FMT(this->device, "device가 nullptr입니다.");
		ASSERT_FMT(this->d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");
		ASSERT_FMT(this->d3dCommandAllocator.Get(), "d3dCommandAllocator가 nullptr입니다.");
	}

	inline DXGI_FORMAT GPUCommandBuffer::GetActiveTargetFormat() const noexcept
	{
		return activeTargetFormat;
	}

	inline const D3D12_RECT& GPUCommandBuffer::GetActiveTargetBounds() const noexcept
	{
		return activeTargetBounds;
	}

	inline const D3D12_VIEWPORT& GPUCommandBuffer::GetActiveViewport() const noexcept
	{
		return activeViewport;
	}

	inline ID3D12GraphicsCommandList10& GPUCommandBuffer::GetD3DCommandList() const noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");
		return *d3dCommandList.Get();
	}

	inline ID3D12CommandAllocator& GPUCommandBuffer::GetD3DCommandAllocator() const noexcept
	{
		ASSERT_FMT(d3dCommandAllocator.Get(), "d3dCommandAllocator가 nullptr입니다.");
		return *d3dCommandAllocator.Get();
	}

	template <class T>
	inline std::expected<void, std::string> GPUCommandBuffer::SetGraphicsConstants(U32 rootSlot, const T& constants)
	{
		static_assert(std::is_trivially_copyable_v<T>, "상수 버퍼 타입은 trivially copyable이어야 합니다.");
		return SetGraphicsConstants(rootSlot, std::as_bytes(std::span(&constants, 1)));
	}

	template <class T>
	inline std::expected<void, std::string> GPUCommandBuffer::SetGraphicsConstants(const T& constants)
	{
		return SetGraphicsConstants(T::ROOT_SLOT, constants);
	}
}
