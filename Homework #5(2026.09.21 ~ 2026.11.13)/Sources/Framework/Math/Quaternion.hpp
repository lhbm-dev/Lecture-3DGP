#pragma once

#include "../Core/Common.hpp"

#include "Vector3D.hpp"

namespace TUK
{
	/**
	 * @class Quaternion
	 * @brief 회전의 합성, 보간 및 벡터 변환을 제공합니다.
	 */
	template <Scalarable TScalar>
	class Quaternion
	{
	public:
		Quaternion() noexcept;
		/**
		 * @brief `Quaternion` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param value 값
		 */
		explicit Quaternion(TScalar value) noexcept;
		/**
		 * @brief `Quaternion` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param x X
		 * @param y Y
		 * @param z Z
		 * @param w W
		 */
		Quaternion(TScalar x, TScalar y, TScalar z, TScalar w) noexcept;
		/**
		 * @brief `Quaternion` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param quaternion `quaternion`
		 */
		explicit Quaternion(DirectX::XMVECTOR quaternion) noexcept requires std::same_as<TScalar, F32>;
		/**
		 * @brief `Quaternion` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] source 연산에 사용할 원본 데이터
		 */
		explicit Quaternion(const DirectX::XMFLOAT4& source) noexcept requires std::same_as<TScalar, F32>;
		/**
		 * @brief `Quaternion` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] source 연산에 사용할 원본 데이터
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
		 * @brief 엑스축 성분을 반환합니다.
		 * @return X
		 */
		[[nodiscard]] TScalar GetX() const noexcept;

		/**
		 * @brief 엑스축 성분을 지정합니다.
		 * @param component 컴포넌트
		 */
		void SetX(TScalar component) noexcept;

		/**
		 * @brief 와이축 성분을 반환합니다.
		 * @return Y
		 */
		[[nodiscard]] TScalar GetY() const noexcept;

		/**
		 * @brief 와이축 성분을 지정합니다.
		 * @param component 컴포넌트
		 */
		void SetY(TScalar component) noexcept;

		/**
		 * @brief 제트축 성분을 반환합니다.
		 * @return Z
		 */
		[[nodiscard]] TScalar GetZ() const noexcept;

		/**
		 * @brief 제트축 성분을 지정합니다.
		 * @param component 컴포넌트
		 */
		void SetZ(TScalar component) noexcept;

		/**
		 * @brief W를 반환합니다.
		 * @return W
		 */
		[[nodiscard]] TScalar GetW() const noexcept;

		/**
		 * @brief W를 지정합니다.
		 * @param component 컴포넌트
		 */
		void SetW(TScalar component) noexcept;

