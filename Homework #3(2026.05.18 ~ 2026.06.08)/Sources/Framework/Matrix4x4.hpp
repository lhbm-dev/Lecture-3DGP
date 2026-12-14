/**
 * @file
 * @brief 4행 4열 변환 행렬 클래스 `Matrix4x4`를 선언합니다.
 */

#pragma once

#include <cstddef>
#include <iostream>

#include "MathF.hpp"

namespace TUK
{
	class Quaternion;
	class Vector3D;
	class Vector4D;

	/**
	 * @class Matrix4x4
	 * @brief 4차원 행렬 연산과 공간 변환 기능을 제공합니다.
	 */
	class Matrix4x4 : public DirectX::XMFLOAT4X4
	{
	public:
		Matrix4x4() noexcept;
		/**
		 * @brief 행렬의 모든 원소를 동일한 값으로 초기화합니다.
		 * @param[in] value 모든 원소에 채울 스칼라 값
		 */
		explicit Matrix4x4(float value) noexcept;
		/**
		 * @brief 행 우선 순서의 16개 원소 배열로부터 행렬을 초기화합니다.
		 * @param[in] values 행 우선 순서의 16개 실수 원소 배열
		 */
		explicit Matrix4x4(const float values[16]) noexcept;
		/**
		 * @brief 행 우선 순서로 전달된 16개의 원소 값으로 행렬을 초기화합니다.
		 * @param[in] m00 0행 0열 원소 값
		 * @param[in] m01 0행 1열 원소 값
		 * @param[in] m02 0행 2열 원소 값
		 * @param[in] m03 0행 3열 원소 값
		 * @param[in] m10 1행 0열 원소 값
		 * @param[in] m11 1행 1열 원소 값
		 * @param[in] m12 1행 2열 원소 값
		 * @param[in] m13 1행 3열 원소 값
		 * @param[in] m20 2행 0열 원소 값
		 * @param[in] m21 2행 1열 원소 값
		 * @param[in] m22 2행 2열 원소 값
		 * @param[in] m23 2행 3열 원소 값
		 * @param[in] m30 3행 0열 원소 값
		 * @param[in] m31 3행 1열 원소 값
		 * @param[in] m32 3행 2열 원소 값
		 * @param[in] m33 3행 3열 원소 값
		 */
		explicit Matrix4x4(
			float m00,
			float m01,
			float m02,
			float m03,
			float m10,
			float m11,
			float m12,
			float m13,
			float m20,
			float m21,
			float m22,
			float m23,
			float m30,
			float m31,
			float m32,
			float m33) noexcept;
		/**
		 * @brief DirectXMath 4x4 행렬에서 성분을 복사해 행렬을 초기화합니다.
		 * @param[in] matrix 복사할 DirectXMath 행렬
		 */
		explicit Matrix4x4(DirectX::XMMATRIX matrix) noexcept;

		Matrix4x4(const Matrix4x4& other) noexcept;
		Matrix4x4& operator=(const Matrix4x4& other) noexcept;

		Matrix4x4(Matrix4x4&& other) noexcept;
		Matrix4x4& operator=(Matrix4x4&& other) noexcept;

		[[nodiscard]] Matrix4x4 operator*(const Matrix4x4& other) const noexcept;

		Matrix4x4& operator*=(const Matrix4x4& other) noexcept;

		[[nodiscard]] bool operator==(const Matrix4x4& other) const noexcept;
		[[nodiscard]] bool operator!=(const Matrix4x4& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Matrix4x4& other) const noexcept;

		[[nodiscard]] float& operator[](size_t newIndex) noexcept;
		[[nodiscard]] float operator[](size_t newIndex) const noexcept;

		/**
		 * @brief 해당 행렬의 행렬식을 계산합니다.
		 * @return 해당 행렬의 행렬식
		 */
		[[nodiscard]] float GetDeterminant() const noexcept;

