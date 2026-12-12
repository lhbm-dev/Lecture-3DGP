#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class Vector3D;

	template <Scalarable TScalar>
	class Vector4D;

	/**
	 * @class Vector2D
	 * @brief 두 성분 값의 산술과 길이·방향 연산을 제공합니다.
	 */
	template <Scalarable TScalar>
	class Vector2D
	{
	public:
		Vector2D() noexcept;
		/**
		 * @brief `Vector2D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param scalar 스칼라
		 */
		explicit Vector2D(TScalar scalar) noexcept;
		/**
		 * @brief `Vector2D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param x X
		 * @param y Y
		 */
		Vector2D(TScalar x, TScalar y) noexcept;
		/**
		 * @brief `Vector2D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 */
		explicit Vector2D(const Vector3D<TScalar>& vector) noexcept;
		/**
		 * @brief `Vector2D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] vector 벡터
		 */
		explicit Vector2D(const Vector4D<TScalar>& vector) noexcept;
		/**
		 * @brief `Vector2D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param vector 벡터
		 */
		explicit Vector2D(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;
		/**
		 * @brief `Vector2D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] source 연산에 사용할 원본 데이터
		 */
		explicit Vector2D(const DirectX::XMFLOAT2& source) noexcept requires std::same_as<TScalar, F32>;
		/**
		 * @brief `Vector2D` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] source 연산에 사용할 원본 데이터
		 */
		explicit Vector2D(const DirectX::XMINT2& source) noexcept requires std::same_as<TScalar, I32>;

		Vector2D(const Vector2D& other) noexcept = default;
		Vector2D& operator=(const Vector2D& other) noexcept = default;

		Vector2D(Vector2D&& other) noexcept = default;
		Vector2D& operator=(Vector2D&& other) noexcept = default;

		[[nodiscard]] operator Vector3D<TScalar>() const noexcept;

		[[nodiscard]] operator Vector4D<TScalar>() const noexcept;

		[[nodiscard]] operator DirectX::XMVECTOR() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMFLOAT2() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMINT2() const noexcept requires std::same_as<TScalar, I32>;

		[[nodiscard]] TScalar& operator[](USize index) noexcept;
		[[nodiscard]] TScalar operator[](USize index) const noexcept;

		[[nodiscard]] Vector2D operator+() const noexcept;
		[[nodiscard]] Vector2D operator-() const noexcept;

		[[nodiscard]] Vector2D operator+(const Vector2D& other) const noexcept;
		[[nodiscard]] Vector2D operator-(const Vector2D& other) const noexcept;

		Vector2D& operator+=(const Vector2D& other) noexcept;
		Vector2D& operator-=(const Vector2D& other) noexcept;

		[[nodiscard]] Vector2D operator*(TScalar scalar) const noexcept;
		[[nodiscard]] Vector2D operator/(TScalar scalar) const noexcept;

		Vector2D& operator*=(TScalar scalar) noexcept;
		Vector2D& operator/=(TScalar scalar) noexcept;

		[[nodiscard]] bool operator==(const Vector2D& other) const noexcept;
		[[nodiscard]] bool operator!=(const Vector2D& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Vector2D& other) const noexcept;

		/**
		 * @brief 엑스축 성분을 반환합니다.
		 * @return X
		 */
		[[nodiscard]] TScalar GetX() const noexcept;

		/**
		 * @brief 엑스축 성분을 지정합니다.
		 * @param x X
		 */
		void SetX(TScalar x) noexcept;

		/**
		 * @brief 와이축 성분을 반환합니다.
		 * @return Y
		 */
		[[nodiscard]] TScalar GetY() const noexcept;

		/**
		 * @brief 와이축 성분을 지정합니다.
		 * @param y Y
		 */
		void SetY(TScalar y) noexcept;

		/**
		 * @brief 지정한 값으로 벡터의 각 성분을 설정합니다.
		 * @param x X 성분에 저장할 값
		 * @param y Y 성분에 저장할 값
		 */
		void Set(TScalar x, TScalar y) noexcept;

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
		 * @return 정규화된
		 */
		[[nodiscard]] Vector2D GetNormalized() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 또는 구성 성분이 0인지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 영 판정 결과
		 */
		[[nodiscard]] bool IsZero(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 입력 또는 구성 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분이 유한한지 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 */
		void Normalize() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 내적을 계산할 두 번째 벡터
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		[[nodiscard]] F32 Dot(const Vector2D& other) const noexcept requires std::same_as<TScalar, F32>;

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
		 * @brief 위쪽을 반환합니다.
		 * @return 위쪽
		 */
		[[nodiscard]] static Vector2D GetUp() noexcept;

		/**
		 * @brief 아래쪽을 반환합니다.
		 * @return 아래쪽
		 */
		[[nodiscard]] static Vector2D GetDown() noexcept;

		/**
		 * @brief 왼쪽을 반환합니다.
		 * @return 왼쪽
		 */
		[[nodiscard]] static Vector2D GetLeft() noexcept;

		/**
		 * @brief 오른쪽을 반환합니다.
		 * @return 오른쪽
		 */
		[[nodiscard]] static Vector2D GetRight() noexcept;

		/**
		 * @brief 모든 성분이 양의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 양의 무한대가 지정된 벡터
		 */
		[[nodiscard]] static Vector2D GetPositiveInfinity() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 모든 성분이 음의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 음의 무한대가 지정된 벡터
		 */
		[[nodiscard]] static Vector2D GetNegativeInfinity() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 벡터를 다이렉트엑스 수학 연산에 사용할 형식으로 불러옵니다.
		 * @param[in] vec 변환할 원본 벡터
		 * @return 다이렉트엑스 수학 연산에 사용할 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Vector2D& vec) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 다이렉트엑스 벡터의 성분을 대상 벡터에 저장합니다.
		 * @param d 변환한 성분을 저장할 벡터
		 * @param s 변환할 다이렉트엑스 벡터
		 */
		static void Store(Vector2D& d, DirectX::XMVECTOR s) noexcept requires std::same_as<TScalar, F32>;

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
			F32             epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 성분별로 비교할 두 번째 벡터
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 큰 값인 벡터
		 */
		[[nodiscard]] static Vector2D Max(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 성분별로 비교할 두 번째 벡터
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 작은 값인 벡터
		 */
		[[nodiscard]] static Vector2D Min(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 값을 지정한 범위 안으로 제한합니다.
		 * @param[in] value 값
		 * @param[in] min 범위의 하한
		 * @param[in] max 범위의 상한
		 * @return 지정한 범위로 제한한 값
		 */
		[[nodiscard]] static Vector2D Clamp(const Vector2D& value, const Vector2D& min, const Vector2D& max) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 벡터의 크기를 허용 범위로 제한합니다.
		 * @param[in] vector 벡터
		 * @param maxLength 최대 길이
		 * @return 최대 길이로 제한한 벡터
		 */
		[[nodiscard]] static Vector2D ClampMagnitude(const Vector2D& vector, F32 maxLength) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터에 지정한 성분별 배율을 곱합니다.
		 * @param[in] vector 크기를 바꿀 벡터
		 * @param[in] scale 입력 벡터의 각 성분에 곱할 배율
		 * @return 각 성분에 대응하는 배율을 곱한 벡터
		 */
		[[nodiscard]] static Vector2D Scale(const Vector2D& vector, const Vector2D& scale) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 방향을 유지하면서 크기를 정규화합니다.
		 * @param[in] value 값
		 * @return 정규화한 값
		 */
		[[nodiscard]] static Vector2D Normalize(const Vector2D& value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 내적을 계산할 두 번째 벡터
		 * @param[in] a 내적을 계산할 첫 번째 벡터
		 * @param[in] b 내적을 계산할 두 번째 벡터
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		[[nodiscard]] static F32 Dot(const Vector2D& a, const Vector2D& b) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 입력의 외적을 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력의 외적
		 */
		[[nodiscard]] static Vector2D Cross(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief `Perpendicular`를 처리합니다.
		 * @param[in] vector 벡터
		 * @return 지정한 벡터에 수직인 벡터
		 */
		[[nodiscard]] static Vector2D Perpendicular(const Vector2D& vector) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 거리를 잴 두 번째 위치
		 * @param[in] a 거리를 잴 첫 번째 위치
		 * @param[in] b 거리를 잴 두 번째 위치
		 * @return 지정한 두 위치 사이의 유클리드 거리
		 */
		[[nodiscard]] static F32 Distance(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 입력 사이의 각도를 계산합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @return 두 입력 사이의 각도
		 */
		[[nodiscard]] static F32 Angle(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 시작 방향에서 목표 방향까지 부호 있는 각도를 구합니다.
		 * @param[in] from 각도 계산의 시작 방향
		 * @param[in] to 각도 계산의 목표 방향
		 * @return 기준 방향에 따른 부호가 있는 각도
		 */
		[[nodiscard]] static F32 SignedAngle(const Vector2D& from, const Vector2D& to) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 법선을 기준으로 입사 벡터를 반사합니다.
		 * @param[in] vector 벡터
		 * @param[in] normal 표면의 법선 벡터
		 * @return 법선을 기준으로 반사한 벡터
		 */
		[[nodiscard]] static Vector2D Reflect(const Vector2D& vector, const Vector2D& normal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 값 사이를 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 선형 보간한 값
		 */
		[[nodiscard]] static Vector2D Lerp(const Vector2D& a, const Vector2D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 값을 선형 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 값
		 */
		[[nodiscard]] static Vector2D LerpUnclamped(const Vector2D& a, const Vector2D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 방향 또는 회전 사이를 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 두 입력을 구면 보간한 값
		 */
		[[nodiscard]] static Vector2D Slerp(const Vector2D& a, const Vector2D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 구면 보간합니다.
		 * @param[in] a 첫 번째 입력 값
		 * @param[in] b 두 번째 입력 값
		 * @param t 보간 계수
		 * @return 보간 계수를 제한하지 않고 구면 보간한 값
		 */
		[[nodiscard]] static Vector2D SlerpUnclamped(const Vector2D& a, const Vector2D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 한 번에 이동할 수 있는 양을 제한해 목표 값에 접근합니다.
		 * @param[in] current 현재 값
		 * @param[in] target 대상
		 * @param maxDistanceDelta 최댓값 거리 변화량
		 * @return 지정한 최대 변화량으로 목표에 접근한 값
		 */
		[[nodiscard]] static Vector2D MoveTowards(
			const Vector2D& current,
			const Vector2D& target,
			F32             maxDistanceDelta) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 현재 값이 목표에 부드럽게 접근하도록 벡터와 보간 속도를 갱신합니다.
		 * @param[in] current 보간을 시작할 현재 벡터
		 * @param[in] target 보간으로 접근할 목표 벡터
		 * @param currentVelocity 보간 전후의 속도를 저장할 벡터
		 * @param smoothTime 목표에 접근하는 속도를 정할 완화 시간
		 * @param maxSpeed 보간 중 허용할 최대 이동 속도
		 * @param deltaTime 이번 보간 단계에서 진행할 시간
		 * @return 이번 보간 단계가 끝난 뒤의 벡터
		 */
		[[nodiscard]] static Vector2D SmoothDamp(
			const Vector2D& current,
			const Vector2D& target,
			Vector2D&       currentVelocity,
			F32             smoothTime,
			F32             maxSpeed,
			F32             deltaTime) noexcept requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT2, DirectX::XMFLOAT2> value;
	};

	extern template class Vector2D<I32>;
	extern template class Vector2D<F32>;

	[[nodiscard]] Vector2D<I32> operator*(I32 scalar, const Vector2D<I32>& vector) noexcept;
	[[nodiscard]] Vector2D<F32> operator*(F32 scalar, const Vector2D<F32>& vector) noexcept;
}
