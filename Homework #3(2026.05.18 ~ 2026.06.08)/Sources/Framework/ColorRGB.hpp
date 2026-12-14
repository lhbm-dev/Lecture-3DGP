/**
 * @file
 * @brief 알파 채널이 없는 32비트 실수형 RGB 색상 클래스 `ColorRGB`를 선언합니다.
 */

#pragma once

#include <DirectXMath.h>

#include "MathF.hpp"

namespace TUK
{
	class Vector3D;
	class Vector4D;
	class ColorRGBA;

	/**
	 * @class ColorRGB
	 * @brief 알파 채널이 없는 색상 값의 산술과 표현 변환을 제공합니다.
	 */
	class ColorRGB : public DirectX::XMFLOAT3
	{
	public:
		ColorRGB() noexcept;
		/**
		 * @brief 모든 색상 성분을 동일한 값으로 초기화합니다.
		 * @param[in] value 적색·녹색·청색에 공통으로 설정할 값
		 */
		explicit ColorRGB(float value) noexcept;
		/**
		 * @brief 지정한 적색·녹색·청색 성분으로 색상을 초기화합니다.
		 * @param[in] newR 적색 성분 값
		 * @param[in] newG 녹색 성분 값
		 * @param[in] newB 청색 성분 값
		 */
		ColorRGB(float newR, float newG, float newB) noexcept;
		/**
		 * @brief 3차원 벡터의 성분을 색상으로 변환해 초기화합니다.
		 * @param[in] vector 적색·녹색·청색 성분에 대응하는 3차원 벡터
		 */
		explicit ColorRGB(const Vector3D& vector) noexcept;
		/**
		 * @brief 4차원 벡터의 앞 세 성분을 색상으로 변환해 초기화합니다.
		 * @param[in] vector 적색·녹색·청색 성분에 대응하는 4차원 벡터
		 */
		explicit ColorRGB(const Vector4D& vector) noexcept;
		/**
		 * @brief 알파가 포함된 색상에서 알파 성분을 제외하고 초기화합니다.
		 * @param[in] color 복사할 원본 RGBA 색상
		 */
		explicit ColorRGB(const ColorRGBA& color) noexcept;

		ColorRGB(const ColorRGB& color) noexcept;
		ColorRGB& operator=(const ColorRGB& other) noexcept;

		ColorRGB(ColorRGB&& color) noexcept;
		ColorRGB& operator=(ColorRGB&& other) noexcept;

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
		 * @brief 선형 색 공간의 단일 성분을 감마 색 공간으로 변환합니다.
		 * @param[in] value 선형 공간의 색상 성분 값
		 * @return 감마 색 공간으로 변환한 성분 값
		 */
		[[nodiscard]] static float LinearToGammaSpace(float value) noexcept;

		/**
		 * @brief 감마 색 공간의 단일 성분을 선형 색 공간으로 변환합니다.
		 * @param[in] value 감마 공간의 색상 성분 값
		 * @return 선형 색 공간으로 변환한 성분 값
		 */
		[[nodiscard]] static float GammaToLinearSpace(float value) noexcept;

		/**
		 * @brief 선형 공간의 색상 성분을 감마 공간으로 변환합니다.
		 * @return 색상 성분을 감마 공간으로 변환한 색상
		 */
		[[nodiscard]] ColorRGB GetGamma() const noexcept;

		/**
		 * @brief 감마 공간의 색상 성분을 선형 공간으로 변환합니다.
		 * @return 색상 성분을 선형 공간으로 변환한 색상
		 */
		[[nodiscard]] ColorRGB GetLinear() const noexcept;

		/**
		 * @brief 색상 성분으로 회색조 밝기를 계산합니다.
		 * @return 적색·녹색·청색의 밝기 기여도를 합산한 값
		 */
		[[nodiscard]] float GetGrayscale() const noexcept;

		/**
		 * @brief 가장 큰 색상 성분 값을 반환합니다.
		 * @return 적색·녹색·청색 중 최댓값
		 */
		[[nodiscard]] float GetMaxColorComponent() const noexcept;

		/**
		 * @brief HSV 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param[in] h 색상(Hue) 성분
		 * @param[in] s 채도(Saturation) 성분
		 * @param[in] v 명도(Value) 성분
		 * @return HSV 성분으로 계산한 RGB 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(float h, float s, float v) noexcept;

		/**
		 * @brief HDR 허용 여부에 따라 HSV 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param[in] h 색상(Hue) 성분
		 * @param[in] s 채도(Saturation) 성분
		 * @param[in] v 명도(Value) 성분
		 * @param[in] hdr 1.0을 초과하는 HDR 밝기 허용 여부
		 * @return HSV 성분으로 계산한 RGB 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(float h, float s, float v, bool hdr) noexcept;

		/**
		 * @brief 적색·녹색·청색 색상을 HSV 성분으로 분해합니다.
		 * @param[in] rgbColor 변환할 원본 RGB 색상
		 * @param[out] h 계산된 색상(Hue) 성분
		 * @param[out] s 계산된 채도(Saturation) 성분
		 * @param[out] v 계산된 명도(Value) 성분
		 */
		static void RGBToHSV(const ColorRGB& rgbColor, float& h, float& s, float& v) noexcept;

		/**
		 * @brief 두 색상을 제한된 보간 계수로 선형 보간합니다.
		 * @param[in] a 시작 색상
		 * @param[in] newB 끝 색상
		 * @param[in] newT 보간 계수 (0.0~1.0 범위로 제한)
		 * @return 두 색상을 선형 보간한 결과
		 */
		[[nodiscard]] static ColorRGB Lerp(const ColorRGB& a, const ColorRGB& newB, float newT) noexcept;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 색상을 선형 보간합니다.
		 * @param[in] a 시작 색상
		 * @param[in] newB 끝 색상
		 * @param[in] newT 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 결과
		 */
		[[nodiscard]] static ColorRGB LerpUnclamped(const ColorRGB& a, const ColorRGB& newB, float newT) noexcept;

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
			float           epsilon = Mathf::Epsilon) noexcept;

		[[nodiscard]] bool operator==(const ColorRGB& other) const noexcept;
		[[nodiscard]] bool operator!=(const ColorRGB& other) const noexcept;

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
		[[nodiscard]] Vector3D ToVector3D() const noexcept;

		/**
		 * @brief 색상 성분을 4차원 벡터로 변환합니다.
		 * @param[in] alpha 네 번째 성분에 사용할 불투명도
		 * @return 적색·녹색·청색·불투명도를 순서대로 담은 벡터
		 */
		[[nodiscard]] Vector4D ToVector4D(float alpha) const noexcept;

		/**
		 * @brief 지정한 불투명도를 더해 RGBA 색상으로 변환합니다.
		 * @param[in] alpha 변환 결과에 추가할 불투명도
		 * @return 원래 적색·녹색·청색과 지정한 불투명도를 담은 색상
		 */
		[[nodiscard]] ColorRGBA ToColorRGBA(float alpha = 1.0f) const noexcept;
	};
}
