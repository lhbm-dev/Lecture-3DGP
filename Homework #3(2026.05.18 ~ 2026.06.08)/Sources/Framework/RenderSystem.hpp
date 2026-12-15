/**
 * @file
 * @brief DirectX 12 렌더링 장치와 프레임 명령을 관리하는 렌더 시스템을 선언합니다.
 */

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <wrl.h>

#include <d3d12.h>
#include <dxgi1_6.h>

#include "Matrix4x4.hpp"
#include "Singleton.hpp"

namespace TUK
{
	struct CameraConstants;
	struct LightConstants;
	struct ObjectConstants;
	struct MaterialConstants;
	class ColorRGBA;

	class Material;
	class Mesh;

	/**
	 * @class RenderSystem
	 * @brief DirectX 12 렌더링 장치와 프레임 명령을 관리합니다.
	 */
	class RenderSystem : public Singleton<RenderSystem>
	{
	public:
		RenderSystem() noexcept = default;
		~RenderSystem() noexcept = default;

		/**
		 * @brief 해당 창의 렌더링 환경을 초기화합니다.
		 * @param window 창
		 * @return 렌더링 리소스 초기화 성공 여부
		 */
		bool Initialize(HWND window);

		/**
		 * @brief 제출된 그래픽 작업이 끝날 때까지 기다린 뒤 렌더링 버퍼와 장치 자원을 정리합니다.
		 */
		void Release();

		/**
		 * @brief 렌더링에 앞서 필요한 상태를 준비합니다.
		 */
		void PreRender();

		/**
		 * @brief 제출된 렌더링 요청을 기록해 장면을 렌더링합니다.
		 */
		void Render();

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 */
		void PostRender();

		/**
		 * @brief 렌더 타깃과 깊이·스텐실 뷰를 지정한 색상으로 초기화합니다.
		 * @param[in] newClearColor 렌더 타깃을 초기화할 색상
		 */
		void Clear(const ColorRGBA& newClearColor);

		/**
		 * @brief 렌더링을 마친 뒷면 버퍼를 화면에 표시합니다.
		 */
		void Present();

		/**
		 * @brief 카메라 상수를 지정합니다.
		 * @param[in] constants 카메라 상수 버퍼에 전달할 데이터
		 */
		void SetCameraConstants(const CameraConstants& constants);

		/**
		 * @brief 조명 상수를 지정합니다.
		 * @param[in] constants 조명 상수 버퍼에 전달할 데이터
		 */
		void SetLightConstants(const LightConstants& constants);

		/**
		 * @brief 객체 상수를 지정합니다.
		 * @param[in] constants 객체 상수 버퍼에 전달할 데이터
		 */
		void SetObjectConstants(const ObjectConstants& constants);

		/**
		 * @brief 머티리얼 상수를 지정합니다.
		 * @param[in] constants 머티리얼 상수 버퍼에 전달할 데이터
		 */
		void SetMaterialConstants(const MaterialConstants& constants);

		/**
		 * @brief 렌더링 요청을 제출합니다.
		 * @param[in] newMesh 렌더링할 메시
		 * @param[in] newMaterial 적용할 머티리얼
		 * @param[in] newWorldMatrix 로컬 좌표를 월드 좌표로 변환하는 행렬
		 */
		void SubmitRenderRequest(Mesh* newMesh, Material* newMaterial, const Matrix4x4& newWorldMatrix);

		/**
		 * @brief 메시 렌더링 명령을 기록합니다.
		 * @param[in] newMesh 렌더링할 메시
		 * @param[in] newMaterial 적용할 머티리얼
		 * @param[in] newWorldMatrix 로컬 좌표를 월드 좌표로 변환하는 행렬
		 */
		void DrawMesh(Mesh* newMesh, Material* newMaterial, const Matrix4x4& newWorldMatrix);

		/**
		 * @brief 메시 인스턴싱 렌더링 명령을 기록합니다.
		 * @param[in] newMesh 렌더링할 메시
		 * @param[in] newMaterial 적용할 머티리얼
		 * @param[in] newWorldMatrices 인스턴스별 월드 변환 행렬 목록
		 */
		void DrawMeshInstanced(Mesh* newMesh, Material* newMaterial, std::span<const Matrix4x4> newWorldMatrices);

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

	private:
		/**
		 * @enum RootParameter
		 * @brief 그래픽 루트 서명에서 상수 데이터가 연결되는 슬롯을 정의합니다.
		 */
		enum class RootParameter : std::uint8_t
		{
			/**
			 * @brief 카메라 상수 슬롯을 의미합니다.
			 */
			CAMERA = 0,

			/**
			 * @brief 객체 상수 슬롯을 의미합니다.
			 */
			OBJECT = 1,