		/**
		 * @brief 행과 열을 서로 바꾼 행렬을 반환합니다.
		 * @return 해당 행렬의 전치 행렬
		 */
		[[nodiscard]] Matrix4x4 GetTranspose() const noexcept;

		/**
		 * @brief 해당 행렬의 역행렬을 계산합니다.
		 * @return 해당 행렬을 역변환하는 행렬
		 */
		[[nodiscard]] Matrix4x4 GetInverse() const noexcept;

		/**
		 * @brief 해당 행렬의 역행렬을 구해 출력 인자에 저장합니다.
		 * @param[out] newResult 계산된 역행렬을 저장할 변수
		 * @return 역행렬 계산 및 출력 인자 저장 성공 여부
		 */
		bool TryGetInverse(Matrix4x4& newResult) const noexcept;

		/**
		 * @brief 해당 행렬의 역행렬을 구할 수 있는지 확인합니다.
		 * @return 해당 행렬의 가역 여부
		 */
		[[nodiscard]] bool CanInverse() const noexcept;

		/**
		 * @brief 해당 행렬의 아핀 변환을 입력 점에 적용합니다.
		 * @param[in] point 점
		 * @return 해당 행렬의 아핀 변환을 적용한 점
		 */
		[[nodiscard]] Vector3D MultiplyPoint3x4(const Vector3D& point) const noexcept;

		/**
		 * @brief 해당 행렬로 입력 점을 변환합니다.
		 * @param[in] point 점
		 * @return 해당 행렬로 변환한 점
		 */
		[[nodiscard]] Vector3D MultiplyPoint(const Vector3D& point) const noexcept;

		/**
		 * @brief 평행 이동 성분을 제외하고 해당 행렬로 입력 벡터를 변환합니다.
		 * @param[in] vector 벡터
		 * @return 평행 이동 성분을 제외하고 해당 행렬로 변환한 벡터
		 */
		[[nodiscard]] Vector3D MultiplyVector(const Vector3D& vector) const noexcept;

		/**
		 * @brief 행렬에서 추출한 월드 위치 성분을 반환합니다.
		 * @return 행렬의 평행이동 성분으로 구한 월드 위치
		 */
		[[nodiscard]] Vector3D GetWorldPosition() const noexcept;

		/**
		 * @brief 행렬에서 추출한 양수 크기 배율을 반환합니다.
		 * @return 각 기저 축의 크기 배율 벡터
		 */
		[[nodiscard]] Vector3D GetScale() const noexcept;

		/**
		 * @brief 전단이나 음수 스케일을 포함한 근사 월드 스케일을 반환합니다.
		 * @return 부호가 반영된 근사 축별 크기 배율
		 */
		[[nodiscard]] Vector3D GetLossyScale() const noexcept;

		/**
		 * @brief 행렬 기준 전방(+Z) 단위 방향 벡터를 반환합니다.
		 * @return 정규화된 전방 방향 벡터
		 */
		[[nodiscard]] Vector3D GetForward() const noexcept;

		/**
		 * @brief 행렬 기준 위쪽(+Y) 단위 방향 벡터를 반환합니다.
		 * @return 정규화된 위쪽 방향 벡터
		 */
		[[nodiscard]] Vector3D GetUp() const noexcept;

		/**
		 * @brief 행렬 기준 오른쪽(+X) 단위 방향 벡터를 반환합니다.
		 * @return 정규화된 오른쪽 방향 벡터
		 */
		[[nodiscard]] Vector3D GetRight() const noexcept;

		/**
		 * @brief 지정한 인덱스의 행 벡터를 반환합니다.
		 * @param[in] newIndex 조회할 행 인덱스 (0~3)
		 * @return 지정한 행의 4차원 벡터
		 */
		[[nodiscard]] Vector4D GetRow(std::size_t newIndex) const noexcept;

		/**
		 * @brief 지정한 인덱스의 열 벡터를 반환합니다.
		 * @param[in] newIndex 조회할 열 인덱스 (0~3)
		 * @return 지정한 열의 4차원 벡터
		 */
		[[nodiscard]] Vector4D GetColumn(std::size_t newIndex) const noexcept;

