/**
 * @file
 * @brief 알파 채널을 포함한 색상 값의 산술과 표현 변환 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class ColorRGB;

	/**
	 * @class ColorRGBA
	 * @brief 알파 채널을 포함한 색상 값의 산술과 표현 변환 기능을 제공합니다.
	 * @tparam TScalar 색상 채널을 표현할 스칼라 타입
	 */
	template <Scalarable TScalar>
	class ColorRGBA
	{
	public:
		ColorRGBA() noexcept;

		/**
		 * @brief 모든 색상 및 알파 채널을 동일한 값으로 초기화합니다.
		 * @param[in] value 적색·녹색·청색·알파 채널에 공통으로 지정할 값
		 */
		explicit ColorRGBA(TScalar value) noexcept;

		/**
		 * @brief 지정한 적색·녹색·청색·알파 채널 값으로 색상을 초기화합니다.
		 * @param[in] r 적색 채널 값
		 * @param[in] g 녹색 채널 값
		 * @param[in] b 청색 채널 값
		 * @param[in] a 알파(불투명도) 채널 값
		 */
		ColorRGBA(
			TScalar r,
			TScalar g,
			TScalar b,
			TScalar a = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) noexcept;

		/**
		 * @brief 네 개의 연속된 채널 값 배열로 색상을 초기화합니다.
		 * @param[in] values 적색·녹색·청색·알파 순으로 저장된 배열 포인터
		 */
		explicit ColorRGBA(const TScalar* values) noexcept;

		/**
		 * @brief 알파 없는 색상과 지정한 알파 값으로 색상을 초기화합니다.
		 * @param[in] rgb 적색·녹색·청색 채널을 복사할 원본 색상
		 * @param[in] a 알파(불투명도) 채널 값
		 */
		explicit ColorRGBA(
			const ColorRGB<TScalar>& rgb,
			TScalar                  a = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) noexcept;

		/**
		 * @brief 3차원 벡터와 지정한 알파 값으로 색상을 초기화합니다.
		 * @param[in] vector 적색·녹색·청색 채널로 사용할 3차원 벡터
		 * @param[in] alpha 알파(불투명도) 채널 값
		 */
		explicit ColorRGBA(
			const Vector3D<TScalar>& vector,
			TScalar                  alpha = static_cast<TScalar>(std::same_as<TScalar, I32> ? 255 : 1)) noexcept;

		/**
		 * @brief 4차원 벡터의 각 성분으로 색상을 초기화합니다.
		 * @param[in] vector 적색·녹색·청색·알파 채널로 사용할 4차원 벡터
		 */
		explicit ColorRGBA(const Vector4D<TScalar>& vector) noexcept;

		/**
		 * @brief SIMD 벡터의 네 성분으로 색상을 초기화합니다.
		 * @param[in] vector 적색·녹색·청색·알파 채널을 담은 SIMD 벡터
		 */
		explicit ColorRGBA(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 4성분 실수 구조체로 색상을 초기화합니다.
		 * @param[in] source 적색·녹색·청색·알파 채널을 담은 원본 구조체
		 */
		explicit ColorRGBA(const DirectX::XMFLOAT4& source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 4성분 정수 구조체로 색상을 초기화합니다.
		 * @param[in] source 적색·녹색·청색·알파 채널을 담은 원본 구조체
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
		 * @brief 해당 색상의 적색 채널 값을 반환합니다.
		 * @return 적색 채널 값
		 */
		[[nodiscard]] TScalar GetR() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 색상의 적색 채널을 설정합니다.
		 * @param[in] component 설정할 적색 채널 값
		 */
		void SetR(TScalar component) noexcept;

		/**
		 * @brief 해당 색상의 녹색 채널 값을 반환합니다.
		 * @return 녹색 채널 값
		 */
		[[nodiscard]] TScalar GetG() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 색상의 녹색 채널을 설정합니다.
		 * @param[in] component 설정할 녹색 채널 값
		 */
		void SetG(TScalar component) noexcept;

		/**
		 * @brief 해당 색상의 청색 채널 값을 반환합니다.
		 * @return 청색 채널 값
		 */
		[[nodiscard]] TScalar GetB() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 색상의 청색 채널을 설정합니다.
		 * @param[in] component 설정할 청색 채널 값
		 */
		void SetB(TScalar component) noexcept;

		/**
		 * @brief 해당 색상의 알파(불투명도) 채널 값을 반환합니다.
		 * @return 알파 채널 값
		 */
		[[nodiscard]] TScalar GetA() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 색상의 알파(불투명도) 채널을 설정합니다.
		 * @param[in] component 설정할 알파 채널 값
		 */
		void SetA(TScalar component) noexcept;

		/**
		 * @brief 지정한 값으로 해당 색상의 네 채널을 한 번에 설정합니다.
		 * @param[in] r 저장할 적색 채널 값
		 * @param[in] g 저장할 녹색 채널 값
		 * @param[in] b 저장할 청색 채널 값
		 * @param[in] a 저장할 알파 채널 값
		 */
		void Set(TScalar r, TScalar g, TScalar b, TScalar a) noexcept;

		/**
		 * @brief 해당 색상이 완전히 투명한 상태인지 확인합니다.
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 알파 성분의 완전 투명 여부
		 */
		[[nodiscard]] bool IsTransparent(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 해당 색상이 완전히 불투명한 상태인지 확인합니다.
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
		 * @brief 지정한 색상을 SIMD 벡터로 불러옵니다.
		 * @param[in] color 변환할 원본 색상
		 * @return 지정한 색상의 성분을 담은 SIMD 벡터
		 */
		static DirectX::XMVECTOR Load(const ColorRGBA& color) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief SIMD 벡터의 성분을 지정한 색상 객체에 저장합니다.
		 * @param[out] destination 변환한 성분을 저장할 색상
		 * @param[in] source 저장할 원본 SIMD 벡터
		 */
		static void Store(ColorRGBA& destination, DirectX::XMVECTOR source) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 허용 오차 안에서 두 색상이 같은지 확인합니다.
		 * @param[in] lhs 비교할 첫 번째 색상
		 * @param[in] rhs 비교할 두 번째 색상
		 * @param[in] epsilon 채널 비교 시 허용할 오차
		 * @return 두 색상의 모든 채널이 허용 오차 내에서 일치하는지 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const ColorRGBA& lhs,
			const ColorRGBA& rhs,
			F32 epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 색상 사이를 선형 보간합니다.
		 * @param[in] start 보간 시작 색상
		 * @param[in] end 보간 끝 색상
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 색상
		 */
		[[nodiscard]] static ColorRGBA Lerp(const ColorRGBA& start, const ColorRGBA& end, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 적색·녹색·청색과 알파 성분을 담은 저장값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT4, DirectX::XMFLOAT4> value;
	};

	extern template class ColorRGBA<I32>;
	extern template class ColorRGBA<F32>;
}
