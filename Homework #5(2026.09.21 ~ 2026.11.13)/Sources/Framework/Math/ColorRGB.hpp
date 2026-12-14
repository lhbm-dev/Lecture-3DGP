/**
 * @file
 * @brief 적색·녹색·청색 색상 구조체와 연산 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "Mathf.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class ColorRGBA;

	/**
	 * @class ColorRGB
	 * @brief 알파 채널이 없는 색상 값의 산술과 표현 변환을 제공합니다.
	 */
	template <Scalarable TScalar>
	class ColorRGB
	{
	public:
		ColorRGB() noexcept;

		/**
		 * @brief 적색·녹색·청색 성분을 모두 동일한 값으로 초기화합니다.
		 * @param[in] value 세 색상 채널에 공통으로 저장할 값
		 */
		explicit ColorRGB(TScalar value) noexcept;

		/**
		 * @brief 지정한 적색·녹색·청색 성분으로 색상을 생성합니다.
		 * @param[in] r 저장할 적색 성분
		 * @param[in] g 저장할 녹색 성분
		 * @param[in] b 저장할 청색 성분
		 */
		ColorRGB(TScalar r, TScalar g, TScalar b) noexcept;

		/**
		 * @brief 3차원 벡터의 X·Y·Z 성분을 적색·녹색·청색으로 복사해 색상을 생성합니다.
		 * @param[in] vector 색상 성분으로 변환할 3차원 벡터
		 */
		explicit ColorRGB(const Vector3D<TScalar>& vector) noexcept;

		/**
		 * @brief 4차원 벡터의 X·Y·Z 성분을 적색·녹색·청색으로 복사해 색상을 생성합니다.
		 * @param[in] vector 색상 성분으로 변환할 4차원 벡터
		 */
		explicit ColorRGB(const Vector4D<TScalar>& vector) noexcept;

		/**
		 * @brief 알파 포함 색상의 적색·녹색·청색 성분을 복사해 색상을 생성합니다.
		 * @param[in] color 알파 채널을 제외하고 복사할 원본 색상
		 */
		explicit ColorRGB(const ColorRGBA<TScalar>& color) noexcept;

		/**
		 * @brief DirectXMath SIMD 벡터의 X·Y·Z 성분으로 색상을 생성합니다.
		 * @param[in] vector 적색·녹색·청색 성분을 담은 DirectXMath 벡터
		 */
		explicit ColorRGB(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief `DirectX::XMFLOAT3` 구조체의 성분을 복사해 색상을 생성합니다.
		 * @param[in] source 복사할 원본 `XMFLOAT3` 데이터
		 */
		explicit ColorRGB(const DirectX::XMFLOAT3& source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief `DirectX::XMINT3` 구조체의 성분을 복사해 색상을 생성합니다.
		 * @param[in] source 복사할 원본 `XMINT3` 데이터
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
		 * @brief 적색 성분을 반환합니다.
		 * @return 적색 성분 값
		 */
		[[nodiscard]] TScalar GetR() const noexcept;

		/**
		 * @brief 적색 성분을 설정합니다.
		 * @param[in] component 새로 저장할 적색 성분 값
		 */
		void SetR(TScalar component) noexcept;

		/**
		 * @brief 녹색 성분을 반환합니다.
		 * @return 녹색 성분 값
		 */
		[[nodiscard]] TScalar GetG() const noexcept;

		/**
		 * @brief 녹색 성분을 설정합니다.
		 * @param[in] component 새로 저장할 녹색 성분 값
		 */
		void SetG(TScalar component) noexcept;

		/**
		 * @brief 청색 성분을 반환합니다.
		 * @return 청색 성분 값
		 */
		[[nodiscard]] TScalar GetB() const noexcept;

		/**
		 * @brief 청색 성분을 설정합니다.
		 * @param[in] component 새로 저장할 청색 성분 값
		 */
		void SetB(TScalar component) noexcept;

		/**
		 * @brief 지정한 값으로 적색·녹색·청색 성분을 한 번에 설정합니다.
		 * @param[in] r 저장할 적색 성분
		 * @param[in] g 저장할 녹색 성분
		 * @param[in] b 저장할 청색 성분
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
		 * @brief 적색·녹색·청색 성분 중 가장 큰 값을 반환합니다.
		 * @return 세 색상 성분 중 최댓값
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
		 * @brief 지정한 불투명도를 더해 적색·녹색·청색 색상을 변환합니다.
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
		 * @brief 회색을 반환합니다.
		 * @return 회색
		 */
		[[nodiscard]] static ColorRGB GetGrey() noexcept;

		/**
		 * @brief 지정한 색상을 DirectXMath 연산용 벡터로 불러옵니다.
		 * @param[in] color 불러올 원본 색상
		 * @return 지정한 색상의 성분을 담은 DirectXMath 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const ColorRGB& color) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 벡터의 색상 성분을 대상 객체에 저장합니다.
		 * @param[out] destination 결과를 저장할 대상 색상
		 * @param[in] source 저장할 성분을 담은 DirectXMath 벡터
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
			F32             epsilon = Mathf::Epsilon) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 선형 색 공간의 성분을 감마 색 공간으로 변환합니다.
		 * @param[in] value 선형 공간의 단일 색상 성분
		 * @return 감마 색 공간으로 변환한 성분 값
		 */
		[[nodiscard]] static F32 LinearToGammaSpace(F32 value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 감마 색 공간의 성분을 선형 색 공간으로 변환합니다.
		 * @param[in] value 감마 공간의 단일 색상 성분
		 * @return 선형 색 공간으로 변환한 성분 값
		 */
		[[nodiscard]] static F32 GammaToLinearSpace(F32 value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 색상·채도·명도 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param[in] h 0에서 1 사이의 색상(Hue) 값
		 * @param[in] s 0에서 1 사이의 채도(Saturation) 값
		 * @param[in] v 명도(Value) 값
		 * @return 색상·채도·명도 성분으로 계산한 적색·녹색·청색 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(F32 h, F32 s, F32 v) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 색상·채도·명도 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param[in] h 0에서 1 사이의 색상(Hue) 값
		 * @param[in] s 0에서 1 사이의 채도(Saturation) 값
		 * @param[in] v 명도(Value) 값
		 * @param[in] hdr 명도를 1 이상 HDR 범위로 유지할지 여부
		 * @return 색상·채도·명도 성분으로 계산한 적색·녹색·청색 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(F32 h, F32 s, F32 v, bool hdr) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 적색·녹색·청색 성분을 색상·채도·명도 성분으로 변환합니다.
		 * @param[in] rgbColor 변환할 적색·녹색·청색 색상
		 * @param[out] h 계산된 색상(Hue)을 저장할 출력 변수
		 * @param[out] s 계산된 채도(Saturation)를 저장할 출력 변수
		 * @param[out] v 계산된 명도(Value)를 저장할 출력 변수
		 */
		static void RGBToHSV(const ColorRGB& rgbColor, F32& h, F32& s, F32& v) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 색상 사이를 0에서 1 범위로 제한된 계수로 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 색상
		 * @param[in] b 두 번째 입력 색상
		 * @param[in] t 0에서 1 사이로 제한되는 보간 계수
		 * @return 두 입력을 선형 보간한 색상
		 */
		[[nodiscard]] static ColorRGB Lerp(const ColorRGB& a, const ColorRGB& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 색상을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 색상
		 * @param[in] b 두 번째 입력 색상
		 * @param[in] t 제한 없는 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 색상
		 */
		[[nodiscard]] static ColorRGB LerpUnclamped(const ColorRGB& a, const ColorRGB& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 적색·녹색·청색 성분을 보관하는 내부 DirectX 데이터.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT3, DirectX::XMFLOAT3> value;
	};

	extern template class ColorRGB<I32>;
	extern template class ColorRGB<F32>;
}