		/**
		 * @brief 지정한 인덱스의 행 벡터를 설정합니다.
		 * @param[in] newIndex 설정할 행 인덱스 (0~3)
		 * @param[in] row 설정할 행 벡터 값
		 */
		void SetRow(std::size_t newIndex, const Vector4D& row) noexcept;

		/**
		 * @brief 지정한 인덱스의 열 벡터를 설정합니다.
		 * @param[in] newIndex 설정할 열 인덱스 (0~3)
		 * @param[in] column 설정할 열 벡터 값
		 */
		void SetColumn(std::size_t newIndex, const Vector4D& column) noexcept;

		/**
		 * @brief 행렬에서 추출한 회전 성분을 사원수로 반환합니다.
		 * @return 행렬에서 추출한 회전 사원수
		 */
		[[nodiscard]] Quaternion GetRotation() const noexcept;

		/**
		 * @brief 이동·회전·스케일 변환 행렬로 유효한지 확인합니다.
		 * @return 이동·회전·크기 변환으로 분해 가능한지 여부
		 */
		[[nodiscard]] bool IsValidTRS() const noexcept;

		/**
		 * @brief 허용 오차 범위 내에서 항등 행렬인지 확인합니다.
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 항등 행렬 여부
		 */
		[[nodiscard]] bool IsIdentity(float epsilon = Mathf::Epsilon) const noexcept;

		/**
		 * @brief 허용 오차 안에서 두 행렬이 같은지 확인합니다.
		 * @param[in] newLhs 왼쪽 피연산자
		 * @param[in] newRhs 오른쪽 피연산자
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Matrix4x4& newLhs,
			const Matrix4x4& newRhs,
			float            epsilon = Mathf::Epsilon) noexcept;

		/**
		 * @brief 지정한 위치·회전·크기로 변환 행렬을 구성합니다.
		 * @param[in] position 행렬에 적용할 평행이동
		 * @param[in] newRotation 행렬에 적용할 회전
		 * @param[in] newScale 행렬에 적용할 축별 크기 배율
		 */
		void SetTRS(const Vector3D& position, const Quaternion& newRotation, const Vector3D& newScale) noexcept;

		/**
		 * @brief 변환을 적용하지 않는 항등 행렬을 반환합니다.
		 * @return 4행 4열 항등 행렬
		 */
		[[nodiscard]] static Matrix4x4 GetIdentity() noexcept;

		/**
		 * @brief 모든 원소가 0인 영행렬을 반환합니다.
		 * @return 4행 4열 영행렬
		 */
		[[nodiscard]] static Matrix4x4 GetZero() noexcept;

		/**
		 * @brief 지정한 이동량으로 평행 이동 행렬을 구성합니다.
		 * @param[in] translation 평행이동
		 * @return 지정한 이동량에 대한 평행 이동 행렬
		 */
		[[nodiscard]] static Matrix4x4 Translate(const Vector3D& translation) noexcept;

		/**
		 * @brief 지정한 회전을 적용하는 변환 행렬을 만듭니다.
		 * @param[in] newRotation 회전
		 * @return 지정한 회전을 적용하는 행렬
		 */
		[[nodiscard]] static Matrix4x4 Rotate(const Quaternion& newRotation) noexcept;

		/**
		 * @brief 지정한 축별 배율을 적용하는 크기 변환 행렬을 만듭니다.
		 * @param[in] newScale 스케일
		 * @return 지정한 축별 배율을 적용하는 행렬
		 */
		[[nodiscard]] static Matrix4x4 Scale(const Vector3D& newScale) noexcept;

		/**
		 * @brief 이동, 회전, 스케일을 하나의 변환 행렬로 합성합니다.
		 * @param[in] translation 평행이동
		 * @param[in] newRotation 회전
		 * @param[in] newScale 스케일
		 * @return 지정한 이동·회전·스케일을 합성한 변환 행렬
		 */
		[[nodiscard]] static Matrix4x4 TRS(
			const Vector3D&   translation,
			const Quaternion& newRotation,
			const Vector3D&   newScale) noexcept;

