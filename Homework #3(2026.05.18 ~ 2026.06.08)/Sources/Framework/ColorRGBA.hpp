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
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param value 값
		 */
		explicit ColorRGBA(float value) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param r 적색
		 * @param g 녹색
		 * @param b 두 번째 입력 값
		 * @param a 첫 번째 입력 값
		 */
		ColorRGBA(float r, float g, float b, float a = 1.0f) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] values `values`
		 */
		explicit ColorRGBA(const float* values) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] rgb `rgb`
		 * @param a 첫 번째 입력 값
		 */
		ColorRGBA(const ColorRGB& rgb, float a = 1.0f) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 * @param alpha 알파
		 */
		explicit ColorRGBA(const Vector3D& vector, float alpha = 1.0f) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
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
		 * @brief `ColorRGBA`를 로드합니다.
		 * @param[in] color 색상
		 * @return 지정한 색상의 성분을 담은 벡터
		 */
		static DirectX::XMVECTOR Load(const ColorRGBA& color) noexcept;

		/**
		 * @brief `ColorRGBA`를 저장합니다.
		 * @param destination 결과를 저장할 대상
		 * @param source 연산에 사용할 원본 데이터
		 */
		static void Store(ColorRGBA& destination, DirectX::XMVECTOR source) noexcept;

		operator Vector4D() const noexcept;
	};
}
