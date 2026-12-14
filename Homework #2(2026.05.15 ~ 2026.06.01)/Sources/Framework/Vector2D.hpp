/**
 * @file
 * @brief 2차원 벡터 연산을 제공하는 2차원 벡터 클래스를 선언합니다.
 */
#pragma once

#include <iostream>

#include <DirectXMath.h>

#include "MathF.hpp"

namespace TUK
{
	class Vector3D;
	class Vector4D;

	/**
	 * @class Vector2D
	 * @brief 두 성분 벡터의 연산을 제공합니다.
	 */
	class Vector2D : public DirectX::XMFLOAT2
	{
	public:
		Vector2D() noexcept;
		/**
		 * @brief 모든 성분을 동일한 값으로 채워 벡터를 초기화합니다.
		 * @param value 각 성분에 저장할 값
		 */
		explicit Vector2D(float value) noexcept;
		/**
		 * @brief 지정한 X, Y 성분으로 벡터를 초기화합니다.
		 * @param newX X 성분 값
		 * @param newY Y 성분 값
		 */
		Vector2D(float newX, float newY) noexcept;
		/**
		 * @brief 3차원 벡터의 X, Y 성분으로 벡터를 초기화합니다.
		 * @param[in] vector 복사에 사용할 3차원 벡터
		 */
		explicit Vector2D(const Vector3D& vector) noexcept;
		/**
		 * @brief 4차원 벡터의 X, Y 성분으로 벡터를 초기화합니다.
		 * @param[in] vector 복사에 사용할 4차원 벡터
		 */
		explicit Vector2D(const Vector4D& vector) noexcept;

		Vector2D(Vector2D&& other) noexcept;
		Vector2D& operator=(Vector2D&& _other) noexcept;

		Vector2D(const Vector2D& other) noexcept;
		Vector2D& operator=(const Vector2D& _other) noexcept;

		[[nodiscard]] Vector2D operator+(const Vector2D& _other) const noexcept;
		[[nodiscard]] Vector2D operator-(const Vector2D& _other) const noexcept;

		Vector2D& operator+=(const Vector2D& _other) noexcept;
		Vector2D& operator-=(const Vector2D& _other) noexcept;

		[[nodiscard]] Vector2D operator*(float _scalar) const noexcept;
		[[nodiscard]] Vector2D operator/(float _scalar) const noexcept;

		Vector2D& operator*=(float _scalar) noexcept;
		Vector2D& operator/=(float _scalar) noexcept;

		[[nodiscard]] bool operator==(const Vector2D& other) const noexcept;
		[[nodiscard]] bool operator!=(const Vector2D& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Vector2D& other) const noexcept;

		[[nodiscard]] float& operator[](size_t index) noexcept;
		[[nodiscard]] float operator[](size_t index) const noexcept;

		/**
		 * @brief 해당 벡터의 길이를 반환합니다.
		 * @return 해당 벡터의 유클리드 길이
		 */
		[[nodiscard]] float GetMagnitude() const noexcept;

		/**
		 * @brief 해당 벡터의 길이 제곱을 반환합니다.
		 * @return 각 성분의 제곱을 더한 값
		 */
		[[nodiscard]] float GetSqrMagnitude() const noexcept;

		/**
		 * @brief 방향은 유지하고 길이를 1로 정규화한 벡터를 반환합니다.
		 * @return 길이를 1로 정규화한 2차원 벡터
		 */
		[[nodiscard]] Vector2D GetNormalized() const noexcept;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 */
		void Normalize() noexcept;

		/**
		 * @brief 지정한 값으로 벡터의 각 성분을 설정합니다.
		 * @param newX X 성분에 저장할 값
		 * @param newY Y 성분에 저장할 값
		 */
		void Set(float newX, float newY) noexcept;

		/**
		 * @brief 입력 또는 구성 성분이 0인지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 영 판정 결과
		 */
		[[nodiscard]] bool IsZero(float epsilon = Mathf::Epsilon) const noexcept;

		/**
		 * @brief 입력 또는 구성 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분이 유한한지 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 모든 성분이 0인 벡터를 반환합니다.
		 * @return 모든 성분이 0인 벡터
		 */
		[[nodiscard]] static Vector2D GetZero() noexcept;

