/**
 * @file
 * @brief 에셋의 직렬화·역직렬화 인터페이스를 정의하는 `Asset` 추상 클래스를 선언합니다.
 */

#pragma once

#include <string>
#include <string_view>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class Asset
	 * @brief 바이너리 직렬화와 역직렬화를 지원하는 에셋의 기본 계약을 제공합니다.
	 */
	class Asset
	{
	public:
		virtual ~Asset() noexcept = default;

		Asset(const Asset&) = delete;
		Asset& operator=(const Asset&) = delete;

		Asset(Asset&&) noexcept = default;
		Asset& operator=(Asset&&) noexcept = default;

		/**
		 * @brief 에셋 데이터를 바이너리 문자열로 직렬화합니다.
		 * @return 직렬화된 에셋 데이터 문자열
		 */
		[[nodiscard]] virtual std::string Serialize() const = 0;

		/**
		 * @brief 바이너리 문자열 뷰에서 에셋 데이터를 역직렬화합니다.
		 * @param[in] text 직렬화된 에셋 데이터가 담긴 문자열 뷰
		 * @return 역직렬화 성공 여부
		 */
		[[nodiscard]] virtual bool Deserialize(std::string_view text) = 0;

	protected:
		Asset() noexcept = default;
	};
}
