/**
 * @file
 * @brief 월드·뷰·투영 변환에 사용하는 4행 4열 행렬 연산 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class Quaternion;

	/**
	 * @class Matrix4x4
	 * @brief 월드·뷰·투영 변환에 사용하는 4행 4열 행렬 연산 기능을 제공합니다.
	 * @tparam TScalar 행렬 원소를 표현할 스칼라 타입
	 */
	template <Scalarable TScalar>
	class Matrix4x4
	{
	public:
		Matrix4x4() noexcept;

		/**
		 * @brief 모든 원소를 동일한 값으로 초기화합니다.
		 * @param[in] value 행렬의 모든 원소에 공통으로 지정할 값
		 */
		explicit Matrix4x4(TScalar value) noexcept;

		/**
		 * @brief 행 우선 순서의 16개 원소 배열로 행렬을 초기화합니다.
		 * @param[in] values 행 우선 순서로 나열된 16개 원소 배열
		 */
		explicit Matrix4x4(const TScalar values[16]) noexcept;

		/**
		 * @brief 지정한 16개의 행·열 원소로 4행 4열 행렬을 초기화합니다.
		 * @param[in] m00 0행 0열 원소
		 * @param[in] m01 0행 1열 원소
		 * @param[in] m02 0행 2열 원소
		 * @param[in] m03 0행 3열 원소
		 * @param[in] m10 1행 0열 원소
		 * @param[in] m11 1행 1열 원소
		 * @param[in] m12 1행 2열 원소
		 * @param[in] m13 1행 3열 원소
		 * @param[in] m20 2행 0열 원소
		 * @param[in] m21 2행 1열 원소
		 * @param[in] m22 2행 2열 원소
		 * @param[in] m23 2행 3열 원소
		 * @param[in] m30 3행 0열 원소
		 * @param[in] m31 3행 1열 원소
		 * @param[in] m32 3행 2열 원소
		 * @param[in] m33 3행 3열 원소
		 */
		explicit Matrix4x4(
			TScalar m00,
			TScalar m01,
			TScalar m02,
			TScalar m03,
			TScalar m10,
			TScalar m11,
			TScalar m12,
			TScalar m13,
			TScalar m20,
			TScalar m21,
			TScalar m22,
			TScalar m23,
			TScalar m30,
			TScalar m31,
			TScalar m32,
			TScalar m33) noexcept;

		/**
		 * @brief DirectXMath SIMD 행렬로부터 인스턴스를 초기화합니다.
		 * @param[in] matrix 복사할 SIMD 4행 4열 행렬
		 */
		explicit Matrix4x4(DirectX::XMMATRIX matrix) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath 4행 4열 실수 행렬 구조체로부터 인스턴스를 초기화합니다.
		 * @param[in] source 복사할 DirectXMath 행렬 구조체
		 */
		explicit Matrix4x4(const DirectX::XMFLOAT4X4& source) noexcept requires std::same_as<TScalar, F32>;

		Matrix4x4(const Matrix4x4& other) noexcept = default;
		Matrix4x4& operator=(const Matrix4x4& other) noexcept = default;

		Matrix4x4(Matrix4x4&& other) noexcept = default;
		Matrix4x4& operator=(Matrix4x4&& other) noexcept = default;

		[[nodiscard]] operator DirectX::XMMATRIX() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] operator DirectX::XMFLOAT4X4() const noexcept requires std::same_as<TScalar, F32>;

		[[nodiscard]] TScalar& operator[](USize index) noexcept;
		[[nodiscard]] TScalar operator[](USize index) const noexcept;

		[[nodiscard]] Matrix4x4 operator*(const Matrix4x4& other) const noexcept;

		Matrix4x4& operator*=(const Matrix4x4& other) noexcept;

		[[nodiscard]] bool operator==(const Matrix4x4& other) const noexcept;
		[[nodiscard]] bool operator!=(const Matrix4x4& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Matrix4x4& other) const noexcept;

		/**
		 * @brief 지정한 인덱스의 행 벡터를 반환합니다.
		 * @param[in] index 조회할 행의 0 기반 인덱스
		 * @return 지정한 행의 네 성분을 담은 벡터
		 */
		[[nodiscard]] Vector4D<TScalar> GetRow(USize index) const noexcept;

		/**
		 * @brief 지정한 인덱스의 행을 새 벡터로 설정합니다.
		 * @param[in] index 수정할 행의 0 기반 인덱스
		 * @param[in] row 지정한 행에 기록할 네 성분 벡터
		 */
		void SetRow(USize index, const Vector4D<TScalar>& row) noexcept;

		/**
		 * @brief 지정한 인덱스의 열 벡터를 반환합니다.
		 * @param[in] index 조회할 열의 0 기반 인덱스
		 * @return 지정한 열의 네 성분을 담은 벡터
		 */
		[[nodiscard]] Vector4D<TScalar> GetColumn(USize index) const noexcept;

		/**
		 * @brief 지정한 인덱스의 열을 새 벡터로 설정합니다.
		 * @param[in] index 수정할 열의 0 기반 인덱스
		 * @param[in] column 지정한 열에 기록할 네 성분 벡터
		 */
		void SetColumn(USize index, const Vector4D<TScalar>& column) noexcept;

		/**
		 * @brief 해당 행렬의 행렬식을 계산합니다.
		 * @return 해당 행렬의 행렬식
		 */
		[[nodiscard]] F32 GetDeterminant() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 행과 열을 서로 바꾼 전치 행렬을 반환합니다.
		 * @return 해당 행렬의 전치 행렬
		 */
		[[nodiscard]] Matrix4x4 GetTranspose() const noexcept;

		/**
		 * @brief 해당 행렬의 역행렬을 계산합니다.
		 * @return 해당 행렬을 역변환하는 행렬
		 */
		[[nodiscard]] Matrix4x4 GetInverse() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 변환 행렬에서 평행이동 위치 성분을 추출해 반환합니다.
		 * @return 행렬에 인코딩된 월드 위치 좌표
		 */
		[[nodiscard]] Vector3D<TScalar> GetWorldPosition() const noexcept;

		/**
		 * @brief 해당 변환 행렬에서 회전 성분을 추출해 반환합니다.
		 * @return 행렬에 인코딩된 회전 쿼터니언
		 */
		[[nodiscard]] Quaternion<TScalar> GetRotation() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 변환 행렬에서 축별 크기 성분을 추출해 반환합니다.
		 * @return 행렬에 인코딩된 축별 크기 배율
		 */
		[[nodiscard]] Vector3D<F32> GetScale() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 전단이 포함될 수 있는 변환 행렬의 근사 축별 크기를 반환합니다.
		 * @return 각 기저 축의 길이로 계산한 근사 월드 크기 배율
		 */
		[[nodiscard]] Vector3D<F32> GetLossyScale() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 변환 행렬이 가리키는 정규화된 전방 축 방향을 반환합니다.
		 * @return 정규화된 전방 단위 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetForward() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 변환 행렬이 가리키는 정규화된 위쪽 축 방향을 반환합니다.
		 * @return 정규화된 위쪽 단위 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetUp() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 변환 행렬이 가리키는 정규화된 오른쪽 축 방향을 반환합니다.
		 * @return 정규화된 오른쪽 단위 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetRight() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 위치·회전·크기로 해당 행렬을 아핀 변환 행렬로 구성합니다.
		 * @param[in] position 행렬에 적용할 평행이동
		 * @param[in] rotation 행렬에 적용할 회전
		 * @param[in] scale 행렬에 적용할 축별 크기 배율
		 */
		void SetTRS(
			const Vector3D<F32>&       position,
			const Quaternion<TScalar>& rotation,
			const Vector3D<F32>&       scale) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬의 아핀 변환을 지정한 3차원 점에 적용합니다.
		 * @param[in] point 변환할 3차원 위치 좌표
		 * @return 아핀 변환이 적용된 3차원 점
		 */
		[[nodiscard]] Vector3D<TScalar> MultiplyPoint3x4(const Vector3D<TScalar>& point) const noexcept;

		/**
		 * @brief 원근 나눗셈을 포함해 해당 행렬로 지정한 3차원 점을 변환합니다.
		 * @param[in] point 변환할 3차원 위치 좌표
		 * @return 투영 변환과 원근 나눗셈이 적용된 3차원 점
		 */
		[[nodiscard]] Vector3D<F32> MultiplyPoint(const Vector3D<F32>& point) const noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 평행이동 성분을 제외하고 해당 행렬로 지정한 방향 벡터를 변환합니다.
		 * @param[in] vector 회전과 크기 변환을 적용할 3차원 방향 벡터
		 * @return 평행이동 없이 변환된 3차원 방향 벡터
		 */
		[[nodiscard]] Vector3D<TScalar> MultiplyVector(const Vector3D<TScalar>& vector) const noexcept;

		/**
		 * @brief 해당 행렬을 평행이동·회전·크기 성분으로 분해합니다.
		 * @param[out] position 분해한 평행이동을 저장할 변수
		 * @param[out] rotation 분해한 회전을 저장할 변수
		 * @param[out] scale 분해한 축별 크기 배율을 저장할 변수
		 * @return 평행이동·회전·크기 분해 성공 여부
		 */
		[[nodiscard]] bool TryDecompose(Vector3D<F32>& position, Quaternion<TScalar>& rotation, Vector3D<F32>& scale)
			const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬의 역행렬을 구해 출력 변수에 저장합니다.
		 * @param[out] result 계산된 역행렬을 저장할 변수
		 * @return 역행렬 계산 및 저장 성공 여부
		 */
		bool TryGetInverse(Matrix4x4& result) const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬의 역행렬을 구할 수 있는지 확인합니다.
		 * @return 해당 행렬의 가역 여부
		 */
		[[nodiscard]] bool CanInverse() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬이 이동·회전·크기 변환 행렬로 분해 가능한지 확인합니다.
		 * @return 이동·회전·크기 변환으로 유효한지 여부
		 */
		[[nodiscard]] bool IsValidTRS() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬이 허용 오차 내에서 항등 행렬인지 확인합니다.
		 * @param[in] epsilon 원소 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 항등 행렬 여부
		 */
		[[nodiscard]] bool IsIdentity(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 변환을 적용하지 않는 항등 행렬을 반환합니다.
		 * @return 대각 원소가 1이고 나머지 원소가 0인 항등 행렬
		 */
		[[nodiscard]] static Matrix4x4 GetIdentity() noexcept;

		/**
		 * @brief 모든 성분이 0인 영행렬을 반환합니다.
		 * @return 모든 성분이 0인 행렬
		 */
		[[nodiscard]] static Matrix4x4 GetZero() noexcept;

		/**
		 * @brief 지정한 행렬을 DirectXMath SIMD 행렬로 불러옵니다.
		 * @param[in] matrix 변환할 원본 행렬
		 * @return DirectXMath 연산에 사용할 SIMD 행렬
		 */
		[[nodiscard]] static DirectX::XMMATRIX Load(const Matrix4x4& matrix) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath SIMD 행렬의 성분을 지정한 행렬 객체에 저장합니다.
		 * @param[out] destination 변환한 성분을 저장할 행렬
		 * @param[in] source 저장할 원본 SIMD 행렬
		 */
		static void Store(Matrix4x4& destination, DirectX::XMMATRIX source) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 허용 오차 안에서 두 행렬의 모든 원소가 같은지 확인합니다.
		 * @param[in] lhs 비교할 첫 번째 행렬
		 * @param[in] rhs 비교할 두 번째 행렬
		 * @param[in] epsilon 원소 비교 시 허용할 오차
		 * @return 두 행렬의 모든 원소가 허용 오차 내에서 일치하는지 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Matrix4x4& lhs,
			const Matrix4x4& rhs,
			F32              epsilon = std::numeric_limits<F32>::epsilon()) noexcept;

		/**
		 * @brief 지정한 이동량으로 평행이동 행렬을 구성합니다.
		 * @param[in] translation 각 축의 평행이동량
		 * @return 지정한 이동량을 적용하는 평행이동 행렬
		 */
		[[nodiscard]] static Matrix4x4 Translate(const Vector3D<TScalar>& translation) noexcept;

		/**
		 * @brief 지정한 회전을 적용하는 회전 행렬을 구성합니다.
		 * @param[in] rotation 행렬에 적용할 회전 쿼터니언
		 * @return 지정한 회전을 적용하는 행렬
		 */
		[[nodiscard]] static Matrix4x4 Rotate(const Quaternion<TScalar>& rotation) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 축별 배율을 적용하는 크기 변환 행렬을 구성합니다.
		 * @param[in] scale 각 축에 적용할 크기 배율
		 * @return 지정한 축별 배율을 적용하는 행렬
		 */
		[[nodiscard]] static Matrix4x4 Scale(const Vector3D<TScalar>& scale) noexcept;

		/**
		 * @brief 이동·회전·크기를 하나의 아핀 변환 행렬로 합성합니다.
		 * @param[in] translation 적용할 평행이동량
		 * @param[in] rotation 적용할 회전 쿼터니언
		 * @param[in] scale 적용할 축별 크기 배율
		 * @return 이동·회전·크기를 합성한 변환 행렬
		 */
		[[nodiscard]] static Matrix4x4 TRS(
			const Vector3D<F32>&       translation,
			const Quaternion<TScalar>& rotation,
			const Vector3D<F32>&       scale) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 시점에서 목표 위치를 바라보는 뷰 행렬을 구성합니다.
		 * @param[in] from 카메라의 위치
		 * @param[in] to 카메라가 바라볼 목표 위치
		 * @param[in] up 카메라의 위쪽을 정하는 기준 방향
		 * @return 월드 좌표를 카메라 공간으로 변환하는 뷰 행렬
		 */
		[[nodiscard]] static Matrix4x4 LookAt(
			const Vector3D<F32>& from,
			const Vector3D<F32>& to,
			const Vector3D<F32>& up) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 수직 시야각과 절두체 범위에 대한 원근 투영 행렬을 구성합니다.
		 * @param[in] fovYDegrees 도 단위의 수직 시야각
		 * @param[in] aspect 화면 너비 대 높이 종횡비
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 시야각과 절두체 범위에 대한 원근 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Perspective(F32 fovYDegrees, F32 aspect, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 비대칭 절두체 경계에 대한 원근 투영 행렬을 구성합니다.
		 * @param[in] left 근평면의 왼쪽 경계 좌표
		 * @param[in] right 근평면의 오른쪽 경계 좌표
		 * @param[in] bottom 근평면의 아래쪽 경계 좌표
		 * @param[in] top 근평면의 위쪽 경계 좌표
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 절두체에 대한 원근 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Frustum(F32 left, F32 right, F32 bottom, F32 top, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 경계 범위에 대한 직교 투영 행렬을 구성합니다.
		 * @param[in] left 직교 투영 영역의 왼쪽 경계 좌표
		 * @param[in] right 직교 투영 영역의 오른쪽 경계 좌표
		 * @param[in] bottom 직교 투영 영역의 아래쪽 경계 좌표
		 * @param[in] top 직교 투영 영역의 위쪽 경계 좌표
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 범위에 대한 직교 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Ortho(F32 left, F32 right, F32 bottom, F32 top, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 너비와 높이를 중심으로 하는 직교 투영 행렬을 구성합니다.
		 * @param[in] width 직교 투영 영역의 전체 너비
		 * @param[in] height 직교 투영 영역의 전체 높이
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 범위에 대한 직교 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Ortho(F32 width, F32 height, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 3차원 아핀 변환의 역행렬을 구해 출력 변수에 저장합니다.
		 * @param[in] input 역변환을 구할 3차원 아핀 변환 행렬
		 * @param[out] result 계산한 역행렬을 저장할 변수
		 * @return 역행렬 계산 및 저장 성공 여부
		 */
		static bool TryInverse3DAffine(const Matrix4x4& input, Matrix4x4& result) noexcept
			requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 4행 4열 행렬의 16개 원소 데이터.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, std::array<I32, 16>, DirectX::XMFLOAT4X4> value;
	};

	extern template class Matrix4x4<I32>;
	extern template class Matrix4x4<F32>;
}
