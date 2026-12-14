/**
 * @file
 * @brief 3차원 회전을 표현하고 보간·합성하는 사원수 클래스를 선언합니다.
 */
#pragma once

#include <iostream>

#include <DirectXMath.h>

#include "MathF.hpp"

namespace TUK
{
	class Vector3D;

	/**
	 * @class Quaternion
	 * @brief 회전을 저장하고 합성하는 쿼터니언 연산을 제공합니다.
	 */
	class Quaternion : public DirectX::XMFLOAT4
	{
	public:
		Quaternion() noexcept;
		/**
		 * @brief 모든 성분을 동일한 값으로 채워 사원수를 초기화합니다.
		 * @param value 각 성분에 저장할 값
		 */
		explicit Quaternion(float value) noexcept;
		/**
		 * @brief 지정한 X, Y, Z, W 성분으로 사원수를 초기화합니다.
		 * @param newX X 성분 값
		 * @param newY Y 성분 값
		 * @param newZ Z 성분 값
		 * @param newW W 성분 값
		 */
		Quaternion(float newX, float newY, float newZ, float newW) noexcept;

		Quaternion(const Quaternion& other) noexcept;
		Quaternion& operator=(const Quaternion& other) noexcept;

		Quaternion(Quaternion&& other) noexcept;
		Quaternion& operator=(Quaternion&& other) noexcept;

		[[nodiscard]] Quaternion operator+(const Quaternion& _other) const noexcept;
		[[nodiscard]] Quaternion operator-(const Quaternion& _other) const noexcept;

		[[nodiscard]] Quaternion& operator+=(const Quaternion& _other) noexcept;
		[[nodiscard]] Quaternion& operator-=(const Quaternion& _other) noexcept;

		[[nodiscard]] Quaternion operator*(float _scalar) const noexcept;
		[[nodiscard]] Quaternion operator/(float _scalar) const noexcept;

		[[nodiscard]] Quaternion operator*(const Quaternion& _other) const noexcept;
		[[nodiscard]] Vector3D operator*(const Vector3D& vector) const noexcept;

		[[nodiscard]] Quaternion& operator*=(float _scalar) noexcept;
		[[nodiscard]] Quaternion& operator/=(float _scalar) noexcept;

		[[nodiscard]] Quaternion& operator*=(const Quaternion& _other) noexcept;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 */
		void Normalize() noexcept;

		/**
		 * @brief 사원수의 네 성분을 지정한 값으로 설정합니다.
		 * @param newX X 성분 값
		 * @param newY Y 성분 값
		 * @param newZ Z 성분 값
		 * @param newW W 성분 값
		 */
		void Set(float newX, float newY, float newZ, float newW) noexcept;

		/**
		 * @brief 지정한 오일러 각으로 해당 회전을 설정합니다.
		 * @param[in] eulerDegrees 도 단위의 오일러 각
		 */
		void SetEulerAngles(const Vector3D& eulerDegrees) noexcept;

		[[nodiscard]] bool operator==(const Quaternion& other) const noexcept;
		[[nodiscard]] bool operator!=(const Quaternion& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Quaternion& other) const noexcept;

		[[nodiscard]] float& operator[](size_t index) noexcept;
		[[nodiscard]] float operator[](size_t index) const noexcept;

		/**
		 * @brief 해당 회전을 오일러 각으로 반환합니다.
		 * @return 각 축의 회전을 도 단위로 표현한 벡터
		 */
		[[nodiscard]] Vector3D GetEulerAngles() const noexcept;

		/**
		 * @brief 해당 쿼터니언의 크기를 계산합니다.
		 * @return 해당 쿼터니언의 크기
		 */
		[[nodiscard]] float GetMagnitude() const noexcept;

		/**
		 * @brief 해당 쿼터니언의 크기의 제곱을 계산합니다.
		 * @return 해당 쿼터니언의 크기의 제곱
		 */
		[[nodiscard]] float GetSqrMagnitude() const noexcept;

		/**
		 * @brief 방향은 유지하고 크기를 1로 정규화한 사원수를 반환합니다.
		 * @return 크기가 1로 정규화된 사원수
		 */
		[[nodiscard]] Quaternion GetNormalized() const noexcept;

		/**
		 * @brief 회전을 회전 축과 도 단위 회전 각도로 분해해 출력 인자에 저장합니다.
		 * @param[out] newAngleDegrees 회전 각도(도 단위)
		 * @param[out] newAxis 단위 회전 축 벡터
		 */
		void ToAngleAxis(float& newAngleDegrees, Vector3D& newAxis) const noexcept;

		/**
		 * @brief 정규화된 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 정규화 여부
		 */
		[[nodiscard]] bool IsNormalized(float epsilon = Mathf::Epsilon) const noexcept;

		/**
		 * @brief 입력 또는 구성 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분이 유한한지 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 지정한 시작 방향에서 목표 방향으로 향하는 회전을 설정합니다.
		 * @param[in] newFrom 시작 방향 벡터
		 * @param[in] newTo 목표 방향 벡터
		 */
		void SetFromToRotation(const Vector3D& newFrom, const Vector3D& newTo) noexcept;

		/**
		 * @brief 시선 회전을 지정합니다.
		 * @param[in] view 바라볼 전방 방향 벡터
		 */
		void SetLookRotation(const Vector3D& view) noexcept;

		/**
		 * @brief 시선 회전을 지정합니다.
		 * @param[in] view 바라볼 전방 방향 벡터
		 * @param[in] newUp 기준이 될 위쪽 방향 벡터
		 */
		void SetLookRotation(const Vector3D& view, const Vector3D& newUp) noexcept;

