/**
 * @file
 * @brief 알파 채널을 포함한 32비트 실수형 RGBA 색상 클래스를 선언합니다.
 */
#pragma once

#include <iostream>

#include <DirectXMath.h>

#include "MathF.hpp"

namespace TUK
{
	class ColorRGB;
	class Vector3D;
	class Vector4D;

	/**
	 * @class ColorRGBA
	 * @brief 알파 채널을 포함한 색상 값의 산술과 표현 변환을 제공합니다.
	 */
	class ColorRGBA : public DirectX::XMFLOAT4
	{
	public:
		ColorRGBA() noexcept;
		/**
		 * @brief 네 성분을 동일한 값으로 채워 색상을 초기화합니다.
		 * @param value 각 성분에 저장할 값
		 */
		explicit ColorRGBA(float value) noexcept;
		/**
		 * @brief 지정한 적색·녹색·청색·알파 성분으로 색상을 초기화합니다.
		 * @param r 적색 성분
		 * @param g 녹색 성분
		 * @param b 청색 성분
		 * @param a 알파 성분
		 */
		ColorRGBA(float r, float g, float b, float a = 1.0f) noexcept;
		/**
		 * @brief 연속된 4개 실수 배열에서 RGBA 성분을 읽어 색상을 초기화합니다.
		 * @param[in] values RGBA 네 성분이 담긴 실수 배열
		 */
		explicit ColorRGBA(const float* values) noexcept;
		/**
		 * @brief RGB 색상과 알파 값으로 RGBA 색상을 초기화합니다.
		 * @param[in] rgb 복사에 사용할 RGB 색상
		 * @param a 알파 성분
		 */
		ColorRGBA(const ColorRGB& rgb, float a = 1.0f) noexcept;
		/**
		 * @brief 3차원 벡터와 알파 값으로 RGBA 색상을 초기화합니다.
		 * @param[in] vector RGB 성분으로 사용할 3차원 벡터
		 * @param alpha 알파 성분
		 */
		explicit ColorRGBA(const Vector3D& vector, float alpha = 1.0f) noexcept;
		/**
		 * @brief 4차원 벡터의 네 성분으로 색상을 초기화합니다.
		 * @param[in] vector 복사에 사용할 4차원 벡터
		 */
		ColorRGBA(const Vector4D& vector) noexcept;

		ColorRGBA(const ColorRGBA& other) noexcept = default;
		ColorRGBA& operator=(const ColorRGBA& other) noexcept;

		ColorRGBA(ColorRGBA&& other) noexcept = default;
		ColorRGBA& operator=(ColorRGBA&& other) noexcept;

		ColorRGBA& operator=(const Vector4D& other) noexcept;

		bool operator==(const ColorRGBA& other) const noexcept;
		bool operator!=(const ColorRGBA& other) const noexcept;

		ColorRGBA operator+(const ColorRGBA& other) const noexcept;
		ColorRGBA operator-(const ColorRGBA& other) const noexcept;

		ColorRGBA& operator+=(const ColorRGBA& other) noexcept;
		ColorRGBA& operator-=(const ColorRGBA& other) noexcept;

		ColorRGBA operator*(const ColorRGBA& other) const noexcept;

		ColorRGBA operator*(float scalar) const noexcept;
		ColorRGBA operator/(float scalar) const noexcept;

		ColorRGBA& operator*=(const ColorRGBA& other) noexcept;

		ColorRGBA& operator*=(float scalar) noexcept;
		ColorRGBA& operator/=(float scalar) noexcept;

		/**
		 * @brief 적색·녹색·청색 색상 형식으로 변환합니다.
		 * @return 알파 성분을 제외한 색상
		 */
		[[nodiscard]] ColorRGB ToColorRGB() const noexcept;

		/**
		 * @brief 색상 성분을 4차원 벡터로 변환합니다.
		 * @return 적색·녹색·청색·불투명도를 순서대로 담은 벡터
		 */
		[[nodiscard]] Vector4D ToVector4D() const noexcept;

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] start 시작
		 * @param[in] end 끝
		 * @param t 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		[[nodiscard]] static ColorRGBA Lerp(const ColorRGBA& start, const ColorRGBA& end, float t) noexcept;

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const ColorRGBA& lhs,
			const ColorRGBA& rhs,
			float            epsilon = Mathf::Epsilon) noexcept;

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
		 * @brief 투명 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 알파 성분의 완전 투명 여부
		 */
		[[nodiscard]] bool IsTransparent(float epsilon = Mathf::Epsilon) const noexcept;

		/**
		 * @brief 불투명 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 알파 성분의 완전 불투명 여부
		 */
		[[nodiscard]] bool IsOpaque(float epsilon = Mathf::Epsilon) const noexcept;

		/**
		 * @brief 지정한 색상을 DirectXMath SIMD 연산용 벡터로 불러옵니다.
		 * @param[in] color 변환할 색상
		 * @return 지정한 색상의 성분을 담은 SIMD 벡터
		 */
		static DirectX::XMVECTOR Load(const ColorRGBA& color) noexcept;

		/**
		 * @brief DirectXMath SIMD 벡터의 네 성분을 대상 색상에 저장합니다.
		 * @param[out] destination 결과를 저장할 대상 색상
		 * @param source 저장할 SIMD 벡터
		 */
		static void Store(ColorRGBA& destination, DirectX::XMVECTOR source) noexcept;

		operator Vector4D() const noexcept;
	};
}
