/**
 * @file
 * @brief DirectX 12 지연 렌더링 장치, G-버퍼, 파이프라인 상태 및 상수 업로드를 관리하는 렌더 시스템을 선언합니다.
 */

#pragma once

#include <array>
#include <cstdint>
#include <cstring>
#include <expected>
#include <span>
#include <string>

#include <windows.h>
#include <wrl.h>

#include <d3d12.h>
#include <dxgi1_6.h>

#include "ColorRGBA.hpp"
#include "Matrix4x4.hpp"
#include "Singleton.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	class Camera;
	class Light;
	class Mesh;
	class Material;

	/**
	 * @class RenderSystem
	 * @brief DirectX 12 렌더링 장치와 프레임 명령을 관리합니다.
	 */
	class RenderSystem final : public Singleton<RenderSystem>
	{
	public:
		/**
		 * @struct CameraConstants
		 * @brief 카메라의 뷰 및 투영 행렬을 셰이더에 전달하는 상수 레이아웃을 정의합니다.
		 */
		struct alignas(256) CameraConstants final
		{
			/**
			 * @brief 뷰 행렬.
			 */
			Matrix4x4 viewMatrix;

			/**
			 * @brief 투영 행렬.
			 */
			Matrix4x4 projectionMatrix;
		};

		/**
		 * @struct LightConstants
		 * @brief 셰이더로 전달할 조명 상수 데이터를 정의합니다.
		 */
		struct alignas(256) LightConstants final
		{
			/**
			 * @brief 주변광 색상.
			 */
			Vector4D ambientColor;

			/**
			 * @brief 각 광원의 색상과 세기를 담은 배열.
			 */
			Vector4D lights[8];

			/**
			 * @brief 각 광원의 월드 공간 방향 벡터 배열.
			 */
			Vector4D lightDirs[8];

			/**
			 * @brief 셰이더에 전달할 카메라의 월드 위치.
			 */
			Vector3D cameraPosition;

			/**
			 * @brief 셰이더에서 조명을 계산할 때 사용할 광원의 수.
			 */
			uint32_t activeLightCount;
		};

		/**
		 * @struct ObjectConstants
		 * @brief 개별 객체의 월드 행렬을 셰이더에 전달하는 상수 레이아웃을 정의합니다.
		 */
		struct alignas(256) ObjectConstants final
		{
			/**
			 * @brief 로컬 좌표를 월드 좌표로 변환하는 행렬.
			 */
			Matrix4x4 worldMatrix;
		};

		/**
		 * @struct MaterialConstants
		 * @brief 표면 색상을 셰이더에 전달하는 머티리얼 상수 레이아웃을 정의합니다.
		 */
		struct alignas(256) MaterialConstants final
		{
			/**
			 * @brief 색상.
			 */
			ColorRGBA color;
		};

		RenderSystem() = default;
		~RenderSystem() override = default;

		/**
		 * @brief 해당 창의 렌더링 환경을 초기화합니다.
		 * @param hWnd 렌더링 결과가 표시될 창의 핸들
		 * @return 렌더링 자원을 준비하면 성공 상태, 초기화에 실패하면 오류 메시지
		 */
		std::expected<void, std::wstring> Initialize(HWND hWnd);

		/**
		 * @brief 제출된 그래픽 작업이 끝날 때까지 기다린 뒤 렌더링 버퍼와 장치 자원을 정리합니다.
		 */
		void Release();

		/**
		 * @brief 이번 프레임의 그리기 명령을 기록할 수 있도록 렌더링 상태를 준비합니다.
		 * @return 이번 프레임의 명령 기록 시작 가능 여부
		 */
		bool BeginFrame();

		/**
		 * @brief 프레임을 종료합니다.
		 */
		void EndFrame();

		/**
		 * @brief 렌더링을 마친 뒷면 버퍼를 화면에 표시합니다.
		 */
		void Present();

		/**
		 * @brief 지정한 카메라를 이후 렌더링의 시점으로 설정합니다.
		 * @param[in] newCamera 뷰와 투영 행렬을 제공할 카메라
		 */
		void SetCamera(Camera* newCamera);

		/**
		 * @brief 지정한 광원 목록을 현재 장면의 조명에 반영합니다.
		 * @param newLights 현재 장면의 조명을 계산할 때 사용할 광원 목록
		 */
		void SetLights(std::span<Light* const> newLights);

		/**
		 * @brief 지정한 그래픽 파이프라인 상태를 이후 그리기 명령에 적용합니다.
		 * @param[in] pipelineState 이후 그리기 명령에 적용할 그래픽 파이프라인 상태
		 */
		void SetPipelineState(ID3D12PipelineState* pipelineState);

		/**
		 * @brief 이후 그리기 명령이 읽을 정점 버퍼를 연결합니다.
		 * @param[in] vertexBufferView 정점 데이터의 범위와 간격을 담은 버퍼 뷰
		 */
		void SetVertexBuffer(const D3D12_VERTEX_BUFFER_VIEW& vertexBufferView);

		/**
		 * @brief 이후 인덱스 그리기 명령이 읽을 인덱스 버퍼를 연결합니다.
		 * @param[in] indexBufferView 인덱스 데이터의 범위와 형식을 담은 버퍼 뷰
		 */
		void SetIndexBuffer(const D3D12_INDEX_BUFFER_VIEW& indexBufferView);

		/**
		 * @brief 인덱스 기반 인스턴싱 그리기 명령을 기록합니다.
		 * @param indexCountPerInstance 인스턴스당 인덱스 수
		 * @param instanceCount 인스턴스 개수
		 * @param startIndexLocation 시작 인덱스 위치
		 * @param baseVertexLocation 기본 정점 위치
		 * @param startInstanceLocation 시작 인스턴스 위치
		 */
		void DrawIndexedInstanced(
			UINT indexCountPerInstance,
			UINT instanceCount,
			UINT startIndexLocation,
			INT  baseVertexLocation,
			UINT startInstanceLocation);

		/**
		 * @brief 지정한 정점 범위를 여러 인스턴스로 그리는 명령을 기록합니다.
		 * @param vertexCountPerInstance 인스턴스 하나를 그릴 정점 수
		 * @param instanceCount 그릴 인스턴스 수
		 * @param startVertexLocation 정점 버퍼에서 읽기를 시작할 위치
		 * @param startInstanceLocation 인스턴스 데이터에서 읽기를 시작할 위치
		 */
		void DrawInstanced(
			UINT vertexCountPerInstance,
			UINT instanceCount,
			UINT startVertexLocation,
			UINT startInstanceLocation);

		/**
		 * @brief 지연 렌더링 G-버퍼를 읽어 전체 화면 조명 합성 패스를 실행합니다.
		 */
		void ExecuteLightingPass();

		/**
		 * @brief 현재 렌더 타깃을 활성 백 버퍼로 전환합니다.
		 */
		void SetRenderTargetToBackBuffer();

		/**
		 * @brief 장치를 반환합니다.
		 * @return 장치 포인터
		 */
		[[nodiscard]] ID3D12Device* GetDevice() const noexcept;

		/**
		 * @brief 명령 목록을 반환합니다.
		 * @return 명령 목록 포인터
		 */
		[[nodiscard]] ID3D12GraphicsCommandList* GetCommandList() const noexcept;

		/**
		 * @brief 뷰포트를 반환합니다.
		 * @return 뷰포트 참조
		 */
		[[nodiscard]] const D3D12_VIEWPORT& GetViewport() const noexcept;

		/**
		 * @brief 기본 루트 서명을 반환합니다.
		 * @return 기본 루트 서명 포인터
		 */
		[[nodiscard]] ID3D12RootSignature* GetDefaultRootSignature() const noexcept;

		/**
		 * @brief 기본 파이프라인 상태를 반환합니다.
		 * @return 기본 파이프라인 상태 포인터
		 */
		[[nodiscard]] ID3D12PipelineState* GetDefaultPipelineState() const noexcept;

		/**
		 * @brief 사용자 인터페이스 파이프라인 상태를 반환합니다.
		 * @return 사용자 인터페이스 파이프라인 상태 포인터
		 */
		[[nodiscard]] ID3D12PipelineState* GetUIPipelineState() const noexcept;

		/**
		 * @brief 조명 파이프라인 상태를 반환합니다.
		 * @return 조명 파이프라인 상태 포인터
		 */
		[[nodiscard]] ID3D12PipelineState* GetLightingPipelineState() const noexcept;

		/**
		 * @brief 객체 상수를 지정합니다.
		 * @param[in] newData 데이터
		 */
		void SetObjectConstants(const ObjectConstants& newData);

		/**
		 * @brief 머티리얼 상수를 지정합니다.
		 * @param[in] newData 데이터
		 */
		void SetMaterialConstants(const MaterialConstants& newData);

		/**
		 * @brief 메시 인스턴싱 렌더링 명령을 기록합니다.
		 * @param[in] mesh 렌더링할 메시
		 * @param[in] material 적용할 머티리얼
		 * @param[in] worldMatrices 인스턴스별 월드 변환 행렬 목록
		 */
		void DrawMeshInstanced(Mesh* mesh, Material* material, std::span<const Matrix4x4> worldMatrices);

	private:
		/**
		 * @brief 장치를 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		std::expected<void, std::wstring> CreateDevice();

		/**
		 * @brief 명령 객체 목록을 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		std::expected<void, std::wstring> CreateCommandObjects();

		/**
		 * @brief 스왑 체인을 생성합니다.
		 * @param hWnd 윈도우 32비트 창 핸들
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		std::expected<void, std::wstring> CreateSwapChain(HWND hWnd);

		/**
		 * @brief 디스크립터 힙을 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		std::expected<void, std::wstring> CreateDescriptorHeaps();

		/**
		 * @brief 지연 렌더링에 사용할 G-버퍼 렌더 타깃 리소스를 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		std::expected<void, std::wstring> CreateGBuffers();

		/**
		 * @brief 루트 서명을 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		std::expected<void, std::wstring> CreateRootSignature();

		/**
		 * @brief 파이프라인 상태를 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		std::expected<void, std::wstring> CreatePipelineStates();

		/**
		 * @brief 상수 버퍼를 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		std::expected<void, std::wstring> CreateConstantBuffer();

		/**
		 * @brief 동기화 객체 목록을 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		std::expected<void, std::wstring> CreateSyncObjects();

		/**
		 * @brief 상수 데이터를 그래픽 장치에 업로드합니다.
		 * @tparam T 연산 대상의 타입
		 * @param[in] newData 데이터
		 * @return 업로드한 상수 데이터의 그래픽 처리 장치 가상 주소
		 */
		template <class T>
		[[nodiscard]] D3D12_GPU_VIRTUAL_ADDRESS UploadConstantsData(const T& newData);

		/**
		 * @brief 다음 프레임으로 이동합니다.
		 */
		void MoveToNextFrame();

		/**
		 * @brief 그래픽 장치에 제출한 작업이 완료될 때까지 기다립니다.
		 */
		void WaitForGpu();

		/**
		 * @brief 스왑 체인에서 사용하는 백 버퍼의 개수.
		 */
		static constexpr uint32_t BackBufferCount{ 2 };

		/**
		 * @brief 프레임당 상수 버퍼의 최대 크기(8MB).
		 */
		static constexpr uint32_t MaxConstantBufferSize{ 1024 * 1024 * 8 }; // 8MB

		/**
		 * @brief 너비.
		 */
		uint32_t width{ 800 };

		/**
		 * @brief 높이.
		 */
		uint32_t height{ 600 };

		/**
		 * @brief 해당 렌더링 시스템의 그래픽 리소스를 생성하는 장치.
		 */
		Microsoft::WRL::ComPtr<ID3D12Device> device;

		/**
		 * @brief 명령 큐.
		 */
		Microsoft::WRL::ComPtr<ID3D12CommandQueue> commandQueue;

		/**
		 * @brief 명령 할당자.
		 */
		Microsoft::WRL::ComPtr<ID3D12CommandAllocator> commandAllocators[BackBufferCount];

		/**
		 * @brief 해당 렌더링 시스템에서 그림 명령을 기록하는 명령 목록.
		 */
		Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commandList;

		/**
		 * @brief 스왑 체인.
		 */
		Microsoft::WRL::ComPtr<IDXGISwapChain3> swapChain;

		/**
		 * @brief 해당 렌더링 시스템이 현재 사용하는 프레임의 인덱스.
		 */
		uint32_t frameIndex{ 0 };

		/**
		 * @brief 렌더 타깃 뷰 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvHeap;

		/**
		 * @brief 깊이 스텐실 뷰 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvHeap;

		/**
		 * @brief 셰이더 리소스 뷰 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> srvHeap;

		/**
		 * @brief G-버퍼 렌더 타깃 뷰 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> gbufferRtvHeap;

		/**
		 * @brief 렌더 타깃 뷰 디스크립터 크기.
		 */
		uint32_t rtvDescriptorSize{ 0 };

		/**
		 * @brief 깊이 스텐실 뷰 디스크립터 크기.
		 */
		uint32_t dsvDescriptorSize{ 0 };

		/**
		 * @brief 셰이더 리소스 뷰 디스크립터 크기.
		 */
		uint32_t srvDescriptorSize{ 0 };

		/**
		 * @brief G-버퍼 렌더 타깃 뷰 디스크립터 크기.
		 */
		uint32_t gbufferRtvDescriptorSize{ 0 };

		/**
		 * @brief 렌더링 대상.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> renderTargets[BackBufferCount];

		/**
		 * @brief 깊이·스텐실 버퍼.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> depthStencilBuffer;

		/**
		 * @brief G-버퍼 알베도 렌더 타깃 리소스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> gbufferAlbedo;

		/**
		 * @brief G-버퍼 법선 렌더 타깃 리소스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> gbufferNormal;

		/**
		 * @brief 루트 서명.
		 */
		Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature;

		/**
		 * @brief 게임 객체 파이프라인 상태.
		 */
		Microsoft::WRL::ComPtr<ID3D12PipelineState> gameObjectPipelineState;

		/**
		 * @brief 사용자 인터페이스 객체 파이프라인 상태.
		 */
		Microsoft::WRL::ComPtr<ID3D12PipelineState> uiObjectPipelineState;

		/**
		 * @brief 조명 파이프라인 상태.
		 */
		Microsoft::WRL::ComPtr<ID3D12PipelineState> lightingPipelineState;

		/**
		 * @brief 상수 버퍼.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> constantBuffer;

		/**
		 * @brief 매핑된 상수 데이터.
		 */
		uint8_t* mappedConstantData{ nullptr };

		/**
		 * @brief 상수 버퍼 오프셋.
		 */
		uint32_t constantBufferOffset{ 0 };

		/**
		 * @brief 인스턴스 업로드 버퍼.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> instanceUploadBuffer;

		/**
		 * @brief 매핑된 인스턴스 데이터.
		 */
		uint8_t* mappedInstanceData{ nullptr };

		/**
		 * @brief 인스턴스 버퍼 용량.
		 */
		uint32_t instanceBufferCapacity{ 1024 * 1024 * 8 };

		/**
		 * @brief 인스턴스 버퍼 오프셋.
		 */
		uint32_t instanceBufferOffset{ 0 };

		/**
		 * @brief 클립 공간을 화면 좌표에 매핑할 뷰포트.
		 */
		D3D12_VIEWPORT viewport{};

		/**
		 * @brief 렌더링을 허용하는 화면 사각형.
		 */
		D3D12_RECT scissorRect{};

		/**
		 * @brief 카메라.
		 */
		Camera* camera{ nullptr };

		/**
		 * @brief 카메라 상수 버퍼 뷰의 주소.
		 */
		D3D12_GPU_VIRTUAL_ADDRESS cameraCbvAddress{ 0 };

		/**
		 * @brief 조명 상수 버퍼 뷰의 주소.
		 */
		D3D12_GPU_VIRTUAL_ADDRESS lightCbvAddress{ 0 };

		/**
		 * @brief 펜스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Fence> fence;

		/**
		 * @brief 펜스 값.
		 */
		uint64_t fenceValues[BackBufferCount]{ 0 };

		/**
		 * @brief 펜스 이벤트.
		 */
		HANDLE fenceEvent{ nullptr };
	};

	template <class T>
	inline D3D12_GPU_VIRTUAL_ADDRESS RenderSystem::UploadConstantsData(const T& newData)
	{
		const uint32_t size{ (static_cast<uint32_t>(sizeof(T)) + 255) & ~255 };

		const uint32_t frameStartOffset{ frameIndex * (MaxConstantBufferSize / BackBufferCount) };
		const uint32_t frameEndOffset{ (frameIndex + 1) * (MaxConstantBufferSize / BackBufferCount) };

		if (constantBufferOffset < frameStartOffset || constantBufferOffset + size > frameEndOffset)
		{
			constantBufferOffset = frameStartOffset;
		}

		if (mappedConstantData != nullptr)
		{
			std::memcpy(mappedConstantData + constantBufferOffset, &newData, sizeof(T));
		}

		const D3D12_GPU_VIRTUAL_ADDRESS gpuAddress{ constantBuffer->GetGPUVirtualAddress() + constantBufferOffset };
		constantBufferOffset += size;

		return gpuAddress;
	}
}