			/**
			 * @brief 조명 상수 슬롯을 의미합니다.
			 */
			LIGHT = 2,

			/**
			 * @brief 머티리얼 상수 슬롯을 의미합니다.
			 */
			MATERIAL = 3
		};

		/**
		 * @brief 장치를 생성합니다.
		 * @return 렌더링에 사용할 그래픽 장치 생성 성공 여부
		 */
		bool CreateDevice();

		/**
		 * @brief 그래픽 루트 서명을 생성합니다.
		 * @return 그래픽 루트 서명 생성 성공 여부
		 */
		bool CreateGraphicsRootSignature();

		/**
		 * @brief 명령 객체 목록을 생성합니다.
		 * @return 렌더링에 사용할 명령 객체 생성 성공 여부
		 */
		bool CreateCommandObjects();

		/**
		 * @brief 스왑 체인을 생성합니다.
		 * @param window 렌더링 결과를 출력할 창 핸들
		 * @return 화면 출력용 스왑 체인 생성 성공 여부
		 */
		bool CreateSwapChain(HWND window);

		/**
		 * @brief 렌더링 대상 뷰를 생성합니다.
		 * @return 백 버퍼의 렌더 타깃 뷰 생성 성공 여부
		 */
		bool CreateRenderTargetViews();

		/**
		 * @brief 깊이·스텐실 뷰를 생성합니다.
		 * @return 깊이 및 스텐실 버퍼 뷰 생성 성공 여부
		 */
		bool CreateDepthStencilView();

		/**
		 * @brief 펜스를 생성합니다.
		 * @return 명령 제출 동기화용 펜스 생성 성공 여부
		 */
		bool CreateFence();

		/**
		 * @brief 상수 버퍼를 생성합니다.
		 * @return 렌더링에 사용할 상수 버퍼 생성 성공 여부
		 */
		bool CreateConstantBuffers();

		/**
		 * @brief 그래픽 장치에 제출한 작업이 완료될 때까지 기다립니다.
		 */
		void WaitForGPU();

		/**
		 * @brief 다음 프레임으로 이동합니다.
		 */
		void MoveToNextFrame();

		/**
		 * @brief 상수 데이터를 그래픽 장치에 업로드합니다.
		 * @param[in] data 업로드할 상수 데이터 포인터
		 * @param newSizeInBytes 바이트 단위 크기
		 * @return 업로드한 상수 데이터의 그래픽 처리 장치 가상 주소
		 */
		[[nodiscard]] D3D12_GPU_VIRTUAL_ADDRESS UploadConstantData(const void* data, UINT newSizeInBytes);

		/**
		 * @brief 인스턴스 월드 행렬을 그래픽 장치에 업로드합니다.
		 * @param[in] newWorldMatrices 업로드할 인스턴스 월드 행렬 목록
		 * @return 업로드한 월드 행렬에 접근할 정점 버퍼 뷰
		 */
		[[nodiscard]] D3D12_VERTEX_BUFFER_VIEW UploadInstanceWorldMatrices(std::span<const Matrix4x4> newWorldMatrices);

		/**
		 * @brief 상수 버퍼 정렬 단위에 맞춰 바이트 크기를 올림합니다.
		 * @param newSizeInBytes 정렬할 바이트 단위 크기
		 * @return 상수 버퍼의 정렬 단위에 맞춰 올림한 바이트 수
		 */
		[[nodiscard]] static UINT AlignConstantBufferSize(UINT newSizeInBytes) noexcept;

		/**
		 * @brief 지정한 정렬 단위에 맞춰 버퍼 크기를 올림합니다.
		 * @param newSizeInBytes 정렬할 바이트 단위 크기
		 * @param alignment 바이트 단위 정렬 경계
		 * @return 지정한 정렬 단위에 맞춰 올림한 바이트 수
		 */
		[[nodiscard]] static UINT AlignBufferSize(UINT newSizeInBytes, UINT alignment) noexcept;

		/**
		 * @brief 스왑 체인에서 사용하는 백 버퍼의 개수.
		 */
		static constexpr std::size_t BackBufferCount{ 2 };

		/**
		 * @brief 프레임당 상수 버퍼의 최대 크기(8MB).
		 */
		static constexpr std::size_t MaxConstantBufferSize{ 1024 * 1024 * 8 }; // 8MB
		/**
		 * @brief 프레임당 인스턴스 버퍼의 최대 크기(16MB).
		 */
		static constexpr std::size_t MaxInstanceBufferSize{ 1024 * 1024 * 16 }; // 16MB

		/**
		 * @struct FrameConstantBuffer
		 * @brief 프레임 동안 셰이더에서 참조할 상수 버퍼 정보를 정의합니다.
		 */
		struct FrameConstantBuffer final
		{
			/**
			 * @brief 리소스.
			 */
			Microsoft::WRL::ComPtr<ID3D12Resource> resource;

