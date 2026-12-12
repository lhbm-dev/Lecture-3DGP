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
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param value 값
		 */
		explicit ColorRGB(TScalar value) noexcept;
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param r 적색
		 * @param g 녹색
		 * @param b 두 번째 입력 값
		 */
		ColorRGB(TScalar r, TScalar g, TScalar b) noexcept;
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 */
		explicit ColorRGB(const Vector3D<TScalar>& vector) noexcept;
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 */
		explicit ColorRGB(const Vector4D<TScalar>& vector) noexcept;
		/**
		 * @brief 원본의 상태를 복사해 새 인스턴스를 초기화합니다.
		 * @param[in] color 색상
		 */
		explicit ColorRGB(const ColorRGBA<TScalar>& color) noexcept;
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param vector 벡터
		 */
		explicit ColorRGB(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] source 연산에 사용할 원본 데이터
		 */
		explicit ColorRGB(const DirectX::XMFLOAT3& source) noexcept requires std::same_as<TScalar, F32>;
		/**
		 * @brief `ColorRGB` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] source 연산에 사용할 원본 데이터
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
		 * @brief 저장할 청색 성분
		 * @param r 저장할 적색 성분
		 * @param g 저장할 녹색 성분
		 * @param b 저장할 청색 성분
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
		 * @brief 최댓값 색상 컴포넌트를 반환합니다.
		 * @return 최댓값 색상 컴포넌트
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
		 * @param alpha 네 번째 성분에 사용할 불투명도
		 * @return 적색·녹색·청색·불투명도를 순서대로 담은 벡터
		 */
		[[nodiscard]] Vector4D<TScalar> ToVector4D(TScalar alpha) const noexcept;

		/**
		 * @brief 지정한 불투명도를 더해 적색·녹색·청색 색상을 변환합니다.
		 * @param alpha 변환 결과에 추가할 불투명도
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
		 * @brief `Gray`를 반환합니다.
		 * @return `Gray`
		 */
		[[nodiscard]] static ColorRGB GetGray() noexcept;

		/**
		 * @brief `Grey`를 반환합니다.
		 * @return `Grey`
		 */
		[[nodiscard]] static ColorRGB GetGrey() noexcept;

		/**
		 * @brief `ColorRGB`를 로드합니다.
		 * @param[in] color 색상
		 * @return 지정한 색상의 성분을 담은 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const ColorRGB& color) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief `ColorRGB`를 저장합니다.
		 * @param destination 결과를 저장할 대상
		 * @param source 연산에 사용할 원본 데이터
		 */
		static void Store(ColorRGB& destination, DirectX::XMVECTOR source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const ColorRGB& lhs,
			const ColorRGB& rhs,
			F32             epsilon = Mathf::Epsilon) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 선형 색 공간의 성분을 감마 색 공간으로 변환합니다.
		 * @param value 값
		 * @return 감마 색 공간으로 변환한 성분 값
		 */
		[[nodiscard]] static F32 LinearToGammaSpace(F32 value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 감마 색 공간의 성분을 선형 색 공간으로 변환합니다.
		 * @param value 값
		 * @return 선형 색 공간으로 변환한 성분 값
		 */
		[[nodiscard]] static F32 GammaToLinearSpace(F32 value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 색상·채도·명도 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param h `h`
		 * @param s `s`
		 * @param v `v`
		 * @return 색상·채도·명도 성분으로 계산한 적색·녹색·청색 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(F32 h, F32 s, F32 v) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 색상·채도·명도 성분을 적색·녹색·청색 색상으로 변환합니다.
		 * @param h `h`
		 * @param s `s`
		 * @param v `v`
		 * @param hdr `hdr`
		 * @return 색상·채도·명도 성분으로 계산한 적색·녹색·청색 색상
		 */
		[[nodiscard]] static ColorRGB HSVToRGB(F32 h, F32 s, F32 v, bool hdr) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 적색·녹색·청색 성분을 색상·채도·명도 성분으로 변환합니다.
		 * @param[in] rgbColor 적색·녹색·청색 색상
		 * @param h `h`
		 * @param s `s`
		 * @param v `v`
		 */
		static void RGBToHSV(const ColorRGB& rgbColor, F32& h, F32& s, F32& v) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		[[nodiscard]] static ColorRGB Lerp(const ColorRGB& a, const ColorRGB& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 값을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 값
		 */
		[[nodiscard]] static ColorRGB LerpUnclamped(const ColorRGB& a, const ColorRGB& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT3, DirectX::XMFLOAT3> value;
	};

	extern template class ColorRGB<I32>;
	extern template class ColorRGB<F32>;
}
