/**
 * @file
 * @brief 그래픽 장치 명령 목록 기록과 바인딩을 제공하는 `GPUCommandBuffer` 클래스를 선언합니다.
 */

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
		 * @brief 커맨드 버퍼와 명령 할당자를 초기 상태로 되돌립니다.
		 * @return 성공 시 빈 결과, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> Reset();

		/**
		 * @brief 기록한 그래픽 명령을 닫고 실행 큐에 제출합니다.
		 * @return 제출에 성공하면 빈 결과, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> Submit();

		/**
		 * @brief 엔티티의 변환 정보를 상수 버퍼로 바인딩합니다.
		 * @param[in] entity 그리기 대상 엔티티
		 * @return 성공 시 빈 결과, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> SetEntity(const Entity& entity) noexcept;

		/**
		 * @brief 카메라의 뷰·투영 행렬과 뷰포트 상태를 명령 버퍼에 설정합니다.
		 * @param[in] camera 렌더링 기준 카메라
		 * @return 성공 시 빈 결과, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> SetCamera(const Camera& camera) noexcept;

		/**
		 * @brief 머티리얼의 파이프라인 상태와 상수 데이터를 명령 버퍼에 바인딩합니다.
		 * @param[in] material 바인딩할 머티리얼 에셋
		 * @return 성공 시 빈 결과, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> SetMaterial(const MaterialAsset& material) noexcept;

		/**
		 * @brief 객체의 월드 변환 행렬을 상수 버퍼로 바인딩합니다.
		 * @param[in] worldMatrix 로컬 좌표를 월드 좌표로 변환하는 행렬
		 * @return 성공 시 빈 결과, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> SetObjectTransform(const Matrix4x4<F32>& worldMatrix) noexcept;

		/**
		 * @brief 텍스처 리소스의 상태를 전환하는 배리어 명령을 기록합니다.
		 * @param[in] texture 상태를 전환할 텍스처
		 * @param[in] stateBefore 변경 전 리소스 상태
		 * @param[in] stateAfter 변경 후 리소스 상태
		 */
		void TransitionTexture(
			const GPUTexture&     texture,
			D3D12_RESOURCE_STATES stateBefore,
			D3D12_RESOURCE_STATES stateAfter);

		/**
		 * @brief 버퍼 리소스의 상태를 전환하는 배리어 명령을 기록합니다.
		 * @param[in] buffer 상태를 전환할 GPU 버퍼
		 * @param[in] stateBefore 변경 전 리소스 상태
		 * @param[in] stateAfter 변경 후 리소스 상태
		 */
		void TransitionBuffer(
			const GPUBuffer&      buffer,
			D3D12_RESOURCE_STATES stateBefore,
			D3D12_RESOURCE_STATES stateAfter);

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
		 * @brief 그래픽 파이프라인 상태를 명령 목록에 설정합니다.
		 * @param[in] pipelineState 바인딩할 그래픽 파이프라인 상태
		 */
		void SetGPUGraphicsPipelineState(const GPUGraphicsPipelineState& pipelineState) noexcept;

		/**
		 * @brief 카메라 상수 버퍼의 가상 주소를 루트 시그니처에 바인딩합니다.
		 * @param[in] buffer 바인딩할 GPU 상수 버퍼
		 * @param[in] offset 버퍼 내 시작 바이트 오프셋
		 */
		void SetGPUCameraConstantBuffer(const GPUBuffer& buffer, U64 offset = 0) noexcept;

		/**
		 * @brief 객체 상수 버퍼의 가상 주소를 루트 시그니처에 바인딩합니다.
		 * @param[in] buffer 바인딩할 GPU 상수 버퍼
		 * @param[in] offset 버퍼 내 시작 바이트 오프셋
		 */
		void SetGPUObjectConstantBuffer(const GPUBuffer& buffer, U64 offset = 0) noexcept;

		/**
		 * @brief 머티리얼 상수 버퍼의 가상 주소를 루트 시그니처에 바인딩합니다.
		 * @param[in] buffer 바인딩할 GPU 상수 버퍼
		 * @param[in] offset 버퍼 내 시작 바이트 오프셋
		 */
		void SetGPUMaterialConstantBuffer(const GPUBuffer& buffer, U64 offset = 0) noexcept;

		/**
		 * @brief 뷰포트를 설정합니다.
		 * @param[in] viewport 클립 공간을 화면 좌표에 매핑할 뷰포트
		 */
		void SetViewport(const D3D12_VIEWPORT& viewport) noexcept;

		/**
		 * @brief 가위 영역 사각형을 설정합니다.
		 * @param[in] scissorRect 렌더링을 허용하는 화면 사각형
		 */
		void SetScissorRect(const D3D12_RECT& scissorRect) noexcept;

		/**
		 * @brief 정점 버퍼와 인덱스 버퍼를 포함한 메시를 입력 어셈블러에 바인딩합니다.
		 * @param[in] mesh 바인딩할 GPU 메시
		 */
		void SetGPUMesh(const GPUMesh& mesh) noexcept;

		/**
		 * @brief 비인덱스 방식의 정점 그리기 명령을 기록합니다.
		 * @param[in] vertexCount 그릴 정점 개수
		 * @param[in] firstVertex 정점 버퍼에서 읽기를 시작할 첫 정점 인덱스
		 */
		void Draw(U32 vertexCount, U32 firstVertex = 0);

		/**
		 * @brief 지정한 인덱스 범위를 사용해 정점을 그리는 명령을 기록합니다.
		 * @param[in] indexCount 그리기 명령에서 읽을 인덱스 수
		 * @param[in] firstIndex 인덱스 버퍼에서 읽기를 시작할 위치
		 * @param[in] baseVertex 각 인덱스에 더할 기준 정점 위치
		 */
		void DrawIndexed(U32 indexCount, U32 firstIndex = 0, I32 baseVertex = 0);

		/**
		 * @brief 렌더링 대상의 색상과 깊이 버퍼를 초기화합니다.
		 * @param[in] target 초기화할 렌더링 대상
		 * @param[in] clearColor 렌더 타깃을 초기화할 색상
		 */
		void ClearGPUTarget(const GPUTarget& target, const ColorRGBA<F32>& clearColor);

		/**
		 * @brief 지정한 렌더링 대상을 이후 그리기 명령에 연결합니다.
		 * @param[in] target 이후 그리기 명령의 색상과 깊이 출력을 받을 대상
		 */
		void SetGPUTarget(const GPUTarget& target) noexcept;

		/**
		 * @brief Direct3D 12 그래픽 명령 목록 참조를 반환합니다.
		 * @return Direct3D 12 명령 목록 참조
		 */
		[[nodiscard]] ID3D12GraphicsCommandList10& GetD3DCommandList() const noexcept;

		/**
		 * @brief Direct3D 12 명령 할당자 참조를 반환합니다.
		 * @return Direct3D 12 명령 할당자 참조
		 */
		[[nodiscard]] ID3D12CommandAllocator& GetD3DCommandAllocator() const noexcept;

		/**
		 * @brief 그래픽 장치에 연결된 명령 버퍼를 생성합니다.
		 * @param[in] device 명령 버퍼를 생성할 그래픽 장치
		 * @return 성공 시 생성된 명령 버퍼, 실패 시 오류 메시지
		 */
		[[nodiscard]] static std::expected<GPUCommandBuffer, std::string> Create(const GPUDevice& device);

	private:
		/**
		 * @brief Direct3D 12 명령 목록과 할당자 포인터로 인스턴스를 초기화합니다.
		 * @param[in] device 명령 버퍼가 속한 그래픽 장치
		 * @param[in] d3dCommandList 생성된 Direct3D 12 명령 목록
		 * @param[in] d3dCommandAllocator 생성된 Direct3D 12 명령 할당자
		 */
		explicit GPUCommandBuffer(
			const GPUDevice&                    device,
			ComPtr<ID3D12GraphicsCommandList10> d3dCommandList,
			ComPtr<ID3D12CommandAllocator>      d3dCommandAllocator) noexcept;

		/**
		 * @brief 임시 상수 버퍼 페이지에 상수 바이트 데이터를 업로드하고 위치 정보를 반환합니다.
		 * @param[in] bytes 업로드할 정렬 전 바이트 데이터
		 * @return 성공 시 업로드된 GPU 버퍼 포인터와 바이트 오프셋 쌍, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<std::pair<const GPUBuffer*, U64>, std::string> UploadConstants(
			std::span<const std::byte> bytes);

		/**
		 * @brief 해당 명령 버퍼의 그래픽 리소스를 제공하는 장치.
		 */
		const GPUDevice* device;

		/**
		 * @brief Direct3D 12 그래픽 명령 목록.
		 */
		ComPtr<ID3D12GraphicsCommandList10> d3dCommandList;

		/**
		 * @brief Direct3D 12 명령 할당자.
		 */
		ComPtr<ID3D12CommandAllocator> d3dCommandAllocator;

		/**
		 * @brief 동적 상수 데이터를 순차 할당하는 업로드 버퍼 페이지 목록.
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
		 * @brief 현재 바인딩된 렌더 타깃의 DXGI 형식.
		 */
		DXGI_FORMAT activeTargetFormat = DXGI_FORMAT_UNKNOWN;

		/**
		 * @brief 현재 패스에서 카메라 상수가 준비되었는지 여부.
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
