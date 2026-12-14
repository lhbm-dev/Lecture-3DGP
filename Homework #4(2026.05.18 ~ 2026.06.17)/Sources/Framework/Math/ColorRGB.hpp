/**
 * @file
 * @brief 알파 채널이 없는 RGB 색상 클래스 `ColorRGB`를 선언합니다.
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
	class ColorRGBA;

	/**
	 * @class ColorRGB
	 * @brief 알파 채널이 없는 색상 값의 산술과 표현 변환을 제공합니다.
	 * @tparam TScalar 색상 성분에 사용할 스칼라 형식 (`I32` 또는 `F32`)
	 */
	template <Scalarable TScalar>
	class ColorRGB
	{
	public:
		ColorRGB() noexcept;
		/**
		 * @brief 모든 색상 성분을 동일한 값으로 초기화합니다.
		 * @param[in] value 적색·녹색·청색에 공통으로 설정할 값
		 */
		explicit ColorRGB(TScalar value) noexcept;
		/**
		 * @brief 지정한 적색·녹색·청색 성분으로 색상을 초기화합니다.
		 * @param[in] r 적색 성분 값
		 * @param[in] g 녹색 성분 값
		 * @param[in] b 청색 성분 값
		 */
		ColorRGB(TScalar r, TScalar g, TScalar b) noexcept;
		/**
		 * @brief 3차원 벡터의 성분을 색상으로 변환해 초기화합니다.
		 * @param[in] vector 적색·녹색·청색 성분에 대응하는 3차원 벡터
		 */
		explicit ColorRGB(const Vector3D<TScalar>& vector) noexcept;
		/**
		 * @brief 4차원 벡터의 앞 세 성분을 색상으로 변환해 초기화합니다.
		 * @param[in] vector 적색·녹색·청색 성분에 대응하는 4차원 벡터
		 */
		explicit ColorRGB(const Vector4D<TScalar>& vector) noexcept;
		/**
		 * @brief 알파가 포함된 색상에서 알파 성분을 제외하고 초기화합니다.
		 * @param[in] color 복사할 원본 RGBA 색상
		 */
		explicit ColorRGB(const ColorRGBA<TScalar>& color) noexcept;

		ColorRGB(const ColorRGB& color) noexcept;
		ColorRGB& operator=(const ColorRGB& other) noexcept;

		ColorRGB(ColorRGB&& color) noexcept;
		ColorRGB& operator=(ColorRGB&& other) noexcept;

		[[nodiscard]] bool operator==(const ColorRGB& other) const noexcept;
		[[nodiscard]] bool operator!=(const ColorRGB& other) const noexcept;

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
		 * @brief 적색·녹색·청색 성분을 한 번에 설정합니다.
		 * @param[in] r 설정할 적색 성분 값
		 * @param[in] g 설정할 녹색 성분 값
		 * @param[in] b 설정할 청색 성분 값
		 */
		void Set(TScalar r, TScalar g, TScalar b) noexcept;

		/**
		 * @brief 선형 공간의 색상 성분을 감마 공간으로 변환합니다.
		 * @return 색상 성분을 감마 공간으로 변환한 색상
		 */
		[[nodiscard]] ColorRGB GetGamma() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 감마 공간의 색상 성분을 선형 공간으로 변환합니다.
		 * @return 색상 성분을 선형 공간으로 변환한 색상
		 */
		[[nodiscard]] ColorRGB GetLinear() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 색상 성분으로 회색조 밝기를 계산합니다.
		 * @return 적색·녹색·청색의 밝기 기여도를 합산한 값
		 */
		[[nodiscard]] F32 GetGrayscale() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 가장 큰 색상 성분 값을 반환합니다.
		 * @return 적색·녹색·청색 중 최댓값
		 */
		[[nodiscard]] TScalar GetMaxColorComponent() const noexcept;

		/**
		 * @brief 입력 또는 구성 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분이 유한한지 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 색상 성분이 일반 밝기 범위의 상한을 넘는지 확인합니다.
		 * @return 색상 성분의 일반 밝기 상한 초과 여부
		 */
		[[nodiscard]] bool IsHDR() const noexcept;

		/**
		 * @brief 적색·녹색·청색 성분을 3차원 벡터로 변환합니다.
		 * @return 적색·녹색·청색을 순서대로 담은 벡터
		 */
		[[nodiscard]] Vector3D<TScalar> ToVector3D() const noexcept;

		/**
		 * @brief 색상 성분을 4차원 벡터로 변환합니다.
		 * @param[in] alpha 네 번째 성분에 사용할 불투명도
		 * @return 적색·녹색·청색·불투명도를 순서대로 담은 벡터
		 */
		[[nodiscard]] Vector4D<TScalar> ToVector4D(TScalar alpha) const noexcept;

		/**
		 * @brief 지정한 불투명도를 더해 RGBA 색상으로 변환합니다.
		 * @param[in] alpha 변환 결과에 추가할 불투명도
		 * @return 원래 적색·녹색·청색과 지정한 불투명도를 담은 색상
		 */
		[[nodiscard]] ColorRGBA<TScalar> ToColorRGBA(
			TScalar alpha = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) const noexcept;

		/**
		 * @brief 검은색을 반환합니다.
		 * @return 검은색
		 */
		[[nodiscard]] static ColorRGB GetBlack() noexcept;

		/**
		 * @brief 흰색을 반환합니다.
		 * @return 흰색
		 */
		[[nodiscard]] static ColorRGB GetWhite() noexcept;

		/**
		 * @brief 빨간색을 반환합니다.
		 * @return 빨간색
		 */
		[[nodiscard]] static ColorRGB GetRed() noexcept;

		/**
		 * @brief 초록색을 반환합니다.
		 * @return 초록색
		 */
		[[nodiscard]] static ColorRGB GetGreen() noexcept;

		/**
		 * @brief 파란색을 반환합니다.
		 * @return 파란색
		 */
		[[nodiscard]] static ColorRGB GetBlue() noexcept;

		/**
		 * @brief 노란색을 반환합니다.
		 * @return 노란색
		 */
		[[nodiscard]] static ColorRGB GetYellow() noexcept;

		/**
		 * @brief 청록색을 반환합니다.
		 * @return 청록색
		 */
		[[nodiscard]] static ColorRGB GetCyan() noexcept;

		/**
		 * @brief 자홍색을 반환합니다.
		 * @return 자홍색
		 */
		[[nodiscard]] static ColorRGB GetMagenta() noexcept;

		/**
		 * @brief 회색을 반환합니다.
		 * @return 회색
		 */
		[[nodiscard]] static ColorRGB GetGray() noexcept;

		/**
		 * @brief 회색을 반환합니다. (`GetGray`의 별칭입니다.)
		 * @return 회색
		 */
		[[nodiscard]] static ColorRGB GetGrey() noexcept;

		/**
		 * @brief 지정한 색상을 DirectXMath SIMD 벡터로 불러옵니다.
		 * @param[in] color 변환할 원본 RGB 색상
		 * @return 색상의 성분을 담은 SIMD 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const ColorRGB& color) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath SIMD 벡터의 성분을 대상 색상에 저장합니다.
		 * @param[out] destination 결과를 저장할 대상 색상
		 * @param[in] source 저장할 성분이 담긴 SIMD 벡터
		 */
		static void Store(ColorRGB& destination, DirectX::XMVECTOR source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 허용 오차 안에서 두 색상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const ColorRGB& lhs,
			const ColorRGB& rhs,
			F32             epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 선형 색 공간의 단일 성분을 감마 색 공간으로 변환합니다.
		 * @param[in] value 선형 공간의 색상 성분 값
		 * @return 감마 색 공간으로 변환한 성분 값
		 */
		[[nodiscard]] static F32 LinearToGammaSpace(F32 value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 감마 색 공간의 단일 성분을 선형 색 공간으로 변환합니다.
		 * @param[in] value 감마 공간의 색상 성분 값
		 * @return 선형 색 공간으로 변환한 성분 값
		 */
		[[nodiscard]] static F32 GammaToLinearSpace(F32 value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief HSV 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param[in] h 색상(Hue) 성분
		 * @param[in] s 채도(Saturation) 성분
		 * @param[in] v 명도(Value) 성분
		 * @return HSV 성분으로 계산한 RGB 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(F32 h, F32 s, F32 v) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief HDR 허용 여부에 따라 HSV 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param[in] h 색상(Hue) 성분
		 * @param[in] s 채도(Saturation) 성분
		 * @param[in] v 명도(Value) 성분
		 * @param[in] hdr 1.0을 초과하는 HDR 밝기 허용 여부
		 * @return HSV 성분으로 계산한 RGB 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(F32 h, F32 s, F32 v, bool hdr) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 적색·녹색·청색 색상을 HSV 성분으로 분해합니다.
		 * @param[in] rgbColor 변환할 원본 RGB 색상
		 * @param[out] h 계산된 색상(Hue) 성분
		 * @param[out] s 계산된 채도(Saturation) 성분
		 * @param[out] v 계산된 명도(Value) 성분
		 */
		static void RGBToHSV(const ColorRGB& rgbColor, F32& h, F32& s, F32& v) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 색상을 제한된 보간 계수로 선형 보간합니다.
		 * @param[in] a 시작 색상
		 * @param[in] b 끝 색상
		 * @param[in] t 보간 계수 (0.0~1.0 범위로 제한)
		 * @return 두 색상을 선형 보간한 결과
		 */
		[[nodiscard]] static ColorRGB Lerp(const ColorRGB& a, const ColorRGB& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 색상을 선형 보간합니다.
		 * @param[in] a 시작 색상
		 * @param[in] b 끝 색상
		 * @param[in] t 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 결과
		 */
		[[nodiscard]] static ColorRGB LerpUnclamped(const ColorRGB& a, const ColorRGB& b, F32 t) noexcept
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
		 * @brief 적색·녹색·청색 성분을 저장하는 내부 벡터 값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT3, DirectX::XMFLOAT3> value;
	};

	extern template class ColorRGB<I32>;
	extern template class ColorRGB<F32>;
}
