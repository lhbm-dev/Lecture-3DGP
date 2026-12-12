#pragma once

#include "Math.hpp"

namespace TUK
{
	struct Vector3D;
	struct Vector4D;
	struct ColorRGB;

	/**
	 * @struct ColorRGBA
	 * @brief 알파 채널을 포함한 색상 값의 산술과 표현 변환을 제공합니다.
	 */
	struct ColorRGBA : public DirectX::XMFLOAT4
	{
		ColorRGBA();
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param value 값
		 */
		explicit ColorRGBA(float value);
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param newR 적색
		 * @param newG 녹색
		 * @param newB 두 번째 입력 값
		 */
		explicit ColorRGBA(float newR, float newG, float newB);
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param newR 적색
		 * @param newG 녹색
		 * @param newB 두 번째 입력 값
		 * @param a 첫 번째 입력 값
		 */
		explicit ColorRGBA(float newR, float newG, float newB, float a);
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] newRgb `rgb`
		 * @param a 첫 번째 입력 값
		 */
		explicit ColorRGBA(const ColorRGB& newRgb, float a = 1.0f);
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 * @param alpha 알파
		 */
		explicit ColorRGBA(const Vector3D& vector, float alpha = 1.0f);
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 */
		explicit ColorRGBA(const Vector4D& vector);

		ColorRGBA(const ColorRGBA& color);
		ColorRGBA& operator=(const ColorRGBA& other);

		ColorRGBA(ColorRGBA&& color) noexcept;
		ColorRGBA& operator=(ColorRGBA&& other) noexcept;

		operator COLORREF() const;

		/**
		 * @brief 완전히 투명한 색상을 반환합니다.
		 * @return 완전히 투명한 색상
		 */
		static ColorRGBA GetClear();

		/**
		 * @brief 검은색을 반환합니다.
		 * @return 검은색
		 */
		static ColorRGBA GetBlack();

		/**
		 * @brief 흰색을 반환합니다.
		 * @return 흰색
		 */
		static ColorRGBA GetWhite();

		/**
		 * @brief 빨간색을 반환합니다.
		 * @return 빨간색
		 */
		static ColorRGBA GetRed();

		/**
		 * @brief 초록색을 반환합니다.
		 * @return 초록색
		 */
		static ColorRGBA GetGreen();

		/**
		 * @brief 파란색을 반환합니다.
		 * @return 파란색
		 */
		static ColorRGBA GetBlue();

		/**
		 * @brief 노란색을 반환합니다.
		 * @return 노란색
		 */
		static ColorRGBA GetYellow();

		/**
		 * @brief 청록색을 반환합니다.
		 * @return 청록색
		 */
		static ColorRGBA GetCyan();

		/**
		 * @brief 자홍색을 반환합니다.
		 * @return 자홍색
		 */
		static ColorRGBA GetMagenta();

		/**
		 * @brief `Gray`를 반환합니다.
		 * @return `Gray`
		 */
		static ColorRGBA GetGray();

		/**
		 * @brief `Grey`를 반환합니다.
		 * @return `Grey`
		 */
		static ColorRGBA GetGrey();

		/**
		 * @brief 선형 공간의 색상 성분을 감마 공간으로 변환합니다.
		 * @return 색상 성분을 감마 공간으로 변환한 색상
		 */
		ColorRGBA GetGamma() const;

		/**
		 * @brief 감마 공간의 색상 성분을 선형 공간으로 변환합니다.
		 * @return 색상 성분을 선형 공간으로 변환한 색상
		 */
		ColorRGBA GetLinear() const;

		/**
		 * @brief 색상 성분으로 회색조 밝기를 계산합니다.
		 * @return 적색·녹색·청색의 밝기 기여도를 합산한 값
		 */
		float GetGrayscale() const;

		/**
		 * @brief 최댓값 색상 컴포넌트를 반환합니다.
		 * @return 최댓값 색상 컴포넌트
		 */
		float GetMaxColorComponent() const;

		/**
		 * @brief 색상·채도·명도 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param h `h`
		 * @param s `s`
		 * @param v `v`
		 * @return 색상·채도·명도 성분으로 계산한 적색·녹색·청색 색상
		 */
		static ColorRGBA HSVToRGB(float h, float s, float v);

		/**
		 * @brief 색상·채도·명도 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param h `h`
		 * @param s `s`
		 * @param v `v`
		 * @param hdr `hdr`
		 * @return 색상·채도·명도 성분으로 계산한 적색·녹색·청색 색상
		 */
		static ColorRGBA HSVToRGB(float h, float s, float v, bool hdr);

		/**
		 * @brief 적색·녹색·청색 성분을 색상·채도·명도 성분으로 변환합니다.
		 * @param[in] rgbColor 적색·녹색·청색 색상
		 * @param h `h`
		 * @param s `s`
		 * @param v `v`
		 */
		static void RGBToHSV(const ColorRGBA& rgbColor, float& h, float& s, float& v);

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] newB 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		static ColorRGBA Lerp(const ColorRGBA& a, const ColorRGBA& newB, float t);

		/**
		 * @brief 보간 계수를 제한하지 않고 두 값을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] newB 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 값
		 */
		static ColorRGBA LerpUnclamped(const ColorRGBA& a, const ColorRGBA& newB, float t);

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		static bool IsApproximately(const ColorRGBA& lhs, const ColorRGBA& rhs, float epsilon = Mathf::EPSILON);

		bool operator==(const ColorRGBA& other) const;
		bool operator!=(const ColorRGBA& other) const;

		/**
		 * @brief 입력 또는 구성 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분이 유한한지 여부
		 */
		bool IsFinite() const;

		/**
		 * @brief 색상 성분이 일반 밝기 범위의 상한을 넘는지 확인합니다.
		 * @return 색상 성분의 일반 밝기 상한 초과 여부
		 */
		bool IsHDR() const;

		/**
		 * @brief 투명 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 알파 성분의 완전 투명 여부
		 */
		bool IsTransparent(float epsilon = Mathf::EPSILON) const;

		/**
		 * @brief 불투명 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 알파 성분의 완전 불투명 여부
		 */
		bool IsOpaque(float epsilon = Mathf::EPSILON) const;

		/**
		 * @brief 적색·녹색·청색 성분을 3차원 벡터로 변환합니다.
		 * @return 적색·녹색·청색을 순서대로 담은 벡터
		 */
		Vector3D ToVector3D() const;

		/**
		 * @brief 색상 성분을 4차원 벡터로 변환합니다.
		 * @return 적색·녹색·청색·불투명도를 순서대로 담은 벡터
		 */
		Vector4D ToVector4D() const;

		/**
		 * @brief 적색·녹색·청색 색상 형식으로 변환합니다.
		 * @return 알파 성분을 제외한 색상
		 */
		ColorRGB ToColorRGB() const;
	};
}
