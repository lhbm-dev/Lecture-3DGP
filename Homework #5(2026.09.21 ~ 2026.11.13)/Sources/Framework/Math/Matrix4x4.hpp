/**
 * @file
 * @brief 4행 4열 변환 행렬 구조체와 행렬 연산 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class Quaternion;

	/**
	 * @class Matrix4x4
	 * @brief 월드·뷰·투영 변환에 사용하는 4행 4열 행렬 연산을 제공합니다.
	 */
	template <Scalarable TScalar>
	class Matrix4x4
	{
	public:
		Matrix4x4() noexcept;

		/**
		 * @brief 행렬의 모든 원소를 동일한 값으로 초기화합니다.
		 * @param[in] value 16개 원소에 공통으로 저장할 스칼라 값
		 */
		explicit Matrix4x4(TScalar value) noexcept;

		/**
		 * @brief 행 우선 순서로 나열된 16개 원소 배열로 행렬을 생성합니다.
		 * @param[in] values 행 우선 16개 원소 배열
		 */
		explicit Matrix4x4(const TScalar values[16]) noexcept;

		/**
		 * @brief 16개의 원소 값을 직접 지정해 4x4 행렬을 생성합니다.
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
		 * @brief DirectXMath SIMD 행렬의 성분을 복사해 4x4 행렬을 생성합니다.
		 * @param[in] matrix 복사할 원본 DirectXMath 행렬
		 */
		explicit Matrix4x4(DirectX::XMMATRIX matrix) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief `DirectX::XMFLOAT4X4` 구조체의 성분을 복사해 4x4 행렬을 생성합니다.
		 * @param[in] source 복사할 원본 `XMFLOAT4X4` 데이터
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
		 * @param[in] index 조회할 행 인덱스(0~3)
		 * @return 지정한 행의 4차원 벡터
		 */
		[[nodiscard]] Vector4D<TScalar> GetRow(USize index) const noexcept;

		/**
		 * @brief 지정한 인덱스의 행에 4차원 벡터 값을 설정합니다.
		 * @param[in] index 수정할 행 인덱스(0~3)
		 * @param[in] row 행에 저장할 4차원 벡터
		 */
		void SetRow(USize index, const Vector4D<TScalar>& row) noexcept;

		/**
		 * @brief 지정한 인덱스의 열 벡터를 반환합니다.
		 * @param[in] index 조회할 열 인덱스(0~3)
		 * @return 지정한 열의 4차원 벡터
		 */
		[[nodiscard]] Vector4D<TScalar> GetColumn(USize index) const noexcept;

		/**
		 * @brief 지정한 인덱스의 열에 4차원 벡터 값을 설정합니다.
		 * @param[in] index 수정할 열 인덱스(0~3)
		 * @param[in] column 열에 저장할 4차원 벡터
		 */
		void SetColumn(USize index, const Vector4D<TScalar>& column) noexcept;

		/**
		 * @brief 해당 행렬의 행렬식을 계산합니다.
		 * @return 해당 행렬의 행렬식
		 */
		[[nodiscard]] F32 GetDeterminant() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 행과 열을 서로 바꾼 행렬을 반환합니다.
		 * @return 해당 행렬의 전치 행렬
		 */
		[[nodiscard]] Matrix4x4 GetTranspose() const noexcept;

		/**
		 * @brief 해당 행렬의 역행렬을 계산합니다.
		 * @return 해당 행렬을 역변환하는 행렬
		 */
		[[nodiscard]] Matrix4x4 GetInverse() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 행렬에서 평행이동(위치) 성분을 추출해 반환합니다.
		 * @return 행렬에 인코딩된 3차원 위치 성분
		 */
		[[nodiscard]] Vector3D<TScalar> GetWorldPosition() const noexcept;

		/**
		 * @brief 행렬에서 회전 성분을 추출해 쿼터니언으로 반환합니다.
		 * @return 행렬의 회전 성분
		 */
		[[nodiscard]] Quaternion<TScalar> GetRotation() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 행렬의 세 기저 축 길이로부터 축별 스케일 크기를 추출합니다.
		 * @return 부호 없는 각 축의 스케일 크기
		 */
		[[nodiscard]] Vector3D<F32> GetScale() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 음수 스케일 반전을 반영해 근사한 월드 스케일을 반환합니다.
		 * @return 부호가 반영된 축별 근사 스케일
		 */
		[[nodiscard]] Vector3D<F32> GetLossyScale() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 변환된 로컬 Z축(전방) 단위 방향 벡터를 반환합니다.
		 * @return 행렬의 전방 방향 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetForward() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 변환된 로컬 Y축(위쪽) 단위 방향 벡터를 반환합니다.
		 * @return 행렬의 위쪽 방향 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetUp() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 변환된 로컬 X축(오른쪽) 단위 방향 벡터를 반환합니다.
		 * @return 행렬의 오른쪽 방향 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetRight() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 위치·회전·크기로 변환 행렬을 구성합니다.
		 * @param[in] position 행렬에 적용할 평행이동
		 * @param[in] rotation 행렬에 적용할 회전
		 * @param[in] scale 행렬에 적용할 축별 크기 배율
		 */
		void SetTRS(
			const Vector3D<F32>&       position,
			const Quaternion<TScalar>& rotation,
			const Vector3D<F32>&       scale) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬의 아핀 변환을 입력 점에 적용합니다.
		 * @param[in] point 변환할 3차원 점 좌표
		 * @return 해당 행렬의 아핀 변환을 적용한 점
		 */
		[[nodiscard]] Vector3D<TScalar> MultiplyPoint3x4(const Vector3D<TScalar>& point) const noexcept;

		/**
		 * @brief 동차 나눗셈을 포함해 해당 행렬로 입력 점을 변환합니다.
		 * @param[in] point 변환할 3차원 점 좌표
		 * @return 해당 행렬로 변환한 점
		 */
		[[nodiscard]] Vector3D<F32> MultiplyPoint(const Vector3D<F32>& point) const noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 평행 이동 성분을 제외하고 해당 행렬로 입력 벡터를 변환합니다.
		 * @param[in] vector 변환할 3차원 방향 벡터
		 * @return 평행 이동 성분을 제외하고 해당 행렬로 변환한 벡터
		 */
		[[nodiscard]] Vector3D<TScalar> MultiplyVector(const Vector3D<TScalar>& vector) const noexcept;

		/**
		 * @brief 해당 행렬을 위치·회전·크기로 분해합니다.
		 * @param[out] position 분해한 평행이동을 받을 변수
		 * @param[out] rotation 분해한 회전을 받을 변수
		 * @param[out] scale 분해한 축별 배율을 받을 변수
		 * @return 행렬의 평행이동·회전·크기 분해 가능 여부
		 */
		[[nodiscard]] bool TryDecompose(Vector3D<F32>& position, Quaternion<TScalar>& rotation, Vector3D<F32>& scale)
			const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬의 역행렬을 구해 출력 인자에 저장합니다.
		 * @param[out] result 계산된 역행렬을 저장할 출력 변수
		 * @return 역행렬 계산 및 출력 인자 저장 성공 여부
		 */
		bool TryGetInverse(Matrix4x4& result) const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬의 역행렬을 구할 수 있는지 확인합니다.
		 * @return 해당 행렬의 가역 여부
		 */
		[[nodiscard]] bool CanInverse() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 이동·회전·스케일 변환 행렬로 유효한지 확인합니다.
		 * @return 이동·회전·크기 변환으로 분해 가능한지 여부
		 */
		[[nodiscard]] bool IsValidTRS() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬이 허용 오차 범위에서 항등행렬인지 확인합니다.
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 항등행렬 여부
		 */
		[[nodiscard]] bool IsIdentity(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 변환을 적용하지 않는 항등행렬을 반환합니다.
		 * @return 단위 항등행렬
		 */
		[[nodiscard]] static Matrix4x4 GetIdentity() noexcept;

		/**
		 * @brief 모든 원소가 0인 영행렬을 반환합니다.
		 * @return 모든 원소가 0인 행렬
		 */
		[[nodiscard]] static Matrix4x4 GetZero() noexcept;

		/**
		 * @brief 지정한 행렬을 DirectXMath 수학 연산에 사용할 형식으로 불러옵니다.
		 * @param[in] matrix 변환할 원본 행렬
		 * @return DirectXMath 수학 연산에 사용할 행렬
		 */
		[[nodiscard]] static DirectX::XMMATRIX Load(const Matrix4x4& matrix) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief DirectXMath SIMD 행렬의 성분을 대상 4x4 행렬에 저장합니다.
		 * @param[out] destination 결과를 저장할 대상 행렬
		 * @param[in] source 저장할 성분을 담은 DirectXMath 행렬
		 */
		static void Store(Matrix4x4& destination, DirectX::XMMATRIX source) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 허용 오차 안에서 두 행렬이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Matrix4x4& lhs,
			const Matrix4x4& rhs,
			F32              epsilon = std::numeric_limits<F32>::epsilon()) noexcept;

		/**
		 * @brief 지정한 이동량으로 평행 이동 행렬을 구성합니다.
		 * @param[in] translation 평행이동
		 * @return 지정한 이동량에 대한 평행 이동 행렬
		 */
		[[nodiscard]] static Matrix4x4 Translate(const Vector3D<TScalar>& translation) noexcept;

		/**
		 * @brief 지정한 회전을 적용하는 변환 행렬을 만듭니다.
		 * @param[in] rotation 행렬에 적용할 회전
		 * @return 지정한 회전을 적용하는 행렬
		 */
		[[nodiscard]] static Matrix4x4 Rotate(const Quaternion<TScalar>& rotation) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 축별 배율을 적용하는 크기 변환 행렬을 만듭니다.
		 * @param[in] scale 각 축에 적용할 크기 배율
		 * @return 지정한 축별 배율을 적용하는 행렬
		 */
		[[nodiscard]] static Matrix4x4 Scale(const Vector3D<TScalar>& scale) noexcept;

		/**
		 * @brief 이동, 회전, 스케일을 하나의 변환 행렬로 합성합니다.
		 * @param[in] translation 평행이동
		 * @param[in] rotation 회전
		 * @param[in] scale 스케일
		 * @return 지정한 이동·회전·스케일을 합성한 변환 행렬
		 */
		[[nodiscard]] static Matrix4x4 TRS(
			const Vector3D<F32>&       translation,
			const Quaternion<TScalar>& rotation,
			const Vector3D<F32>&       scale) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 시점에서 목표 위치를 바라보는 뷰 행렬을 만듭니다.
		 * @param[in] from 카메라의 위치
		 * @param[in] to 카메라가 바라볼 위치
		 * @param[in] up 카메라의 위쪽을 정하는 기준 방향
		 * @return 지정한 시점과 시선으로 월드 좌표를 카메라 공간으로 옮기는 행렬
		 */
		[[nodiscard]] static Matrix4x4 LookAt(
			const Vector3D<F32>& from,
			const Vector3D<F32>& to,
			const Vector3D<F32>& up) noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 시야각과 절두체 범위에 대한 원근 투영 행렬을 구성합니다.
		 * @param[in] fovYDegrees 도 단위의 수직 시야각
		 * @param[in] aspect 화면 가로 세로 종횡비
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 시야각과 절두체 범위에 대한 원근 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Perspective(F32 fovYDegrees, F32 aspect, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 비대칭 절두체 경계를 기준으로 원근 투영 행렬을 구성합니다.
		 * @param[in] left 근평면 왼쪽 경계 좌표
		 * @param[in] right 근평면 오른쪽 경계 좌표
		 * @param[in] bottom 근평면 아래쪽 경계 좌표
		 * @param[in] top 근평면 위쪽 경계 좌표
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 절두체에 대한 원근 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Frustum(F32 left, F32 right, F32 bottom, F32 top, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 비대칭 경계를 기준으로 직교 투영 행렬을 구성합니다.
		 * @param[in] left 투영 영역 왼쪽 경계 좌표
		 * @param[in] right 투영 영역 오른쪽 경계 좌표
		 * @param[in] bottom 투영 영역 아래쪽 경계 좌표
		 * @param[in] top 투영 영역 위쪽 경계 좌표
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 범위에 대한 직교 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Ortho(F32 left, F32 right, F32 bottom, F32 top, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 너비와 높이를 기준으로 중심 대칭 직교 투영 행렬을 구성합니다.
		 * @param[in] width 투영 영역의 전체 너비
		 * @param[in] height 투영 영역의 전체 높이
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 범위에 대한 직교 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Ortho(F32 width, F32 height, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 3차원 아핀 변환의 역행렬을 구해 출력 인자에 저장합니다.
		 * @param[in] input 역변환을 구할 3차원 아핀 변환 행렬
		 * @param[out] result 계산한 역행렬을 받을 변수
		 * @return 지정한 행렬의 역행렬 계산 및 저장 성공 여부
		 */
		static bool TryInverse3DAffine(const Matrix4x4& input, Matrix4x4& result) noexcept
			requires std::same_as<TScalar, F32>;

	private:
		/**
		 * @brief 16개의 행렬 원소를 보관하는 내부 데이터.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, std::array<I32, 16>, DirectX::XMFLOAT4X4> value;
	};

	extern template class Matrix4x4<I32>;
	extern template class Matrix4x4<F32>;
}
