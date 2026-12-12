#pragma once

#include "Math.hpp"

namespace TUK
{
	struct Vector2D;
	struct Vector3D;

	/**
	 * @struct Vector4D
	 * @brief 네 성분 벡터의 연산을 제공합니다.
	 */
	struct Vector4D : public DirectX::XMFLOAT4
	{
		Vector4D();
		/**
		 * @brief `Vector4D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param value 값
		 */
		Vector4D(float value);
		/**
		 * @brief `Vector4D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param newX X
		 * @param newY Y
		 * @param newZ Z
		 * @param newW W
		 */
		Vector4D(float newX, float newY, float newZ, float newW);
		/**
		 * @brief `Vector4D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 * @param newZ Z
		 * @param newW W
		 */
		Vector4D(const Vector2D& vector, float newZ = 0.0f, float newW = 0.0f);
		/**
		 * @brief `Vector4D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 * @param newW W
		 */
		Vector4D(const Vector3D& vector, float newW = 0.0f);

		Vector4D(const Vector4D& other);
		Vector4D& operator=(const Vector4D& _other);

		Vector4D(Vector4D&& other);
		Vector4D& operator=(Vector4D&& _other);

		Vector4D operator+(const Vector4D& _other) const;
		Vector4D operator-(const Vector4D& _other) const;

		Vector4D& operator+=(const Vector4D& _other);
		Vector4D& operator-=(const Vector4D& _other);

		Vector4D operator*(float _scalar) const;
		Vector4D operator/(float _scalar) const;

		Vector4D& operator*=(float _scalar);
		Vector4D& operator/=(float _scalar);

		bool operator==(const Vector4D& other) const;
		bool operator!=(const Vector4D& other) const;

		std::partial_ordering operator<=>(const Vector4D& other) const;

		float& operator[](size_t index);
		float operator[](size_t index) const;

		/**
		 * @brief 모든 성분이 0인 벡터를 반환합니다.
		 * @return 모든 성분이 0인 벡터
		 */
		static Vector4D GetZero();

		/**
		 * @brief 모든 성분이 1인 벡터를 반환합니다.
		 * @return 모든 성분이 1인 벡터
		 */
		static Vector4D GetOne();

		/**
		 * @brief 모든 성분이 양의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 양의 무한대가 지정된 벡터
		 */
		static Vector4D GetPositiveInfinity();

		/**
		 * @brief 모든 성분이 음의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 음의 무한대가 지정된 벡터
		 */
		static Vector4D GetNegativeInfinity();

		/**
		 * @brief 해당 벡터의 길이를 반환합니다.
		 * @return 해당 벡터의 유클리드 길이
		 */
		float GetMagnitude() const;

		/**
		 * @brief 해당 벡터의 길이 제곱을 반환합니다.
		 * @return 각 성분의 제곱을 더한 값
		 */
		float GetSqrMagnitude() const;

		/**
		 * @brief 방향은 유지하고 길이를 정규화한 값을 반환합니다.
		 * @return 정규화된
		 */
		Vector4D GetNormalized() const;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 */
		void Normalize();

		/**
		 * @brief 지정한 값으로 벡터의 각 성분을 설정합니다.
		 * @param newX X 성분에 저장할 값
		 * @param newY Y 성분에 저장할 값
		 * @param newZ Z 성분에 저장할 값
		 * @param newW W 성분에 저장할 값
		 */
		void Set(float newX, float newY, float newZ, float newW);

		/**
		 * @brief 입력 또는 구성 성분이 0인지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 영 판정 결과
		 */
		bool IsZero(float epsilon = Mathf::EPSILON) const;

		/**
		 * @brief 입력 또는 구성 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분이 유한한지 여부
		 */
		bool IsFinite() const;

		/**
		 * @brief 지정한 벡터를 다이렉트엑스 수학 연산에 사용할 형식으로 불러옵니다.
		 * @param[in] vec `vec`
		 * @return 다이렉트엑스 수학 연산에 사용할 벡터
		 */
		static Vector Load(const Vector4D& vec);

		/**
		 * @brief 지정한 다이렉트엑스 벡터의 성분을 대상 벡터에 저장합니다.
		 * @param d `d`
		 * @param s `s`
		 */
		static void Store(Vector4D& d, Vector s);

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		static bool IsApproximately(const Vector4D& lhs, const Vector4D& rhs, float epsilon = Mathf::EPSILON);

