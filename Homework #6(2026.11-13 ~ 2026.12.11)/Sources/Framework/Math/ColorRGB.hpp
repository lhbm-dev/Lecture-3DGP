/**
 * @file
 * @brief 알파 채널이 없는 색상 값의 산술과 표현 변환 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "Mathf.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class ColorRGBA;

	/**
	 * @class ColorRGB
	 * @brief 알파 채널이 없는 색상 값의 산술과 표현 변환 기능을 제공합니다.
	 * @tparam TScalar 색상 채널을 표현할 스칼라 타입
	 */
	template <Scalarable TScalar>
	class ColorRGB
	{
	public:
		ColorRGB() noexcept;

		/**
		 * @brief 모든 색상 채널을 동일한 값으로 초기화합니다.
		 * @param[in] value 적색·녹색·청색 채널에 공통으로 지정할 값
		 */
		explicit ColorRGB(TScalar value) noexcept;

		/**
		 * @brief 지정한 적색·녹색·청색 채널 값으로 색상을 초기화합니다.
		 * @param[in] r 적색 채널 값
		 * @param[in] g 녹색 채널 값
		 * @param[in] b 청색 채널 값
		 */
		ColorRGB(TScalar r, TScalar g, TScalar b) noexcept;

		/**
		 * @brief 3차원 벡터의 각 성분으로 색상을 초기화합니다.
		 * @param[in] vector 적색·녹색·청색 채널로 사용할 3차원 벡터
		 */
		explicit ColorRGB(const Vector3D<TScalar>& vector) noexcept;

		/**
		 * @brief 4차원 벡터의 앞 세 성분으로 색상을 초기화합니다.
		 * @param[in] vector 적색·녹색·청색 채널로 사용할 4차원 벡터
		 */
		explicit ColorRGB(const Vector4D<TScalar>& vector) noexcept;

		/**
		 * @brief 알파 채널을 제외한 색상 성분으로 색상을 초기화합니다.
		 * @param[in] color 적색·녹색·청색 채널을 복사할 원본 색상
		 */
		explicit ColorRGB(const ColorRGBA<TScalar>& color) noexcept;

		/**
		 * @brief SIMD 벡터의 앞 세 성분으로 색상을 초기화합니다.
		 * @param[in] vector 적색·녹색·청색 채널을 담은 SIMD 벡터
		 */
		explicit ColorRGB(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 3성분 실수 구조체로 색상을 초기화합니다.
		 * @param[in] source 적색·녹색·청색 채널을 담은 원본 구조체
		 */
		explicit ColorRGB(const DirectX::XMFLOAT3& source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 3성분 정수 구조체로 색상을 초기화합니다.
		 * @param[in] source 적색·녹색·청색 채널을 담은 원본 구조체
		 */
		explicit ColorRGB(const DirectX::XMINT3& source) noexcept requires std::same_as<TScalar, I32>;

		ColorRGB(const ColorRGB& color) noexcept = default;
		ColorRGB& operator=(const ColorRGB& other) noexcept = default;

		ColorRGB(ColorRGB&& color) noexcept = default;
		ColorRGB& operator=(ColorRGB&& other) noexcept = default;

		[[nodiscard]] operator DirectX::XMVECTOR() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMFLOAT3() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMINT3() const noexcept requires std::same_as<TScalar, I32>;

		[[nodiscard]] bool operator==(const ColorRGB& other) const noexcept;
		[[nodiscard]] bool operator!=(const ColorRGB& other) const noexcept;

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
		 * @brief 지정한 값으로 해당 색상의 적색·녹색·청색 채널을 한 번에 설정합니다.
		 * @param[in] r 저장할 적색 채널 값
		 * @param[in] g 저장할 녹색 채널 값
		 * @param[in] b 저장할 청색 채널 값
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
		 * @brief 해당 색상의 채널 중 가장 큰 값을 반환합니다.
		 * @return 적색·녹색·청색 채널 중 최댓값
		 */
		[[nodiscard]] TScalar GetMaxColorComponent() const noexcept;

		/**
		 * @brief 해당 색상의 모든 채널이 유한한 값인지 확인합니다.
		 * @return 모든 채널의 유한성 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 해당 색상이 일반 밝기 범위의 상한을 넘는지 확인합니다.
		 * @return 고명암비 밝기 범위 초과 여부
		 */
		[[nodiscard]] bool IsHDR() const noexcept;

		/**
		 * @brief 적색·녹색·청색 성분을 3차원 벡터로 변환합니다.
		 * @return 적색·녹색·청색을 순서대로 담은 벡터
		 */
		[[nodiscard]] Vector3D<TScalar> ToVector3D() const noexcept;

		/**
		 * @brief 지정한 불투명도를 더해 4차원 벡터로 변환합니다.
		 * @param[in] alpha 네 번째 성분에 사용할 불투명도
		 * @return 적색·녹색·청색·불투명도를 순서대로 담은 벡터
		 */
		[[nodiscard]] Vector4D<TScalar> ToVector4D(TScalar alpha) const noexcept;

		/**
		 * @brief 지정한 불투명도를 더해 알파 채널이 포함된 색상으로 변환합니다.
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
		 * @return 회색 색상 값
		 */
		[[nodiscard]] static ColorRGB GetGray() noexcept;

		/**
		 * @brief 회색을 반환합니다.
		 * @return 회색 색상 값
		 */
		[[nodiscard]] static ColorRGB GetGrey() noexcept;

		/**
		 * @brief 지정한 색상을 SIMD 벡터로 불러옵니다.
		 * @param[in] color 변환할 원본 색상
		 * @return 지정한 색상의 성분을 담은 SIMD 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const ColorRGB& color) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief SIMD 벡터의 성분을 지정한 색상 객체에 저장합니다.
		 * @param[out] destination 변환한 성분을 저장할 색상
		 * @param[in] source 저장할 원본 SIMD 벡터
		 */
		static void Store(ColorRGB& destination, DirectX::XMVECTOR source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 허용 오차 안에서 두 색상이 같은지 확인합니다.
		 * @param[in] lhs 비교할 첫 번째 색상
		 * @param[in] rhs 비교할 두 번째 색상
		 * @param[in] epsilon 채널 비교 시 허용할 오차
		 * @return 두 색상의 모든 채널이 허용 오차 내에서 일치하는지 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const ColorRGB& lhs,
			const ColorRGB& rhs,
			F32             epsilon = Mathf::EPSILON) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 선형 색 공간의 단일 채널 값을 감마 색 공간으로 변환합니다.
		 * @param[in] value 선형 색 공간의 색상 채널 값
		 * @return 감마 색 공간으로 변환한 채널 값
		 */
		[[nodiscard]] static F32 LinearToGammaSpace(F32 value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 감마 색 공간의 단일 채널 값을 선형 색 공간으로 변환합니다.
		 * @param[in] value 감마 색 공간의 색상 채널 값
		 * @return 선형 색 공간으로 변환한 채널 값
		 */
		[[nodiscard]] static F32 GammaToLinearSpace(F32 value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 색상·채도·명도 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param[in] h 0과 1 사이의 색상 값
		 * @param[in] s 0과 1 사이의 채도 값
		 * @param[in] v 0과 1 사이의 명도 값
		 * @return 변환된 적색·녹색·청색 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(F32 h, F32 s, F32 v) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 색상·채도·명도 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param[in] h 0과 1 사이의 색상 값
		 * @param[in] s 0과 1 사이의 채도 값
		 * @param[in] v 0과 1 사이의 명도 값
		 * @param[in] hdr 고명암비 색상 허용 여부
		 * @return 변환된 적색·녹색·청색 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(F32 h, F32 s, F32 v, bool hdr) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 적색·녹색·청색 색상을 색상·채도·명도 성분으로 변환합니다.
		 * @param[in] source 변환할 적색·녹색·청색 색상
		 * @param[out] h 계산된 색상 값을 저장할 변수
		 * @param[out] s 계산된 채도 값을 저장할 변수
		 * @param[out] v 계산된 명도 값을 저장할 변수
		 */
		static void RGBToHSV(const ColorRGB& source, F32& h, F32& s, F32& v) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 0과 1 사이로 제한해 두 색상을 선형 보간합니다.
		 * @param[in] a 보간 시작 색상
		 * @param[in] b 보간 끝 색상
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 색상
		 */
		[[nodiscard]] static ColorRGB Lerp(const ColorRGB& a, const ColorRGB& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 색상을 선형 보간합니다.
		 * @param[in] a 보간 시작 색상
		 * @param[in] b 보간 끝 색상
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 색상
		 */
		[[nodiscard]] static ColorRGB LerpUnclamped(const ColorRGB& a, const ColorRGB& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 적색·녹색·청색 성분을 담은 저장값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT3, DirectX::XMFLOAT3> value;
	};

	extern template class ColorRGB<I32>;
	extern template class ColorRGB<F32>;
}
