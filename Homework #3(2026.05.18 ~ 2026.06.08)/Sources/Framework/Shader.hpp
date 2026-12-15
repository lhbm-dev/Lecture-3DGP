/**
 * @file
 * @brief 셰이더 컴파일과 파이프라인 상태 객체를 관리하는 셰이더 클래스를 선언합니다.
 */

#pragma once

#include <expected>
#include <string>
#include <string_view>

#include <wrl.h>

#include <d3d12.h>

#include "Resource.hpp"

namespace TUK
{
	/**
	 * @class Shader
	 * @brief 셰이더 프로그램을 준비하고 렌더링에서 사용할 상태를 제공합니다.
	 */
	class Shader final : public Resource
	{
	public:
		Shader() = default;
		~Shader() override;

		/**
		 * @brief 셰이더 파일을 읽어 파이프라인에서 사용할 수 있도록 준비합니다.
		 * @return 입력에서 셰이더 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief 컴파일된 셰이더 바이트코드와 파이프라인 상태를 해제합니다.
		 */
		void Unload() override;

		/**
		 * @brief 정점 및 픽셀 셰이더 진입점을 컴파일합니다.
		 * @param newVsEntry 정점 셰이더 진입점 함수 이름
		 * @param newPsEntry 픽셀 셰이더 진입점 함수 이름
		 * @return 성공 시 빈 결과, 실패 시 오류 메시지
		 */
		std::expected<void, std::wstring> Compile(
			std::wstring_view newVsEntry = L"VSMain",
			std::wstring_view newPsEntry = L"PSMain");

		/**
		 * @brief 파이프라인 상태를 생성합니다.
		 * @param[in] device 파이프라인 상태를 생성할 그래픽 장치
		 * @param[in] rootSignature 셰이더가 사용할 루트 서명
		 * @param renderTargetFormat 렌더링 대상 형식
		 * @param depthStencilFormat 깊이·스텐실 형식
		 * @return 셰이더에 대응하는 파이프라인 상태 생성 성공 여부
		 */
		bool CreatePipelineState(
			ID3D12Device*        device,
			ID3D12RootSignature* rootSignature,
			DXGI_FORMAT          renderTargetFormat = DXGI_FORMAT_R8G8B8A8_UNORM,
			DXGI_FORMAT          depthStencilFormat = DXGI_FORMAT_UNKNOWN);

		/**
		 * @brief 정점 셰이더 바이트코드를 반환합니다.
		 * @return 정점 셰이더 바이트코드 포인터
		 */
		[[nodiscard]] ID3DBlob* GetVSBlob() const noexcept;

		/**
		 * @brief 픽셀 셰이더 바이트코드를 반환합니다.
		 * @return 픽셀 셰이더 바이트코드 포인터
		 */
		[[nodiscard]] ID3DBlob* GetPSBlob() const noexcept;

		/**
		 * @brief 파이프라인 상태를 반환합니다.
		 * @return 파이프라인 상태 포인터
		 */
		[[nodiscard]] ID3D12PipelineState* GetPipelineState() const noexcept;

		/**
		 * @brief 파이프라인 상태 포함 여부를 확인합니다.
		 * @return 셰이더 파이프라인 상태의 준비 여부
		 */
		[[nodiscard]] bool HasPipelineState() const noexcept;

	private:
		/**
		 * @brief 컴파일된 정점 셰이더 바이트코드.
		 */
		Microsoft::WRL::ComPtr<ID3DBlob> vsBlob;

		/**
		 * @brief 컴파일된 픽셀 셰이더 바이트코드.
		 */
		Microsoft::WRL::ComPtr<ID3DBlob> psBlob;

		/**
		 * @brief 파이프라인 상태.
		 */
		Microsoft::WRL::ComPtr<ID3D12PipelineState> pipelineState;
	};
}