		/**
		 * @brief 모든 성분이 1인 벡터를 반환합니다.
		 * @return 모든 성분이 1인 벡터
		 */
		[[nodiscard]] static Vector2D GetOne() noexcept;

		/**
		 * @brief 위쪽 단위 방향 벡터를 반환합니다.
		 * @return 위쪽 단위 방향 벡터
		 */
		[[nodiscard]] static Vector2D GetUp() noexcept;

		/**
		 * @brief 아래쪽 단위 방향 벡터를 반환합니다.
		 * @return 아래쪽 단위 방향 벡터
		 */
		[[nodiscard]] static Vector2D GetDown() noexcept;

		/**
		 * @brief 왼쪽 단위 방향 벡터를 반환합니다.
		 * @return 왼쪽 단위 방향 벡터
		 */
		[[nodiscard]] static Vector2D GetLeft() noexcept;

		/**
		 * @brief 오른쪽 단위 방향 벡터를 반환합니다.
		 * @return 오른쪽 단위 방향 벡터
		 */
		[[nodiscard]] static Vector2D GetRight() noexcept;

		/**
		 * @brief 모든 성분이 양의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 양의 무한대가 지정된 벡터
		 */
		[[nodiscard]] static Vector2D GetPositiveInfinity() noexcept;

		/**
		 * @brief 모든 성분이 음의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 음의 무한대가 지정된 벡터
		 */
		[[nodiscard]] static Vector2D GetNegativeInfinity() noexcept;

		/**
		 * @brief 지정한 벡터를 DirectXMath SIMD 연산용 형식으로 불러옵니다.
		 * @param[in] vec 변환할 2차원 벡터
		 * @return DirectXMath SIMD 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Vector2D& vec) noexcept;

		/**
		 * @brief 지정한 DirectXMath SIMD 벡터의 X, Y 성분을 대상 벡터에 저장합니다.
		 * @param[out] d 성분을 저장할 대상 벡터
		 * @param s 저장할 DirectXMath SIMD 벡터
		 */
		static void Store(Vector2D& d, DirectX::XMVECTOR s) noexcept;

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Vector2D& lhs,
			const Vector2D& rhs,
			float           epsilon = Mathf::Epsilon) noexcept;

		/**
		 * @brief 두 벡터의 각 성분 중 더 큰 값으로 새 벡터를 구성합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 큰 값인 벡터
		 */
		[[nodiscard]] static Vector2D Max(const Vector2D& a, const Vector2D& b) noexcept;

		/**
		 * @brief 두 벡터의 각 성분 중 더 작은 값으로 새 벡터를 구성합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 작은 값인 벡터
		 */
		[[nodiscard]] static Vector2D Min(const Vector2D& a, const Vector2D& b) noexcept;

		/**
		 * @brief 두 입력 사이의 각도를 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력 사이의 각도
		 */
		[[nodiscard]] static float Angle(const Vector2D& a, const Vector2D& b) noexcept;

		/**
		 * @brief 지정한 시작 방향에서 목표 방향까지 부호 있는 각도를 구합니다.
		 * @param[in] newFrom 기준이 되는 시작 방향 벡터
		 * @param[in] newTo 각도를 측정할 목표 방향 벡터
		 * @return 기준 방향에 따른 부호가 있는 각도
		 */
		[[nodiscard]] static float SignedAngle(const Vector2D& newFrom, const Vector2D& newTo) noexcept;

		/**
		 * @brief 입력 값을 지정한 범위 안으로 제한합니다.
		 * @param[in] value 값
		 * @param[in] min 범위의 하한
		 * @param[in] max 범위의 상한
		 * @return 지정한 범위로 제한한 값
		 */
		[[nodiscard]] static Vector2D Clamp(const Vector2D& value, const Vector2D& min, const Vector2D& max) noexcept;

		/**
		 * @brief 벡터의 크기를 허용 범위로 제한합니다.
		 * @param[in] vector 벡터
		 * @param maxLength 최대 길이
		 * @return 최대 길이로 제한한 벡터
		 */
		[[nodiscard]] static Vector2D ClampMagnitude(const Vector2D& vector, float maxLength) noexcept;

