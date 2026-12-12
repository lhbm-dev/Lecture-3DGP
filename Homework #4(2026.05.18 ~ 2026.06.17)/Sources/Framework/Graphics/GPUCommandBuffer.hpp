#pragma once

#include <cstddef>
#include <expected>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include <wrl/client.h>

#include <directx/d3d12.h>

#include "../Core/Common.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Matrix4x4.hpp"

#include "GPUBuffer.hpp"
#include "GPUGraphicsPipelineState.hpp"

namespace TUK
{
	class Camera;
	class Entity;
	class GPUDevice;
	class GPUMesh;
	class GPUTarget;
	class GPUTexture;
	class MaterialAsset;

	/**
	 * @class GPUCommandBuffer
	 * @brief 그래픽 장치 명령 기록, 리소스 바인딩과 명령 제출을 제공합니다.
	 */
	class GPUCommandBuffer
	{
	public:
		~GPUCommandBuffer() noexcept = default;

		GPUCommandBuffer(const GPUCommandBuffer&) = delete;
		GPUCommandBuffer& operator=(const GPUCommandBuffer&) = delete;

		GPUCommandBuffer(GPUCommandBuffer&&) noexcept = default;
		GPUCommandBuffer& operator=(GPUCommandBuffer&&) noexcept = default;

		/**
		 * @brief `GPUCommandBuffer`를 초기 상태로 되돌립니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> Reset();

		/**
		 * @brief 기록한 그래픽 명령을 닫고 실행 큐에 제출합니다.
		 * @return 제출에 성공하면 성공 상태, 명령 목록을 닫지 못하면 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> Submit();

		/**
		 * @brief 엔티티를 지정합니다.
		 * @param[in] entity 엔티티
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> SetEntity(const Entity& entity) noexcept;

		/**
		 * @brief 카메라를 지정합니다.
		 * @param[in] camera 카메라
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> SetCamera(const Camera& camera) noexcept;

		/**
		 * @brief 머터리얼을 지정합니다.
		 * @param[in] material 머터리얼
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> SetMaterial(const MaterialAsset& material) noexcept;

		/**
		 * @brief 객체 변환을 지정합니다.
		 * @param[in] worldMatrix 로컬 좌표를 월드 좌표로 변환하는 행렬
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> SetObjectTransform(const Matrix4x4<F32>& worldMatrix) noexcept;

		/**
		 * @brief 전환 텍스처를 처리합니다.
		 * @param[in] texture 텍스처
		 * @param stateBefore 변경 전 상태
		 * @param stateAfter 변경 후 상태
		 */
		void TransitionTexture(
			const GPUTexture&     texture,
			D3D12_RESOURCE_STATES stateBefore,
			D3D12_RESOURCE_STATES stateAfter);

		/**
		 * @brief 전환 버퍼를 처리합니다.
		 * @param[in] buffer 버퍼
		 * @param stateBefore 변경 전 상태
		 * @param stateAfter 변경 후 상태
		 */
		void TransitionBuffer(
			const GPUBuffer&      buffer,
			D3D12_RESOURCE_STATES stateBefore,
			D3D12_RESOURCE_STATES stateAfter);

		/**
		 * @brief 지정한 바이트 수만큼 원본 버퍼에서 대상 버퍼로 복사하는 명령을 기록합니다.
		 * @param[in] destination 복사한 데이터를 받을 버퍼
		 * @param destinationOffset 대상 버퍼에서 쓰기를 시작할 바이트 위치
		 * @param[in] source 복사할 데이터가 들어 있는 버퍼
		 * @param sourceOffset 원본 버퍼에서 읽기를 시작할 바이트 위치
		 * @param sizeInBytes 복사할 바이트 수
		 */
		void CopyGPUBuffer(
			const GPUBuffer& destination,
			U64              destinationOffset,
			const GPUBuffer& source,
			U64              sourceOffset,
			U64              sizeInBytes);

		/**
		 * @brief 그래픽 장치 그래픽 파이프라인 상태를 지정합니다.
		 * @param[in] pipelineState 파이프라인 상태
		 */
		void SetGPUGraphicsPipelineState(const GPUGraphicsPipelineState& pipelineState) noexcept;

		/**
		 * @brief 그래픽 장치 카메라 상수 버퍼를 지정합니다.
		 * @param[in] buffer 버퍼
		 * @param offset 오프셋
		 */
		void SetGPUCameraConstantBuffer(const GPUBuffer& buffer, U64 offset = 0) noexcept;

		/**
		 * @brief 그래픽 장치 객체 상수 버퍼를 지정합니다.
		 * @param[in] buffer 버퍼
		 * @param offset 오프셋
		 */
		void SetGPUObjectConstantBuffer(const GPUBuffer& buffer, U64 offset = 0) noexcept;

