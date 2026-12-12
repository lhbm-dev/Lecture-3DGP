#pragma once

#include "Math.hpp"

namespace TUK
{
	struct Vector3D;
	struct Vector4D;
	struct ColorRGBA;

	/**
	 * @struct ColorRGB
	 * @brief 알파 채널이 없는 색상 값의 산술과 표현 변환을 제공합니다.
	 */
	struct ColorRGB : public DirectX::XMFLOAT3
	{
		ColorRGB();
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param value 값
		 */
		ColorRGB(float value);
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param newR 적색
		 * @param newG 녹색
		 * @param newB 두 번째 입력 값
		 */
		ColorRGB(float newR, float newG, float newB);
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 */
		ColorRGB(const Vector3D& vector);
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 */
		ColorRGB(const Vector4D& vector);
		/**
		 * @brief 원본의 상태를 복사해 새 인스턴스를 초기화합니다.
		 * @param[in] color 색상
		 */
		ColorRGB(const ColorRGBA& color);

		ColorRGB(const ColorRGB& color);
		ColorRGB& operator=(const ColorRGB& other);

		ColorRGB(ColorRGB&& color) noexcept;
		ColorRGB& operator=(ColorRGB&& other) noexcept;

		/**
		 * @brief 검은색을 반환합니다.
		 * @return 검은색
		 */
		static ColorRGB GetBlack();

		/**
		 * @brief 흰색을 반환합니다.
		 * @return 흰색
		 */
		static ColorRGB GetWhite();

		/**
		 * @brief 빨간색을 반환합니다.
		 * @return 빨간색
		 */
		static ColorRGB GetRed();

		/**
		 * @brief 초록색을 반환합니다.
		 * @return 초록색
		 */
		static ColorRGB GetGreen();

		/**
		 * @brief 파란색을 반환합니다.
		 * @return 파란색
		 */
		static ColorRGB GetBlue();

		/**
		 * @brief 노란색을 반환합니다.
		 * @return 노란색
		 */
		static ColorRGB GetYellow();

		/**
		 * @brief 청록색을 반환합니다.
		 * @return 청록색
		 */
		static ColorRGB GetCyan();

		/**
		 * @brief 자홍색을 반환합니다.
		 * @return 자홍색
		 */
		static ColorRGB GetMagenta();

		/**
		 * @brief `Gray`를 반환합니다.
		 * @return `Gray`
		 */
		static ColorRGB GetGray();

		/**
		 * @brief `Grey`를 반환합니다.
		 * @return `Grey`
		 */
		static ColorRGB GetGrey();

		/**
		 * @brief 선형 색 공간의 성분을 감마 색 공간으로 변환합니다.
		 * @param value 값
		 * @return 감마 색 공간으로 변환한 성분 값
		 */
		static float LinearToGammaSpace(float value);

		/**
		 * @brief 감마 색 공간의 성분을 선형 색 공간으로 변환합니다.
		 * @param value 값
		 * @return 선형 색 공간으로 변환한 성분 값
		 */
		static float GammaToLinearSpace(float value);

		/**
		 * @brief 선형 공간의 색상 성분을 감마 공간으로 변환합니다.
		 * @return 색상 성분을 감마 공간으로 변환한 색상
		 */
		ColorRGB GetGamma() const;

		/**
		 * @brief 감마 공간의 색상 성분을 선형 공간으로 변환합니다.
		 * @return 색상 성분을 선형 공간으로 변환한 색상
		 */
		ColorRGB GetLinear() const;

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
		static ColorRGB HSVToRGB(float h, float s, float v);

		/**
		 * @brief 색상·채도·명도 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param h `h`
		 * @param s `s`
		 * @param v `v`
		 * @param hdr `hdr`
		 * @return 색상·채도·명도 성분으로 계산한 적색·녹색·청색 색상
		 */
		static ColorRGB HSVToRGB(float h, float s, float v, bool hdr);

		/**
		 * @brief 적색·녹색·청색 성분을 색상·채도·명도 성분으로 변환합니다.
		 * @param[in] rgbColor 적색·녹색·청색 색상
		 * @param h `h`
		 * @param s `s`
		 * @param v `v`
		 */
		static void RGBToHSV(const ColorRGB& rgbColor, float& h, float& s, float& v);

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] newB 두 번째 입력 값
		 * @param newT 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		static ColorRGB Lerp(const ColorRGB& a, const ColorRGB& newB, float newT);

		/**
		 * @brief 보간 계수를 제한하지 않고 두 값을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] newB 두 번째 입력 값
		 * @param newT 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 값
		 */
		static ColorRGB LerpUnclamped(const ColorRGB& a, const ColorRGB& newB, float newT);

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		static bool IsApproximately(const ColorRGB& lhs, const ColorRGB& rhs, float epsilon = Mathf::EPSILON);

		bool operator==(const ColorRGB& other) const;
		bool operator!=(const ColorRGB& other) const;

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
		 * @brief 적색·녹색·청색 성분을 3차원 벡터로 변환합니다.
		 * @return 적색·녹색·청색을 순서대로 담은 벡터
		 */
		Vector3D ToVector3D() const;

		/**
		 * @brief 색상 성분을 4차원 벡터로 변환합니다.
		 * @param alpha 알파
		 * @return 적색·녹색·청색·불투명도를 순서대로 담은 벡터
		 */
		Vector4D ToVector4D(float alpha) const;

		/**
		 * @brief 지정한 불투명도를 더해 적색·녹색·청색 색상을 변환합니다.
		 * @param alpha 알파
		 * @return 원래 적색·녹색·청색과 지정한 불투명도를 담은 색상
		 */
		ColorRGBA ToColorRGBA(float alpha = 1.0f) const;
	};
}
