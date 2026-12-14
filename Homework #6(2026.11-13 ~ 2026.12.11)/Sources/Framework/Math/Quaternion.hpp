/**
 * @file
 * @brief 3차원 회전의 합성, 보간 및 벡터 변환 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "Vector3D.hpp"

namespace TUK
{
	/**
	 * @class Quaternion
	 * @brief 3차원 회전의 합성, 보간 및 벡터 변환 기능을 제공합니다.
	 * @tparam TScalar 쿼터니언 성분을 표현할 스칼라 타입
	 */
	template <Scalarable TScalar>
	class Quaternion
	{
	public:
		Quaternion() noexcept;

		/**
		 * @brief 모든 성분을 동일한 값으로 초기화합니다.
		 * @param[in] value X, Y, Z, W 성분에 공통으로 지정할 값
		 */
		explicit Quaternion(TScalar value) noexcept;

		/**
		 * @brief 지정한 네 성분으로 쿼터니언을 초기화합니다.
		 * @param[in] x 허수부 X 성분
		 * @param[in] y 허수부 Y 성분
		 * @param[in] z 허수부 Z 성분
		 * @param[in] w 실수부 W 성분
		 */
		Quaternion(TScalar x, TScalar y, TScalar z, TScalar w) noexcept;

		/**
		 * @brief DirectXMath SIMD 벡터로 쿼터니언을 초기화합니다.
		 * @param[in] quaternion 복사할 SIMD 쿼터니언 벡터
		 */
		explicit Quaternion(DirectX::XMVECTOR quaternion) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 4성분 실수 구조체로 쿼터니언을 초기화합니다.
		 * @param[in] source 복사할 4성분 실수 구조체
		 */
		explicit Quaternion(const DirectX::XMFLOAT4& source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 4성분 정수 구조체로 쿼터니언을 초기화합니다.
		 * @param[in] source 복사할 4성분 정수 구조체
		 */
		explicit Quaternion(const DirectX::XMINT4& source) noexcept requires std::same_as<TScalar, I32>;

		Quaternion(const Quaternion& other) noexcept = default;
		Quaternion& operator=(const Quaternion& other) noexcept = default;

		Quaternion(Quaternion&& other) noexcept = default;
		Quaternion& operator=(Quaternion&& other) noexcept = default;

		[[nodiscard]] operator DirectX::XMVECTOR() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMFLOAT4() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMINT4() const noexcept requires std::same_as<TScalar, I32>;

		[[nodiscard]] TScalar& operator[](USize index) noexcept;
		[[nodiscard]] TScalar operator[](USize index) const noexcept;

		[[nodiscard]] Quaternion operator+(const Quaternion& other) const noexcept;
		[[nodiscard]] Quaternion operator-(const Quaternion& other) const noexcept;

		Quaternion& operator+=(const Quaternion& other) noexcept;
		Quaternion& operator-=(const Quaternion& other) noexcept;

		[[nodiscard]] Quaternion operator*(TScalar scalar) const noexcept;
		[[nodiscard]] Quaternion operator/(TScalar scalar) const noexcept;

		[[nodiscard]] Quaternion operator*(const Quaternion& other) const noexcept;
		[[nodiscard]] Vector3D<F32> operator*(const Vector3D<F32>& vector) const noexcept
			requires std::same_as<TScalar, F32>;

		Quaternion& operator*=(TScalar scalar) noexcept;
		Quaternion& operator/=(TScalar scalar) noexcept;

		Quaternion& operator*=(const Quaternion& other) noexcept;

		[[nodiscard]] bool operator==(const Quaternion& other) const noexcept;
		[[nodiscard]] bool operator!=(const Quaternion& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Quaternion& other) const noexcept;

		/**
		 * @brief 해당 쿼터니언의 X 성분을 반환합니다.
		 * @return 허수부 X 성분 값
		 */
		[[nodiscard]] TScalar GetX() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 쿼터니언의 X 성분을 설정합니다.
		 * @param[in] component 설정할 X 성분 값
		 */
		void SetX(TScalar component) noexcept;

		/**
		 * @brief 해당 쿼터니언의 Y 성분을 반환합니다.
		 * @return 허수부 Y 성분 값
		 */
		[[nodiscard]] TScalar GetY() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 쿼터니언의 Y 성분을 설정합니다.
		 * @param[in] component 설정할 Y 성분 값
		 */
		void SetY(TScalar component) noexcept;

		/**
		 * @brief 해당 쿼터니언의 Z 성분을 반환합니다.
		 * @return 허수부 Z 성분 값
		 */
		[[nodiscard]] TScalar GetZ() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 쿼터니언의 Z 성분을 설정합니다.
		 * @param[in] component 설정할 Z 성분 값
		 */
		void SetZ(TScalar component) noexcept;

		/**
		 * @brief 해당 쿼터니언의 W 성분을 반환합니다.
		 * @return 실수부 W 성분 값
		 */
		[[nodiscard]] TScalar GetW() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 쿼터니언의 W 성분을 설정합니다.
		 * @param[in] component 설정할 W 성분 값
		 */
		void SetW(TScalar component) noexcept;

		/**
		 * @brief 지정한 값으로 해당 쿼터니언의 네 성분을 한 번에 설정합니다.
		 * @param[in] x X 성분에 지정할 값
		 * @param[in] y Y 성분에 지정할 값
		 * @param[in] z Z 성분에 지정할 값
		 * @param[in] w W 성분에 지정할 값
		 */
		void Set(TScalar x, TScalar y, TScalar z, TScalar w) noexcept;

		/**
		 * @brief 해당 회전을 오일러 각으로 반환합니다.
		 * @return 각 축의 회전을 도 단위로 표현한 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetEulerAngles() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 오일러 각으로 해당 회전을 설정합니다.
		 * @param[in] eulerDegrees 각 축의 회전을 도 단위로 나타낸 값
		 */
		void SetEulerAngles(const Vector3D<F32>& eulerDegrees) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 쿼터니언의 크기를 계산합니다.
		 * @return 해당 쿼터니언의 크기
		 */
		[[nodiscard]] F32 GetMagnitude() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 쿼터니언의 크기의 제곱을 계산합니다.
		 * @return 해당 쿼터니언의 크기의 제곱
		 */
		[[nodiscard]] F32 GetSqrMagnitude() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 방향은 유지하고 길이를 정규화한 값을 반환합니다.
		 * @return 크기를 1로 맞춘 쿼터니언
		 */
		[[nodiscard]] Quaternion GetNormalized() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 시작 방향에서 목표 방향으로 향하는 회전을 설정합니다.
		 * @param[in] from 회전 전의 시작 방향
		 * @param[in] to 회전 후의 목표 방향
		 */
		void SetFromToRotation(const Vector3D<F32>& from, const Vector3D<F32>& to) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 전방 방향을 바라보도록 해당 회전을 설정합니다.
		 * @param[in] view 바라볼 전방 방향 벡터
		 */
		void SetLookRotation(const Vector3D<F32>& view) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 전방 방향과 위쪽 기준 방향을 바라보도록 해당 회전을 설정합니다.
		 * @param[in] view 바라볼 전방 방향 벡터
		 * @param[in] up 위쪽 기준 방향 벡터
		 */
		void SetLookRotation(const Vector3D<F32>& view, const Vector3D<F32>& up) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 쿼터니언의 모든 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분의 유한성 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 해당 쿼터니언이 허용 오차 내에서 정규화된 단위 쿼터니언인지 확인합니다.
		 * @param[in] epsilon 크기 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 정규화 여부
		 */
		[[nodiscard]] bool IsNormalized(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 방향을 유지하면서 해당 쿼터니언의 크기를 1로 정규화합니다.
		 */
		void Normalize() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 회전을 회전각과 회전축 표현으로 분해해 출력 변수에 저장합니다.
		 * @param[out] angleDegrees 도 단위의 회전각을 저장할 변수
		 * @param[out] axis 정규화된 회전축 방향을 저장할 변수
		 */
		void ToAngleAxis(F32& angleDegrees, Vector3D<F32>& axis) const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 회전을 정규화한 단위 쿼터니언을 반환합니다.
		 * @param[in] rotation 정규화할 원본 회전 쿼터니언
		 * @return 크기를 1로 맞춘 쿼터니언
		 */
		[[nodiscard]] static Quaternion Normalize(const Quaternion& rotation) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 회전을 적용하지 않는 항등 쿼터니언을 반환합니다.
		 * @return 회전이 없는 항등 쿼터니언
		 */
		[[nodiscard]] static Quaternion GetIdentity() noexcept;

		/**
		 * @brief 지정한 회전을 DirectXMath SIMD 벡터로 불러옵니다.
		 * @param[in] quat 변환할 원본 회전 사원수
		 * @return DirectXMath 연산에 사용할 SIMD 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Quaternion& quat) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief DirectXMath SIMD 벡터의 성분을 지정한 쿼터니언 객체에 저장합니다.
		 * @param[out] d 변환 결과를 저장할 회전 사원수
		 * @param[in] s 저장할 원본 SIMD 벡터
		 */
		static void Store(Quaternion& d, DirectX::XMVECTOR s) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 허용 오차 안에서 두 회전이 같은지 확인합니다.
		 * @param[in] lhs 비교할 첫 번째 회전
		 * @param[in] rhs 비교할 두 번째 회전
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 두 회전의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Quaternion& lhs,
			const Quaternion& rhs,
			F32 epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 회전 사이의 각도를 도 단위로 계산합니다.
		 * @param[in] a 첫 번째 회전
		 * @param[in] b 두 번째 회전
		 * @return 두 회전 사이의 도 단위 각도
		 */
		[[nodiscard]] static F32 Angle(const Quaternion& a, const Quaternion& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 축과 각도로 회전을 구성합니다.
		 * @param[in] angleDegrees 도 단위의 회전각
		 * @param[in] axis 회전 기준으로 사용할 축 방향 벡터
		 * @return 지정한 축과 각도로 표현한 회전
		 */
		[[nodiscard]] static Quaternion AngleAxis(F32 angleDegrees, Vector3D<F32> axis) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 도 단위의 각 축 오일러 각을 쿼터니언 회전으로 변환합니다.
		 * @param[in] xDegrees 도 단위의 X 축 회전각
		 * @param[in] yDegrees 도 단위의 Y 축 회전각
		 * @param[in] zDegrees 도 단위의 Z 축 회전각
		 * @return 지정한 오일러 각으로 표현한 회전
		 */
		[[nodiscard]] static Quaternion Euler(F32 xDegrees, F32 yDegrees, F32 zDegrees) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 도 단위의 오일러 각 벡터를 쿼터니언 회전으로 변환합니다.
		 * @param[in] eulerDegrees 각 축의 회전을 도 단위로 담은 벡터
		 * @return 지정한 오일러 각으로 표현한 회전
		 */
		[[nodiscard]] static Quaternion Euler(const Vector3D<F32>& eulerDegrees) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 회전을 되돌리는 역회전을 계산합니다.
		 * @param[in] rotation 역회전을 구할 원본 회전
		 * @return 지정한 회전을 되돌리는 사원수
		 */
		[[nodiscard]] static Quaternion Inverse(const Quaternion& rotation) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 지정한 쿼터니언의 켤레 쿼터니언을 계산합니다.
		 * @param[in] rotation 켤레를 구할 원본 쿼터니언
		 * @return 허수부 부호를 반전한 켤레 쿼터니언
		 */
		[[nodiscard]] static Quaternion Conjugate(const Quaternion& rotation) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 쿼터니언의 내적을 계산합니다.
		 * @param[in] a 첫 번째 쿼터니언
		 * @param[in] b 두 번째 쿼터니언
		 * @return 대응 성분을 곱해 합산한 내적 값
		 */
		[[nodiscard]] static F32 Dot(const Quaternion& a, const Quaternion& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 0과 1 사이로 제한해 두 회전을 선형 보간합니다.
		 * @param[in] a 보간 시작 회전
		 * @param[in] b 보간 끝 회전
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 회전
		 */
		[[nodiscard]] static Quaternion Lerp(const Quaternion& a, const Quaternion& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 회전을 선형 보간합니다.
		 * @param[in] a 보간 시작 회전
		 * @param[in] b 보간 끝 회전
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 회전
		 */
		[[nodiscard]] static Quaternion LerpUnclamped(const Quaternion& a, const Quaternion& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 0과 1 사이로 제한해 두 회전을 구면 선형 보간합니다.
		 * @param[in] a 보간 시작 회전
		 * @param[in] b 보간 끝 회전
		 * @param[in] t 보간 계수
		 * @return 구면 선형 보간된 회전
		 */
		[[nodiscard]] static Quaternion Slerp(const Quaternion& a, const Quaternion& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 회전을 구면 선형 보간합니다.
		 * @param[in] a 보간 시작 회전
		 * @param[in] b 보간 끝 회전
		 * @param[in] t 보간 계수
		 * @return 구면 선형 보간된 회전
		 */
		[[nodiscard]] static Quaternion SlerpUnclamped(const Quaternion& a, const Quaternion& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 시작 방향을 목표 방향으로 옮기는 회전을 계산합니다.
		 * @param[in] fromDirection 회전 전의 시작 방향 벡터
		 * @param[in] toDirection 회전 후의 목표 방향 벡터
		 * @return 시작 방향을 목표 방향으로 옮기는 회전
		 */
		[[nodiscard]] static Quaternion FromToRotation(
			const Vector3D<F32>& fromDirection,
			const Vector3D<F32>& toDirection) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 전방 방향과 위쪽 기준 방향으로 회전을 구성합니다.
		 * @param[in] forward 바라볼 전방 방향 벡터
		 * @param[in] up 위쪽 기준 방향 벡터
		 * @return 지정한 전방과 위쪽 방향으로 구성한 회전
		 */
		[[nodiscard]] static Quaternion LookRotation(const Vector3D<F32>& forward, const Vector3D<F32>& up) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 최대 회전량 안에서 목표 회전에 접근합니다.
		 * @param[in] from 시작 회전
		 * @param[in] to 접근할 목표 회전
		 * @param[in] maxDegreesDelta 이번 단계에서 허용할 도 단위의 최대 회전각
		 * @return 지정한 최대 회전량으로 목표에 접근한 회전
		 */
		[[nodiscard]] static Quaternion RotateTowards(
			const Quaternion& from,
			const Quaternion& to,
			F32               maxDegreesDelta) noexcept requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 회전을 나타내는 쿼터니언의 네 성분.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT4, DirectX::XMFLOAT4> value;
	};

	extern template class Quaternion<I32>;
	extern template class Quaternion<F32>;
}