		/**
		 * @brief 회전을 적용하지 않는 항등 사원수를 반환합니다.
		 * @return 항등 사원수
		 */
		[[nodiscard]] static Quaternion GetIdentity() noexcept;

		/**
		 * @brief 지정한 사원수를 DirectXMath SIMD 연산용 형식으로 불러옵니다.
		 * @param[in] quat 변환할 사원수
		 * @return DirectXMath SIMD 회전 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Quaternion& quat) noexcept;

		/**
		 * @brief DirectXMath SIMD 회전 벡터를 대상 사원수에 저장합니다.
		 * @param[out] newD 성분을 저장할 대상 사원수
		 * @param s 저장할 DirectXMath SIMD 벡터
		 */
		static void Store(Quaternion& newD, DirectX::XMVECTOR s) noexcept;

		/**
		 * @brief 두 입력 사이의 각도를 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력 사이의 각도
		 */
		[[nodiscard]] static float Angle(const Quaternion& a, const Quaternion& b) noexcept;

		/**
		 * @brief 지정한 축과 각도로 회전을 구성합니다.
		 * @param newAngleDegrees 각도 도 단위
		 * @param newAxis 회전 축 벡터
		 * @return 지정한 축과 각도로 표현한 회전
		 */
		[[nodiscard]] static Quaternion AngleAxis(float newAngleDegrees, Vector3D newAxis) noexcept;

		/**
		 * @brief 오일러 각을 쿼터니언 회전으로 변환합니다.
		 * @param xDegrees 도 단위의 X축 회전 각도
		 * @param yDegrees 도 단위의 Y축 회전 각도
		 * @param zDegrees 도 단위의 Z축 회전 각도
		 * @return 지정한 오일러 각으로 표현한 회전
		 */
		[[nodiscard]] static Quaternion Euler(float xDegrees, float yDegrees, float zDegrees) noexcept;

		/**
		 * @brief 오일러 각을 쿼터니언 회전으로 변환합니다.
		 * @param[in] eulerDegrees 도 단위의 오일러 각
		 * @return 지정한 오일러 각으로 표현한 회전
		 */
		[[nodiscard]] static Quaternion Euler(const Vector3D& eulerDegrees) noexcept;

		/**
		 * @brief 지정한 회전을 되돌리는 역회전을 계산합니다.
		 * @param[in] rotation 회전
		 * @return 지정한 회전을 되돌리는 사원수
		 */
		[[nodiscard]] static Quaternion Inverse(const Quaternion& rotation) noexcept;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 * @param[in] rotation 회전
		 * @return 정규화한 값
		 */
		[[nodiscard]] static Quaternion Normalize(const Quaternion& rotation) noexcept;

		/**
		 * @brief 입력 쿼터니언의 켤레를 계산합니다.
		 * @param[in] rotation 회전
		 * @return 입력 쿼터니언의 켤레
		 */
		[[nodiscard]] static Quaternion Conjugate(const Quaternion& rotation) noexcept;

		/**
		 * @brief 두 입력의 내적을 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력의 내적
		 */
		[[nodiscard]] static float Dot(const Quaternion& a, const Quaternion& b) noexcept;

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
			float             epsilon = Mathf::Epsilon) noexcept;

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param newT 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		[[nodiscard]] static Quaternion Lerp(const Quaternion& a, const Quaternion& b, float newT) noexcept;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 값을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param newT 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 값
		 */
		[[nodiscard]] static Quaternion LerpUnclamped(const Quaternion& a, const Quaternion& b, float newT) noexcept;

		/**
		 * @brief 두 방향 또는 회전 사이를 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param newT 보간 계수
		 * @return 두 입력을 구면 보간한 값
		 */
		[[nodiscard]] static Quaternion Slerp(const Quaternion& a, const Quaternion& b, float newT) noexcept;

		/**
		 * @brief 보간 계수를 제한하지 않고 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param newT 보간 계수
		 * @return 보간 계수를 제한하지 않고 구면 보간한 값
		 */
		[[nodiscard]] static Quaternion SlerpUnclamped(const Quaternion& a, const Quaternion& b, float newT) noexcept;

		/**
		 * @brief 시작 방향을 목표 방향으로 옮기는 회전을 구합니다.
		 * @param[in] fromDirection 시작 방향
		 * @param[in] toDirection 목표 방향
		 * @return 시작 방향을 목표 방향으로 옮기는 회전
		 */
		[[nodiscard]] static Quaternion FromToRotation(
			const Vector3D& fromDirection,
			const Vector3D& toDirection) noexcept;

		/**
		 * @brief 지정한 전방과 위쪽 방향으로 회전을 구성합니다.
		 * @param[in] newForward 전방
		 * @param[in] newUp 위쪽
		 * @return 지정한 전방과 위쪽 방향으로 구성한 회전
		 */
		[[nodiscard]] static Quaternion LookRotation(const Vector3D& newForward, const Vector3D& newUp) noexcept;

		/**
		 * @brief 지정한 최대 회전량 안에서 목표 회전에 접근합니다.
		 * @param[in] newFrom 시작 회전
		 * @param[in] newTo 목표 회전
		 * @param maxDegreesDelta 허용되는 최대 회전 변화량(도 단위)
		 * @return 지정한 최대 회전량으로 목표에 접근한 회전
		 */
		[[nodiscard]] static Quaternion RotateTowards(
			const Quaternion& newFrom,
			const Quaternion& newTo,
			float             maxDegreesDelta) noexcept;
	};
}