		/**
		 * @brief `Quaternion`를 지정합니다.
		 * @param x X
		 * @param y Y
		 * @param z Z
		 * @param w W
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
		 * @return 정규화된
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
		 * @brief 시선 회전을 지정합니다.
		 * @param[in] view 뷰
		 */
		void SetLookRotation(const Vector3D<F32>& view) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 시선 회전을 지정합니다.
		 * @param[in] view 뷰
		 * @param[in] up 위쪽
		 */
		void SetLookRotation(const Vector3D<F32>& view, const Vector3D<F32>& up) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 또는 구성 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분이 유한한지 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 정규화된 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 정규화 여부
		 */
		[[nodiscard]] bool IsNormalized(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 */
		void Normalize() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 각도 축 형식으로 변환합니다.
		 * @param angleDegrees 각도 도 단위
		 * @param axis 축
		 */
		void ToAngleAxis(F32& angleDegrees, Vector3D<F32>& axis) const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 * @param[in] rotation 회전
		 * @return 정규화한 값
		 */
		[[nodiscard]] static Quaternion Normalize(const Quaternion& rotation) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 변환을 적용하지 않는 항등 값을 반환합니다.
		 * @return 항등
		 */
		[[nodiscard]] static Quaternion GetIdentity() noexcept;

		/**
		 * @brief 지정한 회전을 다이렉트엑스 수학 연산에 사용할 형식으로 불러옵니다.
		 * @param[in] quat 변환할 원본 회전 사원수
		 * @return 다이렉트엑스 수학 연산에 사용할 회전 사원수
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Quaternion& quat) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 지정한 다이렉트엑스 회전 사원수를 대상에 저장합니다.
		 * @param d 변환 결과를 저장할 회전 사원수
		 * @param s 저장할 다이렉트엑스 회전 사원수
		 */
		static void Store(Quaternion& d, DirectX::XMVECTOR s) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Quaternion& lhs,
			const Quaternion& rhs,
			F32 epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 입력 사이의 각도를 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력 사이의 각도
		 */
		[[nodiscard]] static F32 Angle(const Quaternion& a, const Quaternion& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 축과 각도로 회전을 구성합니다.
		 * @param angleDegrees 각도 도 단위
		 * @param axis 축
		 * @return 지정한 축과 각도로 표현한 회전
		 */
		[[nodiscard]] static Quaternion AngleAxis(F32 angleDegrees, Vector3D<F32> axis) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 오일러 각을 쿼터니언 회전으로 변환합니다.
		 * @param xDegrees 도 단위의 엑스축 각도
		 * @param yDegrees 도 단위의 와이축 각도
		 * @param zDegrees 도 단위의 제트축 각도
		 * @return 지정한 오일러 각으로 표현한 회전
		 */
		[[nodiscard]] static Quaternion Euler(F32 xDegrees, F32 yDegrees, F32 zDegrees) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 오일러 각을 쿼터니언 회전으로 변환합니다.
		 * @param[in] eulerDegrees 도 단위의 오일러 각
		 * @return 지정한 오일러 각으로 표현한 회전
		 */
		[[nodiscard]] static Quaternion Euler(const Vector3D<F32>& eulerDegrees) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 회전을 되돌리는 역회전을 계산합니다.
		 * @param[in] rotation 역회전을 구할 회전
		 * @return 지정한 회전을 되돌리는 사원수
		 */
		[[nodiscard]] static Quaternion Inverse(const Quaternion& rotation) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 입력 쿼터니언의 켤레를 계산합니다.
		 * @param[in] rotation 회전
		 * @return 입력 쿼터니언의 켤레
		 */
		[[nodiscard]] static Quaternion Conjugate(const Quaternion& rotation) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 입력의 내적을 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력의 내적
		 */
		[[nodiscard]] static F32 Dot(const Quaternion& a, const Quaternion& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		[[nodiscard]] static Quaternion Lerp(const Quaternion& a, const Quaternion& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 값을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 값
		 */
		[[nodiscard]] static Quaternion LerpUnclamped(const Quaternion& a, const Quaternion& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 방향 또는 회전 사이를 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 구면 보간한 값
		 */
		[[nodiscard]] static Quaternion Slerp(const Quaternion& a, const Quaternion& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 구면 보간한 값
		 */
		[[nodiscard]] static Quaternion SlerpUnclamped(const Quaternion& a, const Quaternion& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 시작 방향을 목표 방향으로 옮기는 회전을 구합니다.
		 * @param[in] fromDirection 시작 방향
		 * @param[in] toDirection 목표 방향
		 * @return 시작 방향을 목표 방향으로 옮기는 회전
		 */
		[[nodiscard]] static Quaternion FromToRotation(
			const Vector3D<F32>& fromDirection,
			const Vector3D<F32>& toDirection) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 전방과 위쪽 방향으로 회전을 구성합니다.
		 * @param[in] forward 전방
		 * @param[in] up 위쪽
		 * @return 지정한 전방과 위쪽 방향으로 구성한 회전
		 */
		[[nodiscard]] static Quaternion LookRotation(const Vector3D<F32>& forward, const Vector3D<F32>& up) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 최대 회전량 안에서 목표 회전에 접근합니다.
		 * @param[in] from 회전을 시작할 방향
		 * @param[in] to 접근할 목표 회전
		 * @param maxDegreesDelta 이번 계산에서 허용할 최대 회전각
		 * @return 지정한 최대 회전량으로 목표에 접근한 회전
		 */
		[[nodiscard]] static Quaternion RotateTowards(
			const Quaternion& from,
			const Quaternion& to,
			F32               maxDegreesDelta) noexcept requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT4, DirectX::XMFLOAT4> value;
	};

	extern template class Quaternion<I32>;
	extern template class Quaternion<F32>;
}
