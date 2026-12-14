/**
 * @file
 * @brief 알파 채널을 포함한 RGBA 색상 클래스 `ColorRGBA`를 선언합니다.
 */

#pragma once

#include <concepts>
#include <limits>
#include <string>
#include <string_view>
#include <type_traits>

#include <directxmath/DirectXMath.h>

#include "Vector3D.hpp"
#include "Vector4D.hpp"

#include "../Core/Common.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class ColorRGB;

	/**
	 * @class ColorRGBA
	 * @brief 알파 채널을 포함한 색상 값의 산술과 표현 변환을 제공합니다.
	 * @tparam TScalar 색상 성분에 사용할 스칼라 형식 (`I32` 또는 `F32`)
	 */
	template <Scalarable TScalar>
	class ColorRGBA
	{
	public:
		ColorRGBA() noexcept;
		/**
		 * @brief 모든 색상 성분을 동일한 값으로 초기화합니다.
		 * @param[in] value 적색·녹색·청색·알파에 공통으로 설정할 값
		 */
		explicit ColorRGBA(TScalar value) noexcept;
		/**
		 * @brief 지정한 적색·녹색·청색 및 알파 성분으로 색상을 초기화합니다.
		 * @param[in] r 적색 성분 값
		 * @param[in] g 녹색 성분 값
		 * @param[in] b 청색 성분 값
		 * @param[in] a 알파 성분 값
		 */
		ColorRGBA(
			TScalar r,
			TScalar g,
			TScalar b,
			TScalar a = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) noexcept;
		/**
		 * @brief 4원소 배열 포인터에서 성분을 읽어 색상을 초기화합니다.
		 * @param[in] values 적색·녹색·청색·알파 순서의 4원소 배열 포인터
		 */
		explicit ColorRGBA(const TScalar* values) noexcept;
		/**
		 * @brief RGB 색상과 지정한 알파 성분으로 색상을 초기화합니다.
		 * @param[in] rgb 적색·녹색·청색 성분을 제공하는 RGB 색상
		 * @param[in] a 알파 성분 값
		 */
		ColorRGBA(
			const ColorRGB<TScalar>& rgb,
			TScalar                  a = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) noexcept;
		/**
		 * @brief 3차원 벡터와 알파 성분으로 색상을 초기화합니다.
		 * @param[in] vector 적색·녹색·청색 성분에 대응하는 3차원 벡터
		 * @param[in] alpha 알파 성분 값
		 */
		explicit ColorRGBA(
			const Vector3D<TScalar>& vector,
			TScalar                  alpha = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) noexcept;
		/**
		 * @brief 4차원 벡터의 네 성분을 색상으로 변환해 초기화합니다.
		 * @param[in] vector 적색·녹색·청색·알파에 대응하는 4차원 벡터
		 */
		ColorRGBA(const Vector4D<TScalar>& vector) noexcept;

		ColorRGBA(const ColorRGBA& other) noexcept;
		ColorRGBA& operator=(const ColorRGBA& other) noexcept;

		ColorRGBA(ColorRGBA&& other) noexcept;
		ColorRGBA& operator=(ColorRGBA&& other) noexcept;

		ColorRGBA& operator=(const Vector4D<TScalar>& other) noexcept;

		operator Vector4D<TScalar>() const noexcept;

		ColorRGBA operator+(const ColorRGBA& other) const noexcept;
		ColorRGBA operator-(const ColorRGBA& other) const noexcept;

		ColorRGBA& operator+=(const ColorRGBA& other) noexcept;
		ColorRGBA& operator-=(const ColorRGBA& other) noexcept;

		ColorRGBA operator*(const ColorRGBA& other) const noexcept;

		ColorRGBA operator*(TScalar scalar) const noexcept;
		ColorRGBA operator/(TScalar scalar) const noexcept;

		ColorRGBA& operator*=(const ColorRGBA& other) noexcept;

		ColorRGBA& operator*=(TScalar scalar) noexcept;
		ColorRGBA& operator/=(TScalar scalar) noexcept;

		bool operator==(const ColorRGBA& other) const noexcept;
		bool operator!=(const ColorRGBA& other) const noexcept;

		/**
		 * @brief 적색 성분을 반환합니다.
		 * @return 적색 성분 값
		 */
		[[nodiscard]] TScalar GetR() const noexcept;

		/**
		 * @brief 적색 성분을 설정합니다.
		 * @param[in] component 설정할 적색 성분 값
		 */
		void SetR(TScalar component) noexcept;

		/**
		 * @brief 녹색 성분을 반환합니다.
		 * @return 녹색 성분 값
		 */
		[[nodiscard]] TScalar GetG() const noexcept;

		/**
		 * @brief 녹색 성분을 설정합니다.
		 * @param[in] component 설정할 녹색 성분 값
		 */
		void SetG(TScalar component) noexcept;

		/**
		 * @brief 청색 성분을 반환합니다.
		 * @return 청색 성분 값
		 */
		[[nodiscard]] TScalar GetB() const noexcept;

		/**
		 * @brief 청색 성분을 설정합니다.
		 * @param[in] component 설정할 청색 성분 값
		 */
		void SetB(TScalar component) noexcept;

		/**
		 * @brief 알파 성분을 반환합니다.
		 * @return 알파 성분 값
		 */
		[[nodiscard]] TScalar GetA() const noexcept;

		/**
		 * @brief 알파 성분을 설정합니다.
		 * @param[in] component 설정할 알파 성분 값
		 */
		void SetA(TScalar component) noexcept;

		/**
		 * @brief 적색·녹색·청색 및 알파 성분을 한 번에 설정합니다.
		 * @param[in] r 설정할 적색 성분 값
		 * @param[in] g 설정할 녹색 성분 값
		 * @param[in] b 설정할 청색 성분 값
		 * @param[in] a 설정할 불투명도 성분 값
		 */
		void Set(TScalar r, TScalar g, TScalar b, TScalar a) noexcept;

		/**
		 * @brief 색상이 완전히 투명한 상태인지 확인합니다.
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 알파 성분의 완전 투명 여부
		 */
		[[nodiscard]] bool IsTransparent(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 색상이 완전히 불투명한 상태인지 확인합니다.
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 알파 성분의 완전 불투명 여부
		 */
		[[nodiscard]] bool IsOpaque(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 색상 성분을 4차원 벡터로 변환합니다.
		 * @return 적색·녹색·청색·불투명도를 순서대로 담은 벡터
		 */
		[[nodiscard]] Vector4D<TScalar> ToVector4D() const noexcept;

		/**
		 * @brief 적색·녹색·청색 색상 형식으로 변환합니다.
		 * @return 알파 성분을 제외한 색상
		 */
		[[nodiscard]] ColorRGB<TScalar> ToColorRGB() const noexcept;

		/**
		 * @brief 검은색을 반환합니다.
		 * @return 검은색
		 */
		[[nodiscard]] static ColorRGBA GetBlack() noexcept;

		/**
		 * @brief 흰색을 반환합니다.
		 * @return 흰색
		 */
		[[nodiscard]] static ColorRGBA GetWhite() noexcept;

		/**
		 * @brief 빨간색을 반환합니다.
		 * @return 빨간색
		 */
		[[nodiscard]] static ColorRGBA GetRed() noexcept;

		/**
		 * @brief 초록색을 반환합니다.
		 * @return 초록색
		 */
		[[nodiscard]] static ColorRGBA GetGreen() noexcept;

		/**
		 * @brief 파란색을 반환합니다.
		 * @return 파란색
		 */
		[[nodiscard]] static ColorRGBA GetBlue() noexcept;

		/**
		 * @brief 노란색을 반환합니다.
		 * @return 노란색
		 */
		[[nodiscard]] static ColorRGBA GetYellow() noexcept;

		/**
		 * @brief 청록색을 반환합니다.
		 * @return 청록색
		 */
		[[nodiscard]] static ColorRGBA GetCyan() noexcept;

		/**
		 * @brief 자홍색을 반환합니다.
		 * @return 자홍색
		 */
		[[nodiscard]] static ColorRGBA GetMagenta() noexcept;

		/**
		 * @brief 완전히 투명한 색상을 반환합니다.
		 * @return 완전히 투명한 색상
		 */
		[[nodiscard]] static ColorRGBA GetClear() noexcept;

		/**
		 * @brief 지정한 색상을 DirectXMath SIMD 벡터로 불러옵니다.
		 * @param[in] color 변환할 원본 RGBA 색상
		 * @return 색상의 성분을 담은 SIMD 벡터
		 */
		static DirectX::XMVECTOR Load(const ColorRGBA& color) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath SIMD 벡터의 성분을 대상 색상에 저장합니다.
		 * @param[out] destination 결과를 저장할 대상 색상
		 * @param[in] source 저장할 성분이 담긴 SIMD 벡터
		 */
		static void Store(ColorRGBA& destination, DirectX::XMVECTOR source) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 허용 오차 안에서 두 색상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const ColorRGBA& lhs,
			const ColorRGBA& rhs,
			F32 epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 색상을 제한된 보간 계수로 선형 보간합니다.
		 * @param[in] start 시작 색상
		 * @param[in] end 끝 색상
		 * @param[in] t 보간 계수 (0.0~1.0 범위로 제한)
		 * @return 두 색상을 선형 보간한 결과
		 */
		[[nodiscard]] static ColorRGBA Lerp(const ColorRGBA& start, const ColorRGBA& end, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 색상 성분을 원시 바이트 문자열로 직렬화합니다.
		 * @return 직렬화된 바이트 문자열
		 */
		[[nodiscard]] std::string Serialize() const;

		/**
		 * @brief 원시 바이트 문자열 뷰에서 색상 성분을 역직렬화합니다.
		 * @param[in] text 직렬화된 바이트가 담긴 문자열 뷰
		 * @return 역직렬화 성공 여부
		 */
		[[nodiscard]] bool Deserialize(std::string_view text) noexcept;

	private:
		/**
		 * @brief 적색·녹색·청색·알파 성분을 저장하는 내부 벡터 값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT4, DirectX::XMFLOAT4> value;
	};

	extern template class ColorRGBA<I32>;
	extern template class ColorRGBA<F32>;
}