		/**
		 * @brief 그래픽 장치 머터리얼 상수 버퍼를 지정합니다.
		 * @param[in] buffer 버퍼
		 * @param offset 오프셋
		 */
		void SetGPUMaterialConstantBuffer(const GPUBuffer& buffer, U64 offset = 0) noexcept;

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
		 * @brief 그래픽 장치 메쉬를 지정합니다.
		 * @param[in] mesh 메쉬
		 */
		void SetGPUMesh(const GPUMesh& mesh) noexcept;

		/**
		 * @brief `GPUCommandBuffer` 렌더링 명령을 기록합니다.
		 * @param vertexCount 정점 개수
		 * @param firstVertex 시작 정점
		 */
		void Draw(U32 vertexCount, U32 firstVertex = 0);

		/**
		 * @brief 지정한 인덱스 범위를 사용해 정점을 그리는 명령을 기록합니다.
		 * @param indexCount 그리기 명령에서 읽을 인덱스 수
		 * @param firstIndex 인덱스 버퍼에서 읽기를 시작할 위치
		 * @param baseVertex 각 인덱스에 더할 정점 위치
		 */
		void DrawIndexed(U32 indexCount, U32 firstIndex = 0, I32 baseVertex = 0);

		/**
		 * @brief 그래픽 장치 대상을 초기화합니다.
		 * @param[in] target 대상
		 * @param[in] clearColor 렌더 타깃을 초기화할 색상
		 */
		void ClearGPUTarget(const GPUTarget& target, const ColorRGBA<F32>& clearColor);

		/**
		 * @brief 지정한 렌더링 대상을 이후 그리기 명령에 연결합니다.
		 * @param[in] target 이후 그리기 명령의 색상과 깊이 출력을 받을 대상
		 */
		void SetGPUTarget(const GPUTarget& target) noexcept;

		/**
		 * @brief 다이렉트3디 명령 목록을 반환합니다.
		 * @return 다이렉트3디 명령 목록 참조
		 */
		[[nodiscard]] ID3D12GraphicsCommandList10& GetD3DCommandList() const noexcept;

		/**
		 * @brief 다이렉트3디 명령 할당자를 반환합니다.
		 * @return 다이렉트3디 명령 할당자 참조
		 */
		[[nodiscard]] ID3D12CommandAllocator& GetD3DCommandAllocator() const noexcept;

		/**
		 * @brief `GPUCommandBuffer`를 생성합니다.
		 * @param[in] device 장치
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] static std::expected<GPUCommandBuffer, std::string> Create(const GPUDevice& device);

	private:
		/**
		 * @brief `GPUCommandBuffer` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] device 장치
		 * @param d3dCommandList 다이렉트3디 명령 목록
		 * @param d3dCommandAllocator 다이렉트3디 명령 할당자
		 */
		explicit GPUCommandBuffer(
			const GPUDevice&                    device,
			ComPtr<ID3D12GraphicsCommandList10> d3dCommandList,
			ComPtr<ID3D12CommandAllocator>      d3dCommandAllocator) noexcept;

		/**
		 * @brief `Constants`를 그래픽 장치에 업로드합니다.
		 * @param[in] bytes `bytes`
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<std::pair<const GPUBuffer*, U64>, std::string> UploadConstants(
			std::span<const std::byte> bytes);

		/**
		 * @brief 해당 명령 버퍼의 그래픽 리소스를 제공하는 장치.
		 */
		const GPUDevice* device;

		/**
		 * @brief 다이렉트3디 명령 목록.
		 */
		ComPtr<ID3D12GraphicsCommandList10> d3dCommandList;

		/**
		 * @brief 다이렉트3디 명령 할당자.
		 */
		ComPtr<ID3D12CommandAllocator> d3dCommandAllocator;

		/**
		 * @brief 상수 버퍼 pages 목록.
		 */
		std::vector<GPUBuffer> constantBufferPages;

		/**
		 * @brief 상수 버퍼 page 인덱스.
		 */
		USize constantBufferPageIndex = 0;

		/**
		 * @brief 상수 버퍼 오프셋.
		 */
		U64 constantBufferOffset = 0;

		/**
		 * @brief 활성 대상 형식.
		 */
		DXGI_FORMAT activeTargetFormat = DXGI_FORMAT_UNKNOWN;

		/**
		 * @brief 카메라 prepared 여부.
		 */
		bool cameraPrepared = false;
	};

	inline ID3D12GraphicsCommandList10& GPUCommandBuffer::GetD3DCommandList() const noexcept
	{
		return *d3dCommandList.Get();
	}

	inline ID3D12CommandAllocator& GPUCommandBuffer::GetD3DCommandAllocator() const noexcept
	{
		return *d3dCommandAllocator.Get();
	}

	inline GPUCommandBuffer::GPUCommandBuffer(
		const GPUDevice&                    device,
		ComPtr<ID3D12GraphicsCommandList10> d3dCommandList,
		ComPtr<ID3D12CommandAllocator>      d3dCommandAllocator) noexcept
		: device(&device)
		, d3dCommandList(std::move(d3dCommandList))
		, d3dCommandAllocator(std::move(d3dCommandAllocator))
	{
	}
}
