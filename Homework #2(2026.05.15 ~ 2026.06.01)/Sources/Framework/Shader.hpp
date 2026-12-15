/**
 * @file
 * @brief HLSL 셰이더 컴파일과 바이트코드 접근 기능을 제공하는 셰이더 클래스를 선언합니다.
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
		 * @brief 셰이더 파일을 읽어 정점 및 픽셀 셰이더를 컴파일합니다.
		 * @return 입력에서 셰이더 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief 컴파일된 셰이더 바이트코드를 해제합니다.
		 */
		void Unload() override;

		/**
		 * @brief 지정한 진입점 함수로 정점 및 픽셀 셰이더를 컴파일합니다.
		 * @param vsEntry 정점 셰이더 진입점 함수 이름
		 * @param psEntry 픽셀 셰이더 진입점 함수 이름
		 * @return 성공 시 빈 결과, 실패 시 오류 메시지
		 */
		std::expected<void, std::wstring> Compile(
			std::wstring_view vsEntry = L"VSMain",
			std::wstring_view psEntry = L"PSMain");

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

	private:
		/**
		 * @brief 컴파일된 정점 셰이더 바이트코드.
		 */
		Microsoft::WRL::ComPtr<ID3DBlob> vsBlob;

		/**
		 * @brief 컴파일된 픽셀 셰이더 바이트코드.
		 */
		Microsoft::WRL::ComPtr<ID3DBlob> psBlob;
	};
}