		/**
		 * @brief 성분별로 비교할 두 번째 벡터
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 큰 값인 벡터
		 */
		static Vector4D Max(const Vector4D& a, const Vector4D& b);

		/**
		 * @brief 성분별로 비교할 두 번째 벡터
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 작은 값인 벡터
		 */
		static Vector4D Min(const Vector4D& a, const Vector4D& b);

		/**
		 * @brief 두 입력 사이의 각도를 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력 사이의 각도
		 */
		static float Angle(const Vector4D& a, const Vector4D& b);

		/**
		 * @brief 입력 값을 지정한 범위 안으로 제한합니다.
		 * @param[in] value 값
		 * @param[in] min 범위의 하한
		 * @param[in] max 범위의 상한
		 * @return 지정한 범위로 제한한 값
		 */
		static Vector4D Clamp(const Vector4D& value, const Vector4D& min, const Vector4D& max);

		/**
		 * @brief 벡터의 크기를 허용 범위로 제한합니다.
		 * @param[in] vector 벡터
		 * @param maxLength 최대 길이
		 * @return 최대 길이로 제한한 벡터
		 */
		static Vector4D ClampMagnitude(const Vector4D& vector, float maxLength);

		/**
		 * @brief 거리를 잴 두 번째 위치
		 * @param[in] a 거리를 잴 첫 번째 위치
		 * @param[in] b 거리를 잴 두 번째 위치
		 * @return 지정한 두 위치 사이의 유클리드 거리
		 */
		static float Distance(const Vector4D& a, const Vector4D& b);

		/**
		 * @brief 입력 벡터에 지정한 성분별 배율을 곱합니다.
		 * @param[in] vector 벡터
		 * @param[in] newScale 스케일
		 * @return 각 성분에 대응하는 배율을 곱한 벡터
		 */
		static Vector4D Scale(const Vector4D& vector, const Vector4D& newScale);

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 * @param[in] value 값
		 * @return 정규화한 값
		 */
		static Vector4D Normalize(const Vector4D& value);

		/**
		 * @brief 내적을 계산할 두 번째 벡터
		 * @param[in] a 내적을 계산할 첫 번째 벡터
		 * @param[in] b 내적을 계산할 두 번째 벡터
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		static float Dot(const Vector4D& a, const Vector4D& b);

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		static Vector4D Lerp(const Vector4D& a, const Vector4D& b, float t);

		/**
		 * @brief 보간 계수를 제한하지 않고 두 값을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 값
		 */
		static Vector4D LerpUnclamped(const Vector4D& a, const Vector4D& b, float t);

		/**
		 * @brief 두 방향 또는 회전 사이를 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 구면 보간한 값
		 */
		static Vector4D Slerp(const Vector4D& a, const Vector4D& b, float t);

		/**
		 * @brief 보간 계수를 제한하지 않고 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 구면 보간한 값
		 */
		static Vector4D SlerpUnclamped(const Vector4D& a, const Vector4D& b, float t);

		/**
		 * @brief 입력 벡터를 지정한 방향에 투영합니다.
		 * @param[in] vector 벡터
		 * @param[in] onNormal 투영 대상의 법선
		 * @return 입력 벡터의 지정한 방향 성분
		 */
		static Vector4D Project(const Vector4D& vector, const Vector4D& onNormal);

		/**
		 * @brief 법선을 기준으로 입사 벡터를 반사합니다.
		 * @param[in] vector 벡터
		 * @param[in] normal 표면의 법선 벡터
		 * @return 법선을 기준으로 반사한 벡터
		 */
		static Vector4D Reflect(const Vector4D& vector, const Vector4D& normal);

		/**
		 * @brief 한 번에 이동할 수 있는 양을 제한해 목표 값에 접근합니다.
		 * @param[in] current 현재 값
		 * @param[in] target 대상
		 * @param maxDistanceDelta 최댓값 거리 변화량
		 * @return 지정한 최대 변화량으로 목표에 접근한 값
		 */
		static Vector4D MoveTowards(const Vector4D& current, const Vector4D& target, float maxDistanceDelta);

		operator Vector2D() const;

		operator Vector3D() const;
	};
}
