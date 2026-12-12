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
		 * @brief `Shader`를 로드합니다.
		 * @return 입력에서 셰이더 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief `Shader`를 언로드합니다.
		 */
		void Unload() override;

		/**
		 * @brief `Shader`를 컴파일합니다.
		 * @param vsEntry `vsEntry`
		 * @param psEntry `psEntry`
		 * @return 성공 시 결과, 실패 시 오류 값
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
		 * @brief `vsBlob`.
		 */
		Microsoft::WRL::ComPtr<ID3DBlob> vsBlob;

		/**
		 * @brief `psBlob`.
		 */
		Microsoft::WRL::ComPtr<ID3DBlob> psBlob;
	};
}
