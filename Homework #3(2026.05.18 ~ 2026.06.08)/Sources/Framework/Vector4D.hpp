/**
 * @file
 * @brief 4차원 벡터 연산을 제공하는 4차원 벡터 클래스를 선언합니다.
 */
#pragma once

#include <iostream>

#include <DirectXMath.h>

#include "MathF.hpp"

namespace TUK
{
	class Vector2D;
	class Vector3D;

	/**
	 * @class Vector4D
	 * @brief 네 성분 벡터의 연산을 제공합니다.
	 */
	class Vector4D : public DirectX::XMFLOAT4
	{
	public:
		Vector4D() noexcept;
		/**
		 * @brief 모든 성분을 동일한 값으로 채워 벡터를 초기화합니다.
		 * @param value 각 성분에 저장할 값
		 */
		explicit Vector4D(float value) noexcept;
		/**
		 * @brief 지정한 X, Y, Z, W 성분으로 벡터를 초기화합니다.
		 * @param newX X 성분 값
		 * @param newY Y 성분 값
		 * @param newZ Z 성분 값
		 * @param newW W 성분 값
		 */
		Vector4D(float newX, float newY, float newZ, float newW) noexcept;
		/**
		 * @brief 2차원 벡터와 Z, W 성분으로 4차원 벡터를 초기화합니다.
		 * @param[in] vector X, Y 성분을 복사할 2차원 벡터
		 * @param newZ Z 성분 값
		 * @param newW W 성분 값
		 */
		explicit Vector4D(const Vector2D& vector, float newZ = 0.0f, float newW = 0.0f) noexcept;
		/**
		 * @brief 3차원 벡터와 W 성분으로 4차원 벡터를 초기화합니다.
		 * @param[in] vector X, Y, Z 성분을 복사할 3차원 벡터
		 * @param newW W 성분 값
		 */
		explicit Vector4D(const Vector3D& vector, float newW = 0.0f) noexcept;

		Vector4D(const Vector4D& other) noexcept;
		Vector4D& operator=(const Vector4D& _other) noexcept;

		Vector4D(Vector4D&& other) noexcept;
		Vector4D& operator=(Vector4D&& _other) noexcept;

		[[nodiscard]] Vector4D operator+(const Vector4D& _other) const noexcept;
		[[nodiscard]] Vector4D operator-(const Vector4D& _other) const noexcept;

		Vector4D& operator+=(const Vector4D& _other) noexcept;
		Vector4D& operator-=(const Vector4D& _other) noexcept;

		[[nodiscard]] Vector4D operator*(float _scalar) const noexcept;
		[[nodiscard]] Vector4D operator/(float _scalar) const noexcept;

		Vector4D& operator*=(float _scalar) noexcept;
		Vector4D& operator/=(float _scalar) noexcept;

		[[nodiscard]] bool operator==(const Vector4D& other) const noexcept;
		[[nodiscard]] bool operator!=(const Vector4D& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Vector4D& other) const noexcept;

		[[nodiscard]] float& operator[](size_t index) noexcept;
		[[nodiscard]] float operator[](size_t index) const noexcept;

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
		[[nodiscard]] static Vector4D GetPositiveInfinity() noexcept;

		/**
		 * @brief 모든 성분이 음의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 음의 무한대가 지정된 벡터
		 */
		[[nodiscard]] static Vector4D GetNegativeInfinity() noexcept;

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
		 * @return 길이를 1로 정규화한 4차원 벡터
		 */
		[[nodiscard]] Vector4D GetNormalized() const noexcept;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 */
		void Normalize() noexcept;

		/**
		 * @brief 지정한 값으로 벡터의 각 성분을 설정합니다.
		 * @param newX X 성분에 저장할 값
		 * @param newY Y 성분에 저장할 값
		 * @param newZ Z 성분에 저장할 값
		 * @param newW W 성분에 저장할 값
		 */
		void Set(float newX, float newY, float newZ, float newW) noexcept;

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
		 * @brief 지정한 벡터를 DirectXMath SIMD 연산용 형식으로 불러옵니다.
		 * @param[in] vec 변환할 4차원 벡터
		 * @return DirectXMath SIMD 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Vector4D& vec) noexcept;