		/**
		 * @brief 두 위치 사이의 유클리드 거리를 계산합니다.
		 * @param[in] a 거리를 잴 첫 번째 위치
		 * @param[in] b 거리를 잴 두 번째 위치
		 * @return 지정한 두 위치 사이의 유클리드 거리
		 */
		[[nodiscard]] static float Distance(const Vector2D& a, const Vector2D& b) noexcept;

		/**
		 * @brief 입력 벡터에 지정한 성분별 배율을 곱합니다.
		 * @param[in] vector 벡터
		 * @param[in] scale 스케일
		 * @return 각 성분에 대응하는 배율을 곱한 벡터
		 */
		[[nodiscard]] static Vector2D Scale(const Vector2D& vector, const Vector2D& scale) noexcept;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 * @param[in] value 값
		 * @return 정규화한 값
		 */
		[[nodiscard]] static Vector2D Normalize(const Vector2D& value) noexcept;

		/**
		 * @brief 지정한 벡터를 반시계 방향으로 90도 회전한 수직 벡터를 반환합니다.
		 * @param[in] vector 기준이 되는 2차원 벡터
		 * @return 지정한 벡터에 수직인 벡터
		 */
		[[nodiscard]] static Vector2D Perpendicular(const Vector2D& vector) noexcept;

		/**
		 * @brief 두 벡터의 내적을 계산합니다.
		 * @param[in] a 내적을 계산할 첫 번째 벡터
		 * @param[in] b 내적을 계산할 두 번째 벡터
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		[[nodiscard]] static float Dot(const Vector2D& a, const Vector2D& b) noexcept;

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		[[nodiscard]] static Vector2D Lerp(const Vector2D& a, const Vector2D& b, float t) noexcept;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 값을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 값
		 */
		[[nodiscard]] static Vector2D LerpUnclamped(const Vector2D& a, const Vector2D& b, float t) noexcept;

		/**
		 * @brief 두 방향 또는 회전 사이를 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 구면 보간한 값
		 */
		[[nodiscard]] static Vector2D Slerp(const Vector2D& a, const Vector2D& b, float t) noexcept;

		/**
		 * @brief 보간 계수를 제한하지 않고 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 구면 보간한 값
		 */
		[[nodiscard]] static Vector2D SlerpUnclamped(const Vector2D& a, const Vector2D& b, float t) noexcept;

		/**
		 * @brief 두 입력의 외적을 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력의 외적
		 */
		[[nodiscard]] static Vector2D Cross(const Vector2D& a, const Vector2D& b) noexcept;

		/**
		 * @brief 법선을 기준으로 입사 벡터를 반사합니다.
		 * @param[in] vector 벡터
		 * @param[in] normal 표면의 법선 벡터
		 * @return 법선을 기준으로 반사한 벡터
		 */
		[[nodiscard]] static Vector2D Reflect(const Vector2D& vector, const Vector2D& normal) noexcept;

		/**
		 * @brief 한 번에 이동할 수 있는 양을 제한해 목표 값에 접근합니다.
		 * @param[in] current 현재 값
		 * @param[in] newTarget 대상
		 * @param maxDistanceDelta 최댓값 거리 변화량
		 * @return 지정한 최대 변화량으로 목표에 접근한 값
		 */
		[[nodiscard]] static Vector2D MoveTowards(
			const Vector2D& current,
			const Vector2D& newTarget,
			float           maxDistanceDelta) noexcept;

		/**
		 * @brief 현재 값이 목표에 부드럽게 접근하도록 벡터와 보간 속도를 갱신합니다.
		 * @param[in] current 현재 값
		 * @param[in] newTarget 대상
		 * @param[in,out] currentVelocity 현재 속도 벡터
		 * @param smoothTime 보간 시간
		 * @param maxSpeed 최댓값 속도
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 * @return 이번 보간 단계가 끝난 뒤의 벡터
		 */
		[[nodiscard]] static Vector2D SmoothDamp(
			const Vector2D& current,
			const Vector2D& newTarget,
			Vector2D&       currentVelocity,
			float           smoothTime,
			float           maxSpeed,
			float           deltaTime) noexcept;

		[[nodiscard]] operator Vector3D() const noexcept;

		[[nodiscard]] operator Vector4D() const noexcept;
	};
}
