/**
 * @file
 * @brief 3차원 벡터 구조체와 산술·내적·외적 연산 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class Vector2D;

	template <Scalarable TScalar>
	class Vector4D;

	/**
	 * @class Vector3D
	 * @brief 세 성분 값의 산술, 내적 및 외적 연산을 제공합니다.
	 */
	template <Scalarable TScalar>
	class Vector3D
	{
	public:
		Vector3D() noexcept;

		/**
		 * @brief X·Y·Z 성분을 모두 동일한 스칼라 값으로 초기화합니다.
		 * @param[in] scalar 세 성분에 공통으로 저장할 값
		 */
		explicit Vector3D(TScalar scalar) noexcept;

		/**
		 * @brief 지정한 X·Y·Z 성분으로 3차원 벡터를 생성합니다.
		 * @param[in] x X 성분 값
		 * @param[in] y Y 성분 값
		 * @param[in] z Z 성분 값
		 */
		Vector3D(TScalar x, TScalar y, TScalar z) noexcept;

		/**
		 * @brief 2차원 벡터의 X·Y 성분과 지정한 Z 성분으로 3차원 벡터를 생성합니다.
		 * @param[in] vector X·Y 성분을 가져올 2차원 벡터
		 * @param[in] z 추가로 저장할 Z 성분 값
		 */
		explicit Vector3D(const Vector2D<TScalar>& vector, TScalar z = TScalar{}) noexcept;

		/**
		 * @brief 4차원 벡터의 X·Y·Z 성분을 복사해 3차원 벡터를 생성합니다.
		 * @param[in] vector X·Y·Z 성분을 추출할 4차원 벡터
		 */
		explicit Vector3D(const Vector4D<TScalar>& vector) noexcept;

		/**
		 * @brief DirectXMath SIMD 벡터의 X·Y·Z 성분으로 3차원 벡터를 생성합니다.
		 * @param[in] vector X·Y·Z 성분을 담은 DirectXMath 벡터
		 */
		explicit Vector3D(DirectX::XMVECTOR vector) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief `DirectX::XMFLOAT3` 구조체의 성분을 복사해 3차원 벡터를 생성합니다.
		 * @param[in] source 복사할 원본 `XMFLOAT3` 데이터
		 */
		explicit Vector3D(const DirectX::XMFLOAT3& source) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief `DirectX::XMINT3` 구조체의 성분을 복사해 3차원 벡터를 생성합니다.
		 * @param[in] source 복사할 원본 `XMINT3` 데이터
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
		 * @brief Z축 성분을 반환합니다.
		 * @return Z축 성분 값
		 */
		[[nodiscard]] TScalar GetZ() const noexcept;

		/**
		 * @brief Z축 성분을 설정합니다.
		 * @param[in] z 새로 저장할 Z축 성분 값
		 */
		void SetZ(TScalar z) noexcept;

		/**
		 * @brief 지정한 값으로 벡터의 각 성분을 설정합니다.
		 * @param[in] x X 성분에 저장할 값
		 * @param[in] y Y 성분에 저장할 값
		 * @param[in] z Z 성분에 저장할 값
		 */
		void Set(TScalar x, TScalar y, TScalar z) noexcept;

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
		[[nodiscard]] Vector3D GetNormalized() const noexcept requires std::same_as<TScalar, F32>;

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
		[[nodiscard]] F32 Dot(const Vector3D& other) const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 모든 성분이 0인 영 벡터를 반환합니다.
		 * @return 모든 성분이 0인 벡터
		 */
		[[nodiscard]] static Vector3D GetZero() noexcept;

		/**
		 * @brief 모든 성분이 1인 벡터를 반환합니다.
		 * @return 모든 성분이 1인 벡터
		 */
		[[nodiscard]] static Vector3D GetOne() noexcept;

		/**
		 * @brief 양의 Y 방향 단위 벡터를 반환합니다.
		 * @return `(0, 1, 0)` 위쪽 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetUp() noexcept;

		/**
		 * @brief 음의 Y 방향 단위 벡터를 반환합니다.
		 * @return `(0, -1, 0)` 아래쪽 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetDown() noexcept;

		/**
		 * @brief 음의 X 방향 단위 벡터를 반환합니다.
		 * @return `(-1, 0, 0)` 왼쪽 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetLeft() noexcept;

		/**
		 * @brief 양의 X 방향 단위 벡터를 반환합니다.
		 * @return `(1, 0, 0)` 오른쪽 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetRight() noexcept;

		/**
		 * @brief 양의 Z 방향 단위 벡터를 반환합니다.
		 * @return `(0, 0, 1)` 전방 단위 벡터
		 */
		[[nodiscard]] static Vector3D GetForward() noexcept;

		/**
		 * @brief 음의 Z 방향 단위 벡터를 반환합니다.
		 * @return `(0, 0, -1)` 후방 단위 벡터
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
		 * @brief 지정한 벡터를 DirectXMath 수학 연산에 사용할 형식으로 불러옵니다.
		 * @param[in] vec 변환할 원본 벡터
		 * @return DirectXMath 수학 연산에 사용할 벡터
		 */
		[[nodiscard]] static DirectX::XMVECTOR Load(const Vector3D& vec) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 DirectXMath 벡터의 성분을 대상 벡터에 저장합니다.
		 * @param[out] d 변환한 성분을 저장할 벡터
		 * @param[in] s 변환할 DirectXMath 벡터
		 */
		static void Store(Vector3D& d, DirectX::XMVECTOR s) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 허용 오차 안에서 두 벡터가 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Vector3D& lhs,
			const Vector3D& rhs,
			F32             epsilon = std::numeric_limits<F32>::epsilon()) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 각 성분별 최댓값으로 이루어진 벡터를 반환합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 큰 값인 벡터
		 */
		[[nodiscard]] static Vector3D Max(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터의 각 성분별 최솟값으로 이루어진 벡터를 반환합니다.
		 * @param[in] a 성분별로 비교할 첫 번째 벡터
		 * @param[in] b 성분별로 비교할 두 번째 벡터
		 * @return 각 성분이 두 입력의 해당 성분 중 더 작은 값인 벡터
		 */
		[[nodiscard]] static Vector3D Min(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 입력 벡터의 각 성분을 지정한 최솟값과 최댓값 벡터 사이로 제한합니다.
		 * @param[in] value 제한할 입력 벡터
		 * @param[in] min 성분별 하한 벡터
		 * @param[in] max 성분별 상한 벡터
		 * @return 지정한 범위로 제한한 벡터
		 */
		[[nodiscard]] static Vector3D Clamp(const Vector3D& value, const Vector3D& min, const Vector3D& max) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 벡터의 크기를 지정한 최대 길이 이하로 제한합니다.
		 * @param[in] vector 길이를 제한할 벡터
		 * @param[in] maxLength 허용되는 최대 길이
		 * @return 최대 길이로 제한한 벡터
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
		 * @brief 지정한 벡터의 방향은 유지하면서 단위 길이로 정규화합니다.
		 * @param[in] value 정규화할 원본 벡터
		 * @return 단위 길이로 정규화한 벡터
		 */
		[[nodiscard]] static Vector3D Normalize(const Vector3D& value) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 법선 벡터를 정규화하고 접선 벡터를 법선에 직교하는 단위 벡터로 만듭니다.
		 * @param[in,out] normal 기준이 되며 정규화될 법선 벡터
		 * @param[in,out] tangent 법선에 직교하도록 조정되고 정규화될 접선 벡터
		 */
		static void OrthoNormalize(Vector3D& normal, Vector3D& tangent) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 법선·접선·종법선 세 벡터를 서로 직교하는 단위 기저 벡터로 정규직교화합니다.
		 * @param[in,out] normal 첫 번째 기준이 되며 정규화될 법선 벡터
		 * @param[in,out] tangent 법선에 직교하도록 조정되고 정규화될 접선 벡터
		 * @param[in,out] binormal 법선과 접선 모두에 직교하도록 조정되고 정규화될 종법선 벡터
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
		 * @param[in] a 외적의 왼쪽 피연산자 벡터
		 * @param[in] b 외적의 오른쪽 피연산자 벡터
		 * @return 두 벡터에 수직인 외적 벡터
		 */
		[[nodiscard]] static Vector3D Cross(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 위치 벡터 사이의 유클리드 거리를 계산합니다.
		 * @param[in] a 거리를 잴 첫 번째 위치
		 * @param[in] b 거리를 잴 두 번째 위치
		 * @return 지정한 두 위치 사이의 유클리드 거리
		 */
		[[nodiscard]] static F32 Distance(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터 사이의 예각을 도 단위로 계산합니다.
		 * @param[in] a 첫 번째 방향 벡터
		 * @param[in] b 두 번째 방향 벡터
		 * @return 두 벡터 사이의 예각(도)
		 */
		[[nodiscard]] static F32 Angle(const Vector3D& a, const Vector3D& b) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 회전축을 기준으로 시작 방향에서 목표 방향까지 부호 있는 각도를 구합니다.
		 * @param[in] from 각도 계산의 시작 방향
		 * @param[in] to 각도 계산의 목표 방향
		 * @param[in] axis 각도의 부호를 정하는 회전축
		 * @return 기준 축에 따른 부호 있는 각도(도)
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
		 * @brief 입력 벡터를 지정한 평면에 투영합니다.
		 * @param[in] vector 투영할 벡터
		 * @param[in] planeNormal 투영 대상 평면의 법선 벡터
		 * @return 해당 평면에 투영한 벡터
		 */
		[[nodiscard]] static Vector3D ProjectOnPlane(const Vector3D& vector, const Vector3D& planeNormal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 법선을 기준으로 입사 벡터를 반사합니다.
		 * @param[in] vector 반사시킬 입사 벡터
		 * @param[in] normal 표면의 단위 법선 벡터
		 * @return 법선을 기준으로 반사한 벡터
		 */
		[[nodiscard]] static Vector3D Reflect(const Vector3D& vector, const Vector3D& normal) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 스넬의 법칙에 따라 법선과 굴절률 비율을 사용해 입사 벡터를 굴절시킵니다.
		 * @param[in] vector 굴절시킬 정규화된 입사 벡터
		 * @param[in] normal 경계면의 정규화된 법선 벡터
		 * @param[in] eta 입사 매질과 투과 매질의 굴절률 비율
		 * @return 굴절된 방향 벡터, 전반사가 발생하면 영 벡터
		 */
		[[nodiscard]] static Vector3D Refract(const Vector3D& vector, const Vector3D& normal, F32 eta) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터 사이를 0에서 1로 제한된 계수에 따라 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 0에서 1 사이로 제한되는 보간 계수
		 * @return 두 입력을 선형 보간한 벡터
		 */
		[[nodiscard]] static Vector3D Lerp(const Vector3D& a, const Vector3D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 벡터를 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 제한 없는 보간 계수
		 * @return 보간 계수를 제한하지 않고 선형 보간한 벡터
		 */
		[[nodiscard]] static Vector3D LerpUnclamped(const Vector3D& a, const Vector3D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 두 벡터 사이를 0에서 1로 제한된 계수에 따라 구면 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 0에서 1 사이로 제한되는 보간 계수
		 * @return 두 입력을 구면 선형 보간한 벡터
		 */
		[[nodiscard]] static Vector3D Slerp(const Vector3D& a, const Vector3D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 보간 계수를 제한하지 않고 두 벡터를 구면 선형 보간합니다.
		 * @param[in] a 보간 시작 벡터
		 * @param[in] b 보간 끝 벡터
		 * @param[in] t 제한 없는 보간 계수
		 * @return 보간 계수를 제한하지 않고 구면 선형 보간한 벡터
		 */
		[[nodiscard]] static Vector3D SlerpUnclamped(const Vector3D& a, const Vector3D& b, F32 t) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 최대 이동 거리를 제한해 현재 위치에서 목표 위치로 이동한 벡터를 계산합니다.
		 * @param[in] current 현재 위치 벡터
		 * @param[in] target 목표 위치 벡터
		 * @param[in] maxDistanceDelta 이번 단계에서 허용할 최대 이동 거리
		 * @return 지정한 최대 변화량으로 목표에 접근한 벡터
		 */
		[[nodiscard]] static Vector3D MoveTowards(
			const Vector3D& current,
			const Vector3D& target,
			F32             maxDistanceDelta) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 최대 각도 및 크기 변화량을 제한해 현재 방향 벡터를 목표 방향으로 회전시킵니다.
		 * @param[in] current 회전을 시작할 현재 벡터
		 * @param[in] target 회전해 접근할 목표 벡터
		 * @param[in] maxRadiansDelta 이번 단계에서 허용할 최대 회전 각도(라디안)
		 * @param[in] maxMagnitudeDelta 이번 단계에서 허용할 최대 크기 변화량
		 * @return 지정한 최대 회전량으로 목표에 접근한 벡터
		 */
		[[nodiscard]] static Vector3D RotateTowards(
			const Vector3D& current,
			const Vector3D& target,
			F32             maxRadiansDelta,
			F32             maxMagnitudeDelta) noexcept requires std::same_as<TScalar, F32>;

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
		[[nodiscard]] static Vector3D SmoothDamp(
			const Vector3D& current,
			const Vector3D& target,
			Vector3D&       currentVelocity,
			F32             smoothTime,
			F32             maxSpeed,
			F32             deltaTime) noexcept requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief X·Y·Z 성분을 보관하는 내부 DirectX 데이터.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, DirectX::XMINT3, DirectX::XMFLOAT3> value;
	};

	extern template class Vector3D<I32>;
	extern template class Vector3D<F32>;

	[[nodiscard]] Vector3D<I32> operator*(I32 scalar, const Vector3D<I32>& vector) noexcept;
	[[nodiscard]] Vector3D<F32> operator*(F32 scalar, const Vector3D<F32>& vector) noexcept;
}