		/**
		 * @brief 지정한 시점에서 목표 위치를 바라보는 뷰 행렬을 만듭니다.
		 * @param[in] from 카메라의 위치
		 * @param[in] to 카메라가 바라볼 목표 위치
		 * @param[in] up 카메라의 위쪽을 정하는 기준 방향
		 * @return 지정한 시점과 시선으로 월드 좌표를 카메라 공간으로 옮기는 행렬
		 */
		[[nodiscard]] static Matrix4x4 LookAt(const Vector3D& from, const Vector3D& to, const Vector3D& up) noexcept;

		/**
		 * @brief 지정한 시야각과 절두체 범위에 대한 원근 투영 행렬을 구성합니다.
		 * @param[in] fovYDegrees 수직 시야각 (도 단위)
		 * @param[in] aspect 화면 가로세로 종횡비
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 시야각과 절두체 범위에 대한 원근 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Perspective(float fovYDegrees, float aspect, float nearZ, float farZ) noexcept;

		/**
		 * @brief 지정한 경계 좌표에 대한 직교 투영 행렬을 구성합니다.
		 * @param[in] left 투영 영역 왼쪽 경계 좌표
		 * @param[in] right 투영 영역 오른쪽 경계 좌표
		 * @param[in] bottom 투영 영역 아래쪽 경계 좌표
		 * @param[in] top 투영 영역 위쪽 경계 좌표
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 범위에 대한 직교 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Ortho(
			float left,
			float right,
			float bottom,
			float top,
			float nearZ,
			float farZ) noexcept;

		/**
		 * @brief 중심 기준 너비와 높이에 대한 직교 투영 행렬을 구성합니다.
		 * @param[in] width 투영 영역 너비
		 * @param[in] height 투영 영역 높이
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 범위에 대한 직교 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Ortho(float width, float height, float nearZ, float farZ) noexcept;

		/**
		 * @brief 지정한 절두체 경계에 대한 원근 투영 행렬을 구성합니다.
		 * @param[in] left 근평면 왼쪽 경계 좌표
		 * @param[in] right 근평면 오른쪽 경계 좌표
		 * @param[in] bottom 근평면 아래쪽 경계 좌표
		 * @param[in] top 근평면 위쪽 경계 좌표
		 * @param[in] nearZ 카메라의 근평면 거리
		 * @param[in] farZ 카메라의 원평면 거리
		 * @return 지정한 절두체에 대한 원근 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Frustum(
			float left,
			float right,
			float bottom,
			float top,
			float nearZ,
			float farZ) noexcept;

		/**
		 * @brief 3차원 아핀 변환의 역행렬을 구해 출력 인자에 저장합니다.
		 * @param[in] input 역변환을 구할 3차원 아핀 변환 행렬
		 * @param[out] newResult 계산한 역행렬을 저장할 변수
		 * @return 지정한 행렬의 역행렬 계산 및 저장 성공 여부
		 */
		static bool TryInverse3DAffine(const Matrix4x4& input, Matrix4x4& newResult) noexcept;

		/**
		 * @brief 지정한 행렬을 DirectXMath SIMD 행렬 형식으로 불러옵니다.
		 * @param[in] matrix 변환할 원본 행렬
		 * @return DirectXMath 연산에 사용할 행렬
		 */
		[[nodiscard]] static DirectX::XMMATRIX Load(const Matrix4x4& matrix) noexcept;

		/**
		 * @brief DirectXMath SIMD 행렬의 성분을 대상 행렬에 저장합니다.
		 * @param[out] newDestination 결과를 저장할 대상 행렬
		 * @param[in] newSource 저장할 성분이 담긴 DirectXMath 행렬
		 */
		static void Store(Matrix4x4& newDestination, DirectX::XMMATRIX newSource) noexcept;
	};
}
