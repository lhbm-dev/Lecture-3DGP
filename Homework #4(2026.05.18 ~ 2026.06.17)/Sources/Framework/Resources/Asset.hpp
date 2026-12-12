#pragma once

#include <string>
#include <string_view>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class Asset
	 * @brief 로드된 에셋의 원본 경로와 이름을 보관합니다.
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
		 * @brief `Serialize`를 처리합니다.
		 * @return 해당 애셋의 내용을 직렬화한 문자열
		 */
		[[nodiscard]] virtual std::string Serialize() const = 0;

		/**
		 * @brief `Deserialize`를 처리합니다.
		 * @param text 텍스트
		 * @return 입력 데이터에서 해당 에셋을 역직렬화했는지 여부
		 */
		[[nodiscard]] virtual bool Deserialize(std::string_view text) = 0;

	protected:
		Asset() noexcept = default;
	};
}
