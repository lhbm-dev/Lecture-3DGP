/**
 * @file
 * @brief 네 성분 값의 산술과 변환 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class Vector2D;

	template <Scalarable TScalar>
	class Vector3D;

	/**
	 * @class Vector4D
	 * @brief 네 성분 값의 산술과 변환 기능을 제공합니다.
	 * @tparam TScalar 벡터 성분을 표현할 스칼라 타입
	 */
	template <Scalarable TScalar>
	class Vector4D
	{
	public:
		Vector4D() noexcept;

		/**
		 * @brief 네 성분을 동일한 스칼라 값으로 초기화합니다.
		 * @param[in] scalar X, Y, Z, W 성분에 공통으로 지정할 값
		 */
		explicit Vector4D(TScalar scalar) noexcept;

		/**
		 * @brief 지정한 X, Y, Z, W 성분으로 4차원 벡터를 초기화합니다.
		 * @param[in] x X 축 성분 값
		 * @param[in] y Y 축 성분 값
		 * @param[in] z Z 축 성분 값
		 * @param[in] w W 성분 값
		 */
		Vector4D(TScalar x, TScalar y, TScalar z, TScalar w) noexcept;

		/**
		 * @brief 2차원 벡터와 지정한 Z, W 성분으로 4차원 벡터를 초기화합니다.
		 * @param[in] vector X와 Y 성분을 복사할 2차원 벡터
		 * @param[in] z Z 축 성분 값
		 * @param[in] w W 성분 값
		 */
		explicit Vector4D(const Vector2D<TScalar>& vector, TScalar z = TScalar{}, TScalar w = TScalar{}) noexcept;

		/**
		 * @brief 3차원 벡터와 지정한 W 성분으로 4차원 벡터를 초기화합니다.
		 * @param[in] vector X, Y, Z 성분을 복사할 3차원 벡터
		 * @param[in] w W 성분 값
		 */
		explicit Vector4D(const Vector3D<TScalar>& vector, TScalar w = TScalar{}) noexcept;

		/**
		 * @brief DirectXMath SIMD 벡터로 4차원 벡터를 초기화합니다.
		 * @param[in] vector 네 성분을 담은 SIMD 벡터
		 */
		explicit Vector4D(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 4성분 실수 구조체로 4차원 벡터를 초기화합니다.
		 * @param[in] source 복사할 4성분 실수 구조체
		 */
		explicit Vector4D(const DirectX::XMFLOAT4& source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 4성분 정수 구조체로 4차원 벡터를 초기화합니다.
		 * @param[in] source 복사할 4성분 정수 구조체
		 */
		explicit Vector4D(const DirectX::XMINT4& source) noexcept requires std::same_as<TScalar, I32>;

		Vector4D(const Vector4D& other) noexcept = default;
		Vector4D& operator=(const Vector4D& other) noexcept = default;

		Vector4D(Vector4D&& other) noexcept = default;
		Vector4D& operator=(Vector4D&& other) noexcept = default;

		[[nodiscard]] operator Vector2D<TScalar>() const noexcept;

		[[nodiscard]] operator Vector3D<TScalar>() const noexcept;

		[[nodiscard]] operator DirectX::XMVECTOR() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMFLOAT4() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMINT4() const noexcept requires std::same_as<TScalar, I32>;

		[[nodiscard]] TScalar& operator[](USize index) noexcept;
		[[nodiscard]] TScalar operator[](USize index) const noexcept;

		[[nodiscard]] Vector4D operator+() const noexcept;
		[[nodiscard]] Vector4D operator-() const noexcept;

		[[nodiscard]] Vector4D operator+(const Vector4D& other) const noexcept;
		[[nodiscard]] Vector4D operator-(const Vector4D& other) const noexcept;

		Vector4D& operator+=(const Vector4D& other) noexcept;
		Vector4D& operator-=(const Vector4D& other) noexcept;

		[[nodiscard]] Vector4D operator*(TScalar scalar) const noexcept;
		[[nodiscard]] Vector4D operator/(TScalar scalar) const noexcept;

		Vector4D& operator*=(TScalar scalar) noexcept;
		Vector4D& operator/=(TScalar scalar) noexcept;

		[[nodiscard]] bool operator==(const Vector4D& other) const noexcept;
		[[nodiscard]] bool operator!=(const Vector4D& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Vector4D& other) const noexcept;

		/**
		 * @brief 해당 벡터의 X 축 성분을 반환합니다.
		 * @return X 축 성분 값
		 */
		[[nodiscard]] TScalar GetX() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 벡터의 X 축 성분을 설정합니다.
		 * @param[in] x X 축 성분에 지정할 값
		 */
		void SetX(TScalar x) noexcept;

		/**
		 * @brief 해당 벡터의 Y 축 성분을 반환합니다.
		 * @return Y 축 성분 값
		 */
		[[nodiscard]] TScalar GetY() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 벡터의 Y 축 성분을 설정합니다.
		 * @param[in] y Y 축 성분에 지정할 값
		 */
		void SetY(TScalar y) noexcept;

		/**
		 * @brief 해당 벡터의 Z 축 성분을 반환합니다.
		 * @return Z 축 성분 값
		 */
		[[nodiscard]] TScalar GetZ() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 벡터의 Z 축 성분을 설정합니다.
		 * @param[in] z Z 축 성분에 지정할 값
		 */
		void SetZ(TScalar z) noexcept;

		/**
		 * @brief 해당 벡터의 W 성분을 반환합니다.
		 * @return W 성분 값
		 */
		[[nodiscard]] TScalar GetW() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 벡터의 W 성분을 설정합니다.
		 * @param[in] w W 성분에 지정할 값
		 */
		void SetW(TScalar w) noexcept;

		/**
		 * @brief 지정한 값으로 해당 벡터의 네 성분을 한 번에 설정합니다.
		 * @param[in] x X 축 성분에 저장할 값
		 * @param[in] y Y 축 성분에 저장할 값
		 * @param[in] z Z 축 성분에 저장할 값
		 * @param[in] w W 성분에 저장할 값
		 */
		void Set(TScalar x, TScalar y, TScalar z, TScalar w) noexcept;

		/**
		 * @brief 해당 벡터의 길이를 반환합니다.
		 * @return 해당 벡터의 유클리드 길이
		 */
		[[nodiscard]] F32 GetMagnitude() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 벡터의 길이 제곱을 반환합니다.
		 * @return 각 성분의 제곱을 더한 값
		 */
		[[nodiscard]] F32 GetSqrMagnitude() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 벡터의 길이를 반환합니다.
		 * @return 각 성분의 제곱합에 제곱근을 적용한 벡터 길이
		 */
		[[nodiscard]] F32 GetLength() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 벡터의 길이 제곱을 반환합니다.
		 * @return 각 성분의 제곱을 더한 값
		 */
		[[nodiscard]] F32 GetLengthSquared() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 방향은 유지하고 길이를 정규화한 값을 반환합니다.
		 * @return 방향을 유지하고 길이를 1로 맞춘 벡터
		 */
		[[nodiscard]] Vector4D GetNormalized() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 벡터의 모든 성분이 허용 오차 내에서 0인지 확인합니다.
		 * @param[in] epsilon 성분 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 영벡터 여부
		 */
		[[nodiscard]] bool IsZero(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 해당 벡터의 모든 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분의 유한성 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 */
		void Normalize() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 내적을 계산합니다.
		 * @param[in] other 내적을 계산할 상대 벡터
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		[[nodiscard]] F32 Dot(const Vector4D& other) const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 모든 성분이 0인 벡터를 반환합니다.
		 * @return 모든 성분이 0인 벡터
		 */
		[[nodiscard]] static Vector4D GetZero() noexcept;

		/**
		 * @brief 모든 성분이 1인 벡터를 반환합니다.
		 * @return 모든 성분이 1인 벡터
		 */
		[[nodiscard]] static Vector4D GetOne() noexcept;

		/**
		 * @brief 모든 성분이 양의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 양의 무한대가 지정된 벡터
		 */
		[[nodiscard]] static Vector4D GetPositiveInfinity() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 모든 성분이 음의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 음의 무한대가 지정된 벡터
		 */
		[[nodiscard]] static Vector4D GetNegativeInfinity() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 벡터를 DirectXMath SIMD 벡터로 불러옵니다.
		 * @param[in] vec 변환할 원본 벡터
		 * @return DirectXMath 연산에 사용할 SIMD 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Vector4D& vec) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath SIMD 벡터의 성분을 지정한 벡터 객체에 저장합니다.
		 * @param[out] d 변환한 성분을 저장할 벡터
		 * @param[in] s 저장할 원본 SIMD 벡터
		 */
		static void Store(Vector4D& d, DirectX::XMVECTOR s) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 허용 오차 안에서 두 벡터의 성분이 같은지 확인합니다.
		 * @param[in] lhs 비교할 첫 번째 벡터
		 * @param[in] rhs 비교할 두 번째 벡터
		 * @param[in] epsilon 성분 비교 시 허용할 오차
		 * @return 두 벡터의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Vector4D& lhs,
			const Vector4D& rhs,
			F32             epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 각 성분에서 더 큰 값을 선택합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 큰 값인 벡터
		 */
		[[nodiscard]] static Vector4D Max(const Vector4D& a, const Vector4D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 각 성분에서 더 작은 값을 선택합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 작은 값인 벡터
		 */
		[[nodiscard]] static Vector4D Min(const Vector4D& a, const Vector4D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터의 각 성분을 지정한 최소·최대 벡터 범위 안으로 제한합니다.
		 * @param[in] value 범위를 제한할 원본 벡터
		 * @param[in] min 각 성분의 하한 벡터
		 * @param[in] max 각 성분의 상한 벡터
		 * @return 지정한 범위로 제한된 벡터
		 */
		[[nodiscard]] static Vector4D Clamp(const Vector4D& value, const Vector4D& min, const Vector4D& max) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터의 길이를 지정한 최대 길이 이하로 제한합니다.
		 * @param[in] vector 길이를 제한할 원본 벡터
		 * @param[in] maxLength 허용할 최대 길이
		 * @return 최대 길이 이하로 제한된 벡터
		 */
		[[nodiscard]] static Vector4D ClampMagnitude(const Vector4D& vector, F32 maxLength) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터에 지정한 성분별 배율을 곱합니다.
		 * @param[in] vector 크기를 바꿀 벡터
		 * @param[in] scale 입력 벡터의 각 성분에 곱할 배율
		 * @return 각 성분에 대응하는 배율을 곱한 벡터
		 */
		[[nodiscard]] static Vector4D Scale(const Vector4D& vector, const Vector4D& scale) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 방향을 유지하면서 지정한 벡터의 길이를 1로 정규화합니다.
		 * @param[in] value 정규화할 원본 벡터
		 * @return 방향을 유지하고 길이를 1로 맞춘 벡터
		 */
		[[nodiscard]] static Vector4D Normalize(const Vector4D& value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 내적을 계산합니다.
		 * @param[in] a 내적을 계산할 첫 번째 벡터
		 * @param[in] b 내적을 계산할 두 번째 벡터
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		[[nodiscard]] static F32 Dot(const Vector4D& a, const Vector4D& b) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 두 위치 사이의 거리를 계산합니다.
		 * @param[in] a 거리를 잴 첫 번째 위치
		 * @param[in] b 거리를 잴 두 번째 위치
		 * @return 지정한 두 위치 사이의 유클리드 거리
		 */
		[[nodiscard]] static F32 Distance(const Vector4D& a, const Vector4D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 방향 벡터 사이의 각도를 도 단위로 계산합니다.
		 * @param[in] a 첫 번째 방향 벡터
		 * @param[in] b 두 번째 방향 벡터
		 * @return 두 방향 사이의 도 단위 각도
		 */
		[[nodiscard]] static F32 Angle(const Vector4D& a, const Vector4D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터를 지정한 방향에 투영합니다.
		 * @param[in] vector 투영할 벡터
		 * @param[in] onNormal 투영 기준으로 사용할 방향 벡터
		 * @return 입력 벡터의 지정한 방향 성분
		 */
		[[nodiscard]] static Vector4D Project(const Vector4D& vector, const Vector4D& onNormal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 표면 법선을 기준으로 입사 벡터를 반사합니다.
		 * @param[in] vector 반사할 입사 방향 벡터
		 * @param[in] normal 표면의 법선 벡터
		 * @return 법선을 기준으로 반사한 벡터
		 */
		[[nodiscard]] static Vector4D Reflect(const Vector4D& vector, const Vector4D& normal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 0과 1 사이로 제한해 두 벡터를 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 벡터
		 */
		[[nodiscard]] static Vector4D Lerp(const Vector4D& a, const Vector4D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 벡터를 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 벡터
		 */
		[[nodiscard]] static Vector4D LerpUnclamped(const Vector4D& a, const Vector4D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 0과 1 사이로 제한해 두 방향 벡터를 구면 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 보간 계수
		 * @return 구면 보간된 벡터
		 */
		[[nodiscard]] static Vector4D Slerp(const Vector4D& a, const Vector4D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 방향 벡터를 구면 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 보간 계수
		 * @return 구면 보간된 벡터
		 */
		[[nodiscard]] static Vector4D SlerpUnclamped(const Vector4D& a, const Vector4D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 한 단계에서 이동할 수 있는 최대 거리를 제한해 목표 위치에 접근합니다.
		 * @param[in] current 현재 위치 벡터
		 * @param[in] target 접근할 목표 위치 벡터
		 * @param[in] maxDistanceDelta 이번 단계에서 허용할 최대 이동 거리
		 * @return 지정한 최대 거리만큼 목표에 접근한 벡터
		 */
		[[nodiscard]] static Vector4D MoveTowards(
			const Vector4D& current,
			const Vector4D& target,
			F32             maxDistanceDelta) noexcept requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 벡터의 네 좌표 성분을 담은 저장값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT4, DirectX::XMFLOAT4> value;
	};

	extern template class Vector4D<I32>;
	extern template class Vector4D<F32>;

	[[nodiscard]] Vector4D<I32> operator*(I32 scalar, const Vector4D<I32>& vector) noexcept;
	[[nodiscard]] Vector4D<F32> operator*(F32 scalar, const Vector4D<F32>& vector) noexcept;
}
