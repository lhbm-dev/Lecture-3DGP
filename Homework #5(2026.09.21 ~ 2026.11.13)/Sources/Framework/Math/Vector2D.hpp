/**
 * @file
 * @brief 2차원 벡터 구조체와 산술·길이 연산 인터페이스를 선언합니다.
 */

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
		 * @brief X·Y 성분을 모두 동일한 스칼라 값으로 초기화합니다.
		 * @param[in] scalar 두 성분에 공통으로 저장할 값
		 */
		explicit Vector2D(TScalar scalar) noexcept;

		/**
		 * @brief 지정한 X·Y 성분으로 2차원 벡터를 생성합니다.
		 * @param[in] x X 성분 값
		 * @param[in] y Y 성분 값
		 */
		Vector2D(TScalar x, TScalar y) noexcept;

		/**
		 * @brief 3차원 벡터의 X·Y 성분을 복사해 2차원 벡터를 생성합니다.
		 * @param[in] vector X·Y 성분을 추출할 3차원 벡터
		 */
		explicit Vector2D(const Vector3D<TScalar>& vector) noexcept;

		/**
		 * @brief 4차원 벡터의 X·Y 성분을 복사해 2차원 벡터를 생성합니다.
		 * @param[in] vector X·Y 성분을 추출할 4차원 벡터
		 */
		explicit Vector2D(const Vector4D<TScalar>& vector) noexcept;

		/**
		 * @brief DirectXMath SIMD 벡터의 X·Y 성분으로 2차원 벡터를 생성합니다.
		 * @param[in] vector X·Y 성분을 담은 DirectXMath 벡터
		 */
		explicit Vector2D(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief `DirectX::XMFLOAT2` 구조체의 성분을 복사해 2차원 벡터를 생성합니다.
		 * @param[in] source 복사할 원본 `XMFLOAT2` 데이터
		 */
		explicit Vector2D(const DirectX::XMFLOAT2& source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief `DirectX::XMINT2` 구조체의 성분을 복사해 2차원 벡터를 생성합니다.
		 * @param[in] source 복사할 원본 `XMINT2` 데이터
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
		 * @brief X축 성분을 반환합니다.
		 * @return X축 성분 값
		 */
		[[nodiscard]] TScalar GetX() const noexcept;

		/**
		 * @brief X축 성분을 설정합니다.
		 * @param[in] x 새로 저장할 X축 성분 값
		 */
		void SetX(TScalar x) noexcept;

		/**
		 * @brief Y축 성분을 반환합니다.
		 * @return Y축 성분 값
		 */
		[[nodiscard]] TScalar GetY() const noexcept;

		/**
		 * @brief Y축 성분을 설정합니다.
		 * @param[in] y 새로 저장할 Y축 성분 값
		 */
		void SetY(TScalar y) noexcept;

		/**
		 * @brief 지정한 값으로 벡터의 각 성분을 설정합니다.
		 * @param[in] x X 성분에 저장할 값
		 * @param[in] y Y 성분에 저장할 값
		 */
		void Set(TScalar x, TScalar y) noexcept;

		/**
		 * @brief 해당 벡터의 유클리드 길이를 반환합니다.
		 * @return 해당 벡터의 유클리드 길이
		 */
		[[nodiscard]] F32 GetMagnitude() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 벡터의 길이 제곱을 반환합니다.
		 * @return 각 성분의 제곱을 더한 값
		 */
		[[nodiscard]] F32 GetSqrMagnitude() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 벡터의 유클리드 길이를 반환합니다.
		 * @return 각 성분의 제곱합에 제곱근을 적용한 벡터 길이
		 */
		[[nodiscard]] F32 GetLength() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 벡터의 길이 제곱을 반환합니다.
		 * @return 각 성분의 제곱을 더한 값
		 */
		[[nodiscard]] F32 GetLengthSquared() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 방향은 유지하고 길이를 1로 정규화한 단위 벡터를 반환합니다.
		 * @return 단위 길이로 정규화된 벡터
		 */
		[[nodiscard]] Vector2D GetNormalized() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 모든 성분이 허용 오차 범위에서 0인지 확인합니다.
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 영 벡터 판정 결과
		 */
		[[nodiscard]] bool IsZero(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 입력 또는 구성 성분이 유한한 값인지 확인합니다.
		 * @return 모든 성분이 유한한지 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 방향은 유지하면서 크기를 1로 정규화합니다.
		 */
		void Normalize() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 벡터와 해당 벡터의 내적을 계산합니다.
		 * @param[in] other 내적을 계산할 대상 벡터
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		[[nodiscard]] F32 Dot(const Vector2D& other) const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 모든 성분이 0인 영 벡터를 반환합니다.
		 * @return 모든 성분이 0인 벡터
		 */
		[[nodiscard]] static Vector2D GetZero() noexcept;

		/**
		 * @brief 모든 성분이 1인 벡터를 반환합니다.
		 * @return 모든 성분이 1인 벡터
		 */
		[[nodiscard]] static Vector2D GetOne() noexcept;

		/**
		 * @brief 양의 Y 방향 단위 벡터를 반환합니다.
		 * @return `(0, 1)` 위쪽 단위 벡터
		 */
		[[nodiscard]] static Vector2D GetUp() noexcept;

		/**
		 * @brief 음의 Y 방향 단위 벡터를 반환합니다.
		 * @return `(0, -1)` 아래쪽 단위 벡터
		 */
		[[nodiscard]] static Vector2D GetDown() noexcept;

		/**
		 * @brief 음의 X 방향 단위 벡터를 반환합니다.
		 * @return `(-1, 0)` 왼쪽 단위 벡터
		 */
		[[nodiscard]] static Vector2D GetLeft() noexcept;

		/**
		 * @brief 양의 X 방향 단위 벡터를 반환합니다.
		 * @return `(1, 0)` 오른쪽 단위 벡터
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
		 * @brief 지정한 벡터를 DirectXMath 수학 연산에 사용할 형식으로 불러옵니다.
		 * @param[in] vec 변환할 원본 벡터
		 * @return DirectXMath 수학 연산에 사용할 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Vector2D& vec) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 DirectXMath 벡터의 성분을 대상 벡터에 저장합니다.
		 * @param[out] d 변환한 성분을 저장할 벡터
		 * @param[in] s 변환할 DirectXMath 벡터
		 */
		static void Store(Vector2D& d, DirectX::XMVECTOR s) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 허용 오차 안에서 두 벡터가 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Vector2D& lhs,
			const Vector2D& rhs,
			F32             epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 각 성분별 최댓값으로 이루어진 벡터를 반환합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 큰 값인 벡터
		 */
		[[nodiscard]] static Vector2D Max(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 각 성분별 최솟값으로 이루어진 벡터를 반환합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 작은 값인 벡터
		 */
		[[nodiscard]] static Vector2D Min(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터의 각 성분을 지정한 최솟값과 최댓값 벡터 사이로 제한합니다.
		 * @param[in] value 제한할 입력 벡터
		 * @param[in] min 성분별 하한 벡터
		 * @param[in] max 성분별 상한 벡터
		 * @return 지정한 범위로 제한한 벡터
		 */
		[[nodiscard]] static Vector2D Clamp(const Vector2D& value, const Vector2D& min, const Vector2D& max) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 벡터의 크기를 지정한 최대 길이 이하로 제한합니다.
		 * @param[in] vector 길이를 제한할 벡터
		 * @param[in] maxLength 허용되는 최대 길이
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
		 * @brief 지정한 벡터의 방향은 유지하면서 단위 길이로 정규화합니다.
		 * @param[in] value 정규화할 원본 벡터
		 * @return 단위 길이로 정규화한 벡터
		 */
		[[nodiscard]] static Vector2D Normalize(const Vector2D& value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 내적을 계산합니다.
		 * @param[in] a 내적을 계산할 첫 번째 벡터
		 * @param[in] b 내적을 계산할 두 번째 벡터
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		[[nodiscard]] static F32 Dot(const Vector2D& a, const Vector2D& b) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 2차원 벡터의 외적을 계산합니다.
		 * @param[in] a 첫 번째 입력 벡터
		 * @param[in] b 두 번째 입력 벡터
		 * @return 두 벡터의 외적 결과
		 */
		[[nodiscard]] static Vector2D Cross(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 2차원 벡터를 반시계 방향으로 90도 회전한 수직 벡터를 반환합니다.
		 * @param[in] vector 기준이 되는 2차원 벡터
		 * @return 지정한 벡터에 수직인 벡터
		 */
		[[nodiscard]] static Vector2D Perpendicular(const Vector2D& vector) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 두 위치 벡터 사이의 유클리드 거리를 계산합니다.
		 * @param[in] a 거리를 잴 첫 번째 위치
		 * @param[in] b 거리를 잴 두 번째 위치
		 * @return 지정한 두 위치 사이의 유클리드 거리
		 */
		[[nodiscard]] static F32 Distance(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터 사이의 예각을 도 단위로 계산합니다.
		 * @param[in] a 첫 번째 방향 벡터
		 * @param[in] b 두 번째 방향 벡터
		 * @return 두 벡터 사이의 예각(도)
		 */
		[[nodiscard]] static F32 Angle(const Vector2D& a, const Vector2D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 시작 방향에서 목표 방향까지 부호 있는 각도를 도 단위로 구합니다.
		 * @param[in] from 각도 계산의 시작 방향
		 * @param[in] to 각도 계산의 목표 방향
		 * @return 회전 방향에 따라 부호가 정해진 각도(도)
		 */
		[[nodiscard]] static F32 SignedAngle(const Vector2D& from, const Vector2D& to) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 법선을 기준으로 입사 벡터를 반사합니다.
		 * @param[in] vector 반사시킬 입사 벡터
		 * @param[in] normal 표면의 단위 법선 벡터
		 * @return 법선을 기준으로 반사한 벡터
		 */
		[[nodiscard]] static Vector2D Reflect(const Vector2D& vector, const Vector2D& normal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터 사이를 0에서 1로 제한된 계수에 따라 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 0에서 1 사이로 제한되는 보간 계수
		 * @return 두 입력을 선형 보간한 벡터
		 */
		[[nodiscard]] static Vector2D Lerp(const Vector2D& a, const Vector2D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 벡터를 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 제한 없는 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 벡터
		 */
		[[nodiscard]] static Vector2D LerpUnclamped(const Vector2D& a, const Vector2D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터 사이를 0에서 1로 제한된 계수에 따라 구면 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 0에서 1 사이로 제한되는 보간 계수
		 * @return 두 입력을 구면 선형 보간한 벡터
		 */
		[[nodiscard]] static Vector2D Slerp(const Vector2D& a, const Vector2D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 벡터를 구면 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 제한 없는 보간 계수
		 * @return 보간 계수를 제한하지 않고 구면 선형 보간한 벡터
		 */
		[[nodiscard]] static Vector2D SlerpUnclamped(const Vector2D& a, const Vector2D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 최대 이동 거리를 제한해 현재 위치에서 목표 위치로 이동한 벡터를 계산합니다.
		 * @param[in] current 현재 위치 벡터
		 * @param[in] target 목표 위치 벡터
		 * @param[in] maxDistanceDelta 이번 단계에서 허용할 최대 이동 거리
		 * @return 지정한 최대 변화량으로 목표에 접근한 벡터
		 */
		[[nodiscard]] static Vector2D MoveTowards(
			const Vector2D& current,
			const Vector2D& target,
			F32             maxDistanceDelta) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 현재 값이 목표에 부드럽게 접근하도록 벡터와 보간 속도를 갱신합니다.
		 * @param[in] current 보간을 시작할 현재 벡터
		 * @param[in] target 보간으로 접근할 목표 벡터
		 * @param[in,out] currentVelocity 보간 전후의 속도를 유지·갱신할 벡터
		 * @param[in] smoothTime 목표에 접근하는 속도를 정할 완화 시간
		 * @param[in] maxSpeed 보간 중 허용할 최대 이동 속도
		 * @param[in] deltaTime 이번 보간 단계에서 진행할 시간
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
		 * @brief X·Y 성분을 보관하는 내부 DirectX 데이터.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT2, DirectX::XMFLOAT2> value;
	};

	extern template class Vector2D<I32>;
	extern template class Vector2D<F32>;

	[[nodiscard]] Vector2D<I32> operator*(I32 scalar, const Vector2D<I32>& vector) noexcept;
	[[nodiscard]] Vector2D<F32> operator*(F32 scalar, const Vector2D<F32>& vector) noexcept;
}
