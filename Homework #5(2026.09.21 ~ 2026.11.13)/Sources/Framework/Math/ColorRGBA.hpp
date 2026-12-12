#pragma once

#include "../Core/Common.hpp"

#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class ColorRGB;

	/**
	 * @class ColorRGBA
	 * @brief 알파 채널을 포함한 색상 값의 산술과 표현 변환을 제공합니다.
	 */
	template <Scalarable TScalar>
	class ColorRGBA
	{
	public:
		ColorRGBA() noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param value 값
		 */
		explicit ColorRGBA(TScalar value) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param r 적색
		 * @param g 녹색
		 * @param b 두 번째 입력 값
		 * @param a 첫 번째 입력 값
		 */
		ColorRGBA(
			TScalar r,
			TScalar g,
			TScalar b,
			TScalar a = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] values `values`
		 */
		explicit ColorRGBA(const TScalar* values) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] rgb `rgb`
		 * @param a 첫 번째 입력 값
		 */
		ColorRGBA(
			const ColorRGB<TScalar>& rgb,
			TScalar                  a = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 * @param alpha 알파
		 */
		explicit ColorRGBA(
			const Vector3D<TScalar>& vector,
			TScalar                  alpha = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 */
		ColorRGBA(const Vector4D<TScalar>& vector) noexcept;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param vector 벡터
		 */
		explicit ColorRGBA(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] source 연산에 사용할 원본 데이터
		 */
		explicit ColorRGBA(const DirectX::XMFLOAT4& source) noexcept requires std::same_as<TScalar, F32>;
		/**
		 * @brief `ColorRGBA` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] source 연산에 사용할 원본 데이터
		 */
		explicit ColorRGBA(const DirectX::XMINT4& source) noexcept requires std::same_as<TScalar, I32>;

		ColorRGBA(const ColorRGBA& other) noexcept = default;
		ColorRGBA& operator=(const ColorRGBA& other) noexcept = default;

		ColorRGBA(ColorRGBA&& other) noexcept = default;
		ColorRGBA& operator=(ColorRGBA&& other) noexcept = default;

		ColorRGBA& operator=(const Vector4D<TScalar>& other) noexcept;

		operator Vector4D<TScalar>() const noexcept;

		[[nodiscard]] operator DirectX::XMVECTOR() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMFLOAT4() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMINT4() const noexcept requires std::same_as<TScalar, I32>;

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
		 * @brief 적색을 반환합니다.
		 * @return 적색
		 */
		[[nodiscard]] TScalar GetR() const noexcept;

		/**
		 * @brief 적색을 지정합니다.
		 * @param component 컴포넌트
		 */
		void SetR(TScalar component) noexcept;

		/**
		 * @brief 녹색을 반환합니다.
		 * @return 녹색
		 */
		[[nodiscard]] TScalar GetG() const noexcept;

		/**
		 * @brief 녹색을 지정합니다.
		 * @param component 컴포넌트
		 */
		void SetG(TScalar component) noexcept;

		/**
		 * @brief 청색을 반환합니다.
		 * @return 청색
		 */
		[[nodiscard]] TScalar GetB() const noexcept;

		/**
		 * @brief 청색을 지정합니다.
		 * @param component 컴포넌트
		 */
		void SetB(TScalar component) noexcept;

		/**
		 * @brief 알파를 반환합니다.
		 * @return 알파
		 */
		[[nodiscard]] TScalar GetA() const noexcept;

		/**
		 * @brief 알파를 지정합니다.
		 * @param component 컴포넌트
		 */
		void SetA(TScalar component) noexcept;

		/**
		 * @brief 저장할 청색 성분
		 * @param r 저장할 적색 성분
		 * @param g 저장할 녹색 성분
		 * @param b 저장할 청색 성분
		 * @param a 저장할 불투명도 성분
		 */
		void Set(TScalar r, TScalar g, TScalar b, TScalar a) noexcept;

		/**
		 * @brief 투명 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 알파 성분의 완전 투명 여부
		 */
		[[nodiscard]] bool IsTransparent(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 불투명 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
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
		 * @brief `ColorRGBA`를 로드합니다.
		 * @param[in] color 색상
		 * @return 지정한 색상의 성분을 담은 벡터
		 */
		static DirectX::XMVECTOR Load(const ColorRGBA& color) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief `ColorRGBA`를 저장합니다.
		 * @param destination 결과를 저장할 대상
		 * @param source 연산에 사용할 원본 데이터
		 */
		static void Store(ColorRGBA& destination, DirectX::XMVECTOR source) noexcept requires std::same_as<TScalar, F32>
		;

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
			F32 epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] start 시작
		 * @param[in] end 끝
		 * @param t 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		[[nodiscard]] static ColorRGBA Lerp(const ColorRGBA& start, const ColorRGBA& end, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT4, DirectX::XMFLOAT4> value;
	};

	extern template class ColorRGBA<I32>;
	extern template class ColorRGBA<F32>;
}