			/**
			 * @brief 매핑된 데이터.
			 */
			std::byte* mappedData{ nullptr };

			/**
			 * @brief 그래픽 장치 주소.
			 */
			D3D12_GPU_VIRTUAL_ADDRESS gpuAddress{ 0 };

			/**
			 * @brief 현재 오프셋.
			 */
			UINT currentOffset{ 0 };
		};

		/**
		 * @struct FrameInstanceBuffer
		 * @brief 프레임 동안 인스턴스 데이터를 저장할 버퍼 정보를 정의합니다.
		 */
		struct FrameInstanceBuffer final
		{
			/**
			 * @brief 리소스.
			 */
			Microsoft::WRL::ComPtr<ID3D12Resource> resource;

			/**
			 * @brief 매핑된 데이터.
			 */
			std::byte* mappedData{ nullptr };

			/**
			 * @brief 그래픽 장치 주소.
			 */
			D3D12_GPU_VIRTUAL_ADDRESS gpuAddress{ 0 };

			/**
			 * @brief 현재 오프셋.
			 */
			UINT currentOffset{ 0 };
		};

		/**
		 * @struct RenderRequest
		 * @brief 메시 렌더링에 필요한 자원과 변환 정보를 정의합니다.
		 */
		struct RenderRequest final
		{
			/**
			 * @brief 렌더링할 메시.
			 */
			Mesh* mesh{ nullptr };

			/**
			 * @brief 적용할 머티리얼.
			 */
			Material* material{ nullptr };

			/**
			 * @brief 로컬 좌표를 월드 좌표로 변환하는 행렬.
			 */
			Matrix4x4 worldMatrix;
		};

		/**
		 * @brief DXGI 팩토리.
		 */
		Microsoft::WRL::ComPtr<IDXGIFactory7> factory;

		/**
		 * @brief 해당 렌더링 시스템의 그래픽 리소스를 생성하는 장치.
		 */
		Microsoft::WRL::ComPtr<ID3D12Device> device;

		/**
		 * @brief 그래픽 루트 서명.
		 */
		Microsoft::WRL::ComPtr<ID3D12RootSignature> graphicsRootSignature;

		/**
		 * @brief 명령 큐.
		 */
		Microsoft::WRL::ComPtr<ID3D12CommandQueue> commandQueue;

		/**
		 * @brief 명령 할당자 목록.
		 */
		std::array<Microsoft::WRL::ComPtr<ID3D12CommandAllocator>, BackBufferCount> commandAllocators;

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
		UINT frameIndex{ 0 };

		/**
		 * @brief 렌더 타깃 뷰 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvHeap;

		/**
		 * @brief 렌더 타깃 뷰 디스크립터 크기.
		 */
		uint32_t rtvDescriptorSize{ 0 };

		/**
		 * @brief 깊이 스텐실 뷰 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvHeap;

		/**
		 * @brief 깊이 스텐실 뷰 디스크립터 크기.
		 */
		uint32_t dsvDescriptorSize{ 0 };

		/**
		 * @brief 셰이더 리소스 뷰 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> srvHeap;

		/**
		 * @brief 셰이더 리소스 뷰 디스크립터 크기.
		 */
		uint32_t srvDescriptorSize{ 0 };

		/**
		 * @brief 렌더링 대상 목록.
		 */
		std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, BackBufferCount> renderTargets;

		/**
		 * @brief 깊이·스텐실 버퍼.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> depthStencilBuffer;

		/**
		 * @brief 클립 공간을 화면 좌표에 매핑할 뷰포트.
		 */
		D3D12_VIEWPORT viewport{};

		/**
		 * @brief 렌더링을 허용하는 화면 사각형.
		 */
		D3D12_RECT scissorRect{};

		/**
		 * @brief 펜스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Fence> fence;

		/**
		 * @brief 펜스 값 목록.
		 */
		std::array<std::uint64_t, BackBufferCount> fenceValues;

		/**
		 * @brief 펜스 이벤트.
		 */
		HANDLE fenceEvent{ nullptr };

		/**
		 * @brief 상수 버퍼 목록.
		 */
		std::array<FrameConstantBuffer, BackBufferCount> constantBuffers;

		/**
		 * @brief 인스턴스 버퍼 목록.
		 */
		std::array<FrameInstanceBuffer, BackBufferCount> instanceBuffers;

		/**
		 * @brief 프레임 동안 제출된 렌더링 요청 목록.
		 */
		std::vector<RenderRequest> renderRequests;

		/**
		 * @brief 인스턴싱 렌더링을 위해 모은 월드 변환 행렬 목록.
		 */
		std::vector<Matrix4x4> batchedWorldMatrices;
	};
}
