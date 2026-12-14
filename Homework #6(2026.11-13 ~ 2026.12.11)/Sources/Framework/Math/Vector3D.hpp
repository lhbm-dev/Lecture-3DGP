/**
 * @file
 * @brief 세 성분 값의 산술, 내적 및 외적 연산 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class Vector2D;

	template <Scalarable TScalar>
	class Vector4D;

	/**
	 * @class Vector3D
	 * @brief 세 성분 값의 산술, 내적 및 외적 연산 기능을 제공합니다.
	 * @tparam TScalar 벡터 성분을 표현할 스칼라 타입
	 */
	template <Scalarable TScalar>
	class Vector3D
	{
	public:
		Vector3D() noexcept;

		/**
		 * @brief 세 성분을 동일한 스칼라 값으로 초기화합니다.
		 * @param[in] scalar X, Y, Z 성분에 공통으로 지정할 값
		 */
		explicit Vector3D(TScalar scalar) noexcept;

		/**
		 * @brief 지정한 X, Y, Z 성분으로 3차원 벡터를 초기화합니다.
		 * @param[in] x X 축 성분 값
		 * @param[in] y Y 축 성분 값
		 * @param[in] z Z 축 성분 값
		 */
		Vector3D(TScalar x, TScalar y, TScalar z) noexcept;

		/**
		 * @brief 2차원 벡터와 지정한 Z 성분으로 3차원 벡터를 초기화합니다.
		 * @param[in] vector X와 Y 성분을 복사할 2차원 벡터
		 * @param[in] z Z 축 성분 값
		 */
		explicit Vector3D(const Vector2D<TScalar>& vector, TScalar z = TScalar{}) noexcept;

		/**
		 * @brief 4차원 벡터의 X, Y, Z 성분으로 3차원 벡터를 초기화합니다.
		 * @param[in] vector 앞 세 성분을 복사할 4차원 벡터
		 */
		explicit Vector3D(const Vector4D<TScalar>& vector) noexcept;

		/**
		 * @brief DirectXMath SIMD 벡터의 앞 세 성분으로 3차원 벡터를 초기화합니다.
		 * @param[in] vector X, Y, Z 성분을 담은 SIMD 벡터
		 */
		explicit Vector3D(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 3성분 실수 구조체로 3차원 벡터를 초기화합니다.
		 * @param[in] source 복사할 3성분 실수 구조체
		 */
		explicit Vector3D(const DirectX::XMFLOAT3& source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 3성분 정수 구조체로 3차원 벡터를 초기화합니다.
		 * @param[in] source 복사할 3성분 정수 구조체
		 */
		explicit Vector3D(const DirectX::XMINT3& source) noexcept requires std::same_as<TScalar, I32>;

		Vector3D(const Vector3D& other) noexcept = default;
		Vector3D& operator=(const Vector3D& other) noexcept = default;

		Vector3D(Vector3D&& other) noexcept = default;
		Vector3D& operator=(Vector3D&& other) noexcept = default;

		[[nodiscard]] operator Vector2D<TScalar>() const noexcept;

		[[nodiscard]] operator Vector4D<TScalar>() const noexcept;

		[[nodiscard]] operator DirectX::XMVECTOR() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMFLOAT3() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMINT3() const noexcept requires std::same_as<TScalar, I32>;

		[[nodiscard]] TScalar& operator[](USize index) noexcept;
		[[nodiscard]] TScalar operator[](USize index) const noexcept;

		[[nodiscard]] Vector3D operator+() const noexcept;
		[[nodiscard]] Vector3D operator-() const noexcept;

		[[nodiscard]] Vector3D operator+(const Vector3D& other) const noexcept;
		[[nodiscard]] Vector3D operator-(const Vector3D& other) const noexcept;

		Vector3D& operator+=(const Vector3D& other) noexcept;
		Vector3D& operator-=(const Vector3D& other) noexcept;

		[[nodiscard]] Vector3D operator*(TScalar scalar) const noexcept;
		[[nodiscard]] Vector3D operator/(TScalar scalar) const noexcept;

		Vector3D& operator*=(TScalar scalar) noexcept;
		Vector3D& operator/=(TScalar scalar) noexcept;

		[[nodiscard]] bool operator==(const Vector3D& other) const noexcept;
		[[nodiscard]] bool operator!=(const Vector3D& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Vector3D& other) const noexcept;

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
		 * @brief 지정한 값으로 해당 벡터의 세 성분을 한 번에 설정합니다.
		 * @param[in] x X 축 성분에 저장할 값
		 * @param[in] y Y 축 성분에 저장할 값
		 * @param[in] z Z 축 성분에 저장할 값
		 */
		void Set(TScalar x, TScalar y, TScalar z) noexcept;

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
		[[nodiscard]] Vector3D GetNormalized() const noexcept requires std::same_as<TScalar, F32>;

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
		[[nodiscard]] F32 Dot(const Vector3D& other) const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 모든 성분이 0인 벡터를 반환합니다.
		 * @return 모든 성분이 0인 벡터
		 */
		[[nodiscard]] static Vector3D GetZero() noexcept;

		/**
		 * @brief 모든 성분이 1인 벡터를 반환합니다.
		 * @return 모든 성분이 1인 벡터
		 */
		[[nodiscard]] static Vector3D GetOne() noexcept;

		/**
		 * @brief 위쪽을 반환합니다.
		 * @return 위쪽 방향의 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetUp() noexcept;

		/**
		 * @brief 아래쪽을 반환합니다.
		 * @return 아래쪽 방향의 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetDown() noexcept;

		/**
		 * @brief 왼쪽을 반환합니다.
		 * @return 왼쪽 방향의 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetLeft() noexcept;

		/**
		 * @brief 오른쪽을 반환합니다.
		 * @return 오른쪽 방향의 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetRight() noexcept;

		/**
		 * @brief 앞쪽 방향의 단위 벡터를 반환합니다.
		 * @return 앞쪽 방향의 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetForward() noexcept;

		/**
		 * @brief 뒤쪽 방향의 단위 벡터를 반환합니다.
		 * @return 뒤쪽 방향의 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetBack() noexcept;

		/**
		 * @brief 모든 성분이 양의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 양의 무한대가 지정된 벡터
		 */
		[[nodiscard]] static Vector3D GetPositiveInfinity() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 모든 성분이 음의 무한대인 벡터를 반환합니다.
		 * @return 각 성분에 음의 무한대가 지정된 벡터
		 */
		[[nodiscard]] static Vector3D GetNegativeInfinity() noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 벡터를 DirectXMath SIMD 벡터로 불러옵니다.
		 * @param[in] vec 변환할 원본 벡터
		 * @return DirectXMath 연산에 사용할 SIMD 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Vector3D& vec) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath SIMD 벡터의 성분을 지정한 벡터 객체에 저장합니다.
		 * @param[out] d 변환한 성분을 저장할 벡터
		 * @param[in] s 저장할 원본 SIMD 벡터
		 */
		static void Store(Vector3D& d, DirectX::XMVECTOR s) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 허용 오차 안에서 두 벡터의 성분이 같은지 확인합니다.
		 * @param[in] lhs 비교할 첫 번째 벡터
		 * @param[in] rhs 비교할 두 번째 벡터
		 * @param[in] epsilon 성분 비교 시 허용할 오차
		 * @return 두 벡터의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Vector3D& lhs,
			const Vector3D& rhs,
			F32             epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 각 성분에서 더 큰 값을 선택합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 큰 값인 벡터
		 */
		[[nodiscard]] static Vector3D Max(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 각 성분에서 더 작은 값을 선택합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 작은 값인 벡터
		 */
		[[nodiscard]] static Vector3D Min(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터의 각 성분을 지정한 최소·최대 벡터 범위 안으로 제한합니다.
		 * @param[in] value 범위를 제한할 원본 벡터
		 * @param[in] min 각 성분의 하한 벡터
		 * @param[in] max 각 성분의 상한 벡터
		 * @return 지정한 범위로 제한된 벡터
		 */
		[[nodiscard]] static Vector3D Clamp(const Vector3D& value, const Vector3D& min, const Vector3D& max) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터의 길이를 지정한 최대 길이 이하로 제한합니다.
		 * @param[in] vector 길이를 제한할 원본 벡터
		 * @param[in] maxLength 허용할 최대 길이
		 * @return 최대 길이 이하로 제한된 벡터
		 */
		[[nodiscard]] static Vector3D ClampMagnitude(const Vector3D& vector, F32 maxLength) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터에 지정한 성분별 배율을 곱합니다.
		 * @param[in] vector 크기를 바꿀 벡터
		 * @param[in] scale 입력 벡터의 각 성분에 곱할 배율
		 * @return 각 성분에 대응하는 배율을 곱한 벡터
		 */
		[[nodiscard]] static Vector3D Scale(const Vector3D& vector, const Vector3D& scale) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 방향을 유지하면서 지정한 벡터의 길이를 1로 정규화합니다.
		 * @param[in] value 정규화할 원본 벡터
		 * @return 방향을 유지하고 길이를 1로 맞춘 벡터
		 */
		[[nodiscard]] static Vector3D Normalize(const Vector3D& value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 두 벡터가 서로 직교하는 단위 벡터가 되도록 정규직교화합니다.
		 * @param[in,out] normal 기준이 되는 법선 벡터
		 * @param[in,out] tangent 법선에 수직이 되도록 보정할 접선 벡터
		 */
		static void OrthoNormalize(Vector3D& normal, Vector3D& tangent) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 세 벡터가 서로 직교하는 단위 벡터가 되도록 정규직교화합니다.
		 * @param[in,out] normal 기준이 되는 법선 벡터
		 * @param[in,out] tangent 법선에 수직이 되도록 보정할 접선 벡터
		 * @param[in,out] binormal 법선과 접선에 수직이 되도록 보정할 종법선 벡터
		 */
		static void OrthoNormalize(Vector3D& normal, Vector3D& tangent, Vector3D& binormal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 내적을 계산합니다.
		 * @param[in] a 내적을 계산할 첫 번째 벡터
		 * @param[in] b 내적을 계산할 두 번째 벡터
		 * @return 두 벡터의 대응 성분을 곱해 더한 값
		 */
		[[nodiscard]] static F32 Dot(const Vector3D& a, const Vector3D& b) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 3차원 벡터의 외적을 계산합니다.
		 * @param[in] a 첫 번째 벡터
		 * @param[in] b 두 번째 벡터
		 * @return 두 벡터에 모두 수직인 외적 벡터
		 */
		[[nodiscard]] static Vector3D Cross(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 두 위치 사이의 거리를 계산합니다.
		 * @param[in] a 거리를 잴 첫 번째 위치
		 * @param[in] b 거리를 잴 두 번째 위치
		 * @return 지정한 두 위치 사이의 유클리드 거리
		 */
		[[nodiscard]] static F32 Distance(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 방향 벡터 사이의 각도를 도 단위로 계산합니다.
		 * @param[in] a 첫 번째 방향 벡터
		 * @param[in] b 두 번째 방향 벡터
		 * @return 두 방향 사이의 도 단위 각도
		 */
		[[nodiscard]] static F32 Angle(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 회전축을 기준으로 시작 방향에서 목표 방향까지 부호 있는 각도를 계산합니다.
		 * @param[in] from 각도 계산의 시작 방향
		 * @param[in] to 각도 계산의 목표 방향
		 * @param[in] axis 각도의 부호를 정하는 회전축
		 * @return 기준 방향에 따른 부호가 있는 각도
		 */
		[[nodiscard]] static F32 SignedAngle(const Vector3D& from, const Vector3D& to, const Vector3D& axis) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터를 지정한 방향에 투영합니다.
		 * @param[in] vector 투영할 벡터
		 * @param[in] onNormal 투영 기준으로 사용할 방향 벡터
		 * @return 입력 벡터의 지정한 방향 성분
		 */
		[[nodiscard]] static Vector3D Project(const Vector3D& vector, const Vector3D& onNormal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터를 지정한 법선으로 정의된 평면에 투영합니다.
		 * @param[in] vector 투영할 벡터
		 * @param[in] planeNormal 대상 평면의 법선 벡터
		 * @return 해당 평면에 투영한 벡터
		 */
		[[nodiscard]] static Vector3D ProjectOnPlane(const Vector3D& vector, const Vector3D& planeNormal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 표면 법선을 기준으로 입사 벡터를 반사합니다.
		 * @param[in] vector 반사할 입사 방향 벡터
		 * @param[in] normal 표면의 법선 벡터
		 * @return 법선을 기준으로 반사한 벡터
		 */
		[[nodiscard]] static Vector3D Reflect(const Vector3D& vector, const Vector3D& normal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 법선과 굴절률 비율로 입사 벡터의 굴절 벡터를 계산합니다.
		 * @param[in] vector 입사 방향 벡터
		 * @param[in] normal 표면의 법선 벡터
		 * @param[in] eta 매질 간 굴절률 비율
		 * @return 법선을 기준으로 굴절한 벡터
		 */
		[[nodiscard]] static Vector3D Refract(const Vector3D& vector, const Vector3D& normal, F32 eta) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 0과 1 사이로 제한해 두 벡터를 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 벡터
		 */
		[[nodiscard]] static Vector3D Lerp(const Vector3D& a, const Vector3D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 벡터를 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 벡터
		 */
		[[nodiscard]] static Vector3D LerpUnclamped(const Vector3D& a, const Vector3D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 0과 1 사이로 제한해 두 방향 벡터를 구면 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 보간 계수
		 * @return 구면 보간된 벡터
		 */
		[[nodiscard]] static Vector3D Slerp(const Vector3D& a, const Vector3D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 방향 벡터를 구면 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 보간 계수
		 * @return 구면 보간된 벡터
		 */
		[[nodiscard]] static Vector3D SlerpUnclamped(const Vector3D& a, const Vector3D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 한 단계에서 이동할 수 있는 최대 거리를 제한해 목표 위치에 접근합니다.
		 * @param[in] current 현재 위치 벡터
		 * @param[in] target 접근할 목표 위치 벡터
		 * @param[in] maxDistanceDelta 이번 단계에서 허용할 최대 이동 거리
		 * @return 지정한 최대 거리만큼 목표에 접근한 벡터
		 */
		[[nodiscard]] static Vector3D MoveTowards(
			const Vector3D& current,
			const Vector3D& target,
			F32             maxDistanceDelta) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 회전각과 크기 변화량을 제한해 현재 벡터를 목표 벡터 방향으로 회전시킵니다.
		 * @param[in] current 현재 벡터
		 * @param[in] target 접근할 목표 벡터
		 * @param[in] maxRadiansDelta 이번 단계에서 허용할 라디안 단위의 최대 회전각
		 * @param[in] maxMagnitudeDelta 이번 단계에서 허용할 최대 크기 변화량
		 * @return 지정한 한도 내에서 목표 방향으로 회전한 벡터
		 */
		[[nodiscard]] static Vector3D RotateTowards(
			const Vector3D& current,
			const Vector3D& target,
			F32             maxRadiansDelta,
			F32             maxMagnitudeDelta) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 현재 위치가 목표 위치에 부드럽게 접근하도록 벡터와 보간 속도를 갱신합니다.
		 * @param[in] current 보간을 시작할 현재 벡터
		 * @param[in] target 보간으로 접근할 목표 벡터
		 * @param[in,out] currentVelocity 보간 전후의 속도를 읽고 갱신할 벡터
		 * @param[in] smoothTime 목표에 접근하는 속도를 정할 완화 시간
		 * @param[in] maxSpeed 보간 중 허용할 최대 이동 속도
		 * @param[in] deltaTime 이번 보간 단계에서 진행할 시간
		 * @return 이번 보간 단계가 끝난 뒤의 벡터
		 */
		[[nodiscard]] static Vector3D SmoothDamp(
			const Vector3D& current,
			const Vector3D& target,
			Vector3D&       currentVelocity,
			F32             smoothTime,
			F32             maxSpeed,
			F32             deltaTime) noexcept requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 벡터의 세 좌표 성분을 담은 저장값.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT3, DirectX::XMFLOAT3> value;
	};

	extern template class Vector3D<I32>;
	extern template class Vector3D<F32>;

	[[nodiscard]] Vector3D<I32> operator*(I32 scalar, const Vector3D<I32>& vector) noexcept;
	[[nodiscard]] Vector3D<F32> operator*(F32 scalar, const Vector3D<F32>& vector) noexcept;
}