		/**
		 * @brief 지정한 DirectXMath SIMD 벡터의 네 성분을 대상 벡터에 저장합니다.
		 * @param[out] d 성분을 저장할 대상 벡터
		 * @param s 저장할 DirectXMath SIMD 벡터
		 */
		static void Store(Vector4D& d, DirectX::XMVECTOR s) noexcept;

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Vector4D& lhs,
			const Vector4D& rhs,
			float           epsilon = Mathf::Epsilon) noexcept;

		/**
		 * @brief 두 벡터의 각 성분 중 더 큰 값으로 새 벡터를 구성합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 큰 값인 벡터
		 */
		[[nodiscard]] static Vector4D Max(const Vector4D& a, const Vector4D& b) noexcept;

		/**
		 * @brief 두 벡터의 각 성분 중 더 작은 값으로 새 벡터를 구성합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 작은 값인 벡터
		 */
		[[nodiscard]] static Vector4D Min(const Vector4D& a, const Vector4D& b) noexcept;

		/**
		 * @brief 두 입력 사이의 각도를 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력 사이의 각도
		 */
		[[nodiscard]] static float Angle(const Vector4D& a, const Vector4D& b) noexcept;

		/**
		 * @brief 입력 값을 지정한 범위 안으로 제한합니다.
		 * @param[in] value 값
		 * @param[in] min 범위의 하한
		 * @param[in] max 범위의 상한
		 * @return 지정한 범위로 제한한 값
		 */
		[[nodiscard]] static Vector4D Clamp(const Vector4D& value, const Vector4D& min, const Vector4D& max) noexcept;

		/**
		 * @brief 벡터의 크기를 허용 범위로 제한합니다.
		 * @param[in] vector 벡터
		 * @param maxLength 최대 길이
		 * @return 최대 길이로 제한한 벡터
		 */
		[[nodiscard]] static Vector4D ClampMagnitude(const Vector4D& vector, float maxLength) noexcept;

		/**
		 * @brief 두 위치 사이의 유클리드 거리를 계산합니다.
		 * @param[in] a 거리를 잴 첫 번째 위치
		 * @param[in] b 거리를 잴 두 번째 위치
		 * @return 지정한 두 위치 사이의 유클리드 거리
		 */
		[[nodiscard]] static float Distance(const Vector4D& a, const Vector4D& b) noexcept;

		/**
		 * @brief 입력 벡터에 지정한 성분별 배율을 곱합니다.
		 * @param[in] vector 벡터
		 * @param[in] newScale 스케일
		 * @return 각 성분에 대응하는 배율을 곱한 벡터
		 */
		[[nodiscard]] static Vector4D Scale(const Vector4D& vector, const Vector4D& newScale) noexcept;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 * @param[in] value 값
		 * @return 정규화한 값
		 */
		[[nodiscard]] static Vector4D Normalize(const Vector4D& value) noexcept;

		/**
		 * @brief 두 벡터의 내적을 계산합니다.
		 * @param[in] a 내적을 계산할 첫 번째 벡터
		 * @param[in] b 내적을 계산할 두 번째 벡터
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		[[nodiscard]] static float Dot(const Vector4D& a, const Vector4D& b) noexcept;

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		[[nodiscard]] static Vector4D Lerp(const Vector4D& a, const Vector4D& b, float t) noexcept;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 값을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 값
		 */
		[[nodiscard]] static Vector4D LerpUnclamped(const Vector4D& a, const Vector4D& b, float t) noexcept;

		/**
		 * @brief 두 방향 또는 회전 사이를 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 구면 보간한 값
		 */
		[[nodiscard]] static Vector4D Slerp(const Vector4D& a, const Vector4D& b, float t) noexcept;

		/**
		 * @brief 보간 계수를 제한하지 않고 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 구면 보간한 값
		 */
		[[nodiscard]] static Vector4D SlerpUnclamped(const Vector4D& a, const Vector4D& b, float t) noexcept;

		/**
		 * @brief 입력 벡터를 지정한 방향에 투영합니다.
		 * @param[in] vector 벡터
		 * @param[in] onNormal 투영 대상의 법선
		 * @return 입력 벡터의 지정한 방향 성분
		 */
		[[nodiscard]] static Vector4D Project(const Vector4D& vector, const Vector4D& onNormal) noexcept;

		/**
		 * @brief 법선을 기준으로 입사 벡터를 반사합니다.
		 * @param[in] vector 벡터
		 * @param[in] normal 표면의 법선 벡터
		 * @return 법선을 기준으로 반사한 벡터
		 */
		[[nodiscard]] static Vector4D Reflect(const Vector4D& vector, const Vector4D& normal) noexcept;

		/**
		 * @brief 한 번에 이동할 수 있는 양을 제한해 목표 값에 접근합니다.
		 * @param[in] current 현재 값
		 * @param[in] target 대상
		 * @param maxDistanceDelta 최댓값 거리 변화량
		 * @return 지정한 최대 변화량으로 목표에 접근한 값
		 */
		[[nodiscard]] static Vector4D MoveTowards(
			const Vector4D& current,
			const Vector4D& target,
			float           maxDistanceDelta) noexcept;

		[[nodiscard]] operator Vector2D() const noexcept;

		[[nodiscard]] operator Vector3D() const noexcept;
	};
}
