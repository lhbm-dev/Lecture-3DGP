/**
 * @file
 * @brief 4x4 행렬 연산과 공간·뷰·투영 변환 행렬 생성을 제공하는 행렬 클래스를 선언합니다.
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
		 * @brief 모든 원소를 동일한 값으로 채워 행렬을 초기화합니다.
		 * @param value 각 원소에 저장할 값
		 */
		explicit Matrix4x4(float value) noexcept;
		/**
		 * @brief 연속된 16개 실수 배열에서 행렬 원소를 읽어 초기화합니다.
		 * @param[in] values 행 우선 순서의 16개 행렬 원소 배열
		 */
		explicit Matrix4x4(const float values[16]) noexcept;
		/**
		 * @brief 지정한 16개 원소 값으로 행렬을 초기화합니다.
		 * @param m00 0행 0열 원소
		 * @param m01 0행 1열 원소
		 * @param m02 0행 2열 원소
		 * @param m03 0행 3열 원소
		 * @param m10 1행 0열 원소
		 * @param m11 1행 1열 원소
		 * @param m12 1행 2열 원소
		 * @param m13 1행 3열 원소
		 * @param m20 2행 0열 원소
		 * @param m21 2행 1열 원소
		 * @param m22 2행 2열 원소
		 * @param m23 2행 3열 원소
		 * @param m30 3행 0열 원소
		 * @param m31 3행 1열 원소
		 * @param m32 3행 2열 원소
		 * @param m33 3행 3열 원소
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
		 * @brief DirectXMath SIMD 행렬의 원소로 행렬을 초기화합니다.
		 * @param matrix 복사에 사용할 SIMD 행렬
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
		 * @param[out] newResult 계산된 역행렬을 저장할 대상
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
		 * @brief 월드 위치를 반환합니다.
		 * @return 월드 위치
		 */
		[[nodiscard]] Vector3D GetWorldPosition() const noexcept;

		/**
		 * @brief 스케일을 반환합니다.
		 * @return 스케일
		 */
		[[nodiscard]] Vector3D GetScale() const noexcept;

		/**
		 * @brief 근사한 월드 축척을 반환합니다.
		 * @return 근사한 월드 축척
		 */
		[[nodiscard]] Vector3D GetLossyScale() const noexcept;

		/**
		 * @brief 전방을 반환합니다.
		 * @return 전방
		 */
		[[nodiscard]] Vector3D GetForward() const noexcept;

		/**
		 * @brief 위쪽을 반환합니다.
		 * @return 위쪽
		 */
		[[nodiscard]] Vector3D GetUp() const noexcept;

		/**
		 * @brief 오른쪽을 반환합니다.
		 * @return 오른쪽
		 */
		[[nodiscard]] Vector3D GetRight() const noexcept;

		/**
		 * @brief 행을 반환합니다.
		 * @param newIndex 인덱스
		 * @return 행
		 */
		[[nodiscard]] Vector4D GetRow(std::size_t newIndex) const noexcept;

		/**
		 * @brief 열을 반환합니다.
		 * @param newIndex 인덱스
		 * @return 열
		 */
		[[nodiscard]] Vector4D GetColumn(std::size_t newIndex) const noexcept;

		/**
		 * @brief 행을 지정합니다.
		 * @param newIndex 인덱스
		 * @param[in] row 행
		 */
		void SetRow(std::size_t newIndex, const Vector4D& row) noexcept;

		/**
		 * @brief 열을 지정합니다.
		 * @param newIndex 인덱스
		 * @param[in] column 열
		 */
		void SetColumn(std::size_t newIndex, const Vector4D& column) noexcept;

		/**
		 * @brief 회전을 반환합니다.
		 * @return 회전
		 */
		[[nodiscard]] Quaternion GetRotation() const noexcept;

		/**
		 * @brief 이동·회전·스케일 변환 행렬로 유효한지 확인합니다.
		 * @return 이동·회전·크기 변환으로 분해 가능한지 여부
		 */
		[[nodiscard]] bool IsValidTRS() const noexcept;

		/**
		 * @brief 항등 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 항등행렬 여부
		 */
		[[nodiscard]] bool IsIdentity(float epsilon = Mathf::Epsilon) const noexcept;

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] newLhs 왼쪽 피연산자
		 * @param[in] newRhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 입력의 허용 오차 내 일치 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const Matrix4x4& newLhs,
			const Matrix4x4& newRhs,
			float            epsilon = Mathf::Epsilon) noexcept;

		/**
		 * @brief 지정한 위치·회전·크기로 변환 행렬을 구성합니다.
		 * @param[in] position 위치
		 * @param[in] newRotation 회전
		 * @param[in] newScale 스케일
		 */
		void SetTRS(const Vector3D& position, const Quaternion& newRotation, const Vector3D& newScale) noexcept;

		/**
		 * @brief 변환을 적용하지 않는 항등 행렬을 반환합니다.
		 * @return 항등 행렬
		 */
		[[nodiscard]] static Matrix4x4 GetIdentity() noexcept;

		/**
		 * @brief 모든 성분이 0인 영행렬을 반환합니다.
		 * @return 모든 성분이 0인 영행렬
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
		 * @param[in] from 카메라의 월드 공간 위치
		 * @param[in] to 카메라가 바라보는 목표 위치
		 * @param[in] up 위쪽 방향 기준 벡터
		 * @return 지정한 시점과 시선으로 월드 좌표를 카메라 공간으로 옮기는 행렬
		 */
		[[nodiscard]] static Matrix4x4 LookAt(const Vector3D& from, const Vector3D& to, const Vector3D& up) noexcept;

		/**
		 * @brief 지정한 시야각과 절두체 범위에 대한 원근 투영 행렬을 구성합니다.
		 * @param fovYDegrees 도 단위의 수직(Y축) 시야각
		 * @param aspect 종횡비
		 * @param nearZ 카메라의 근평면 거리
		 * @param farZ 카메라의 원평면 거리
		 * @return 지정한 시야각과 절두체 범위에 대한 원근 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Perspective(float fovYDegrees, float aspect, float nearZ, float farZ) noexcept;

		/**
		 * @brief 지정한 범위에 대한 직교 투영 행렬을 구성합니다.
		 * @param left 왼쪽
		 * @param right 오른쪽
		 * @param bottom 아래쪽
		 * @param top 위쪽
		 * @param nearZ 카메라의 근평면 거리
		 * @param farZ 카메라의 원평면 거리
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
		 * @brief 지정한 범위에 대한 직교 투영 행렬을 구성합니다.
		 * @param width 너비
		 * @param height 높이
		 * @param nearZ 카메라의 근평면 거리
		 * @param farZ 카메라의 원평면 거리
		 * @return 지정한 범위에 대한 직교 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Ortho(float width, float height, float nearZ, float farZ) noexcept;

		/**
		 * @brief 지정한 절두체에 대한 원근 투영 행렬을 구성합니다.
		 * @param left 왼쪽
		 * @param right 오른쪽
		 * @param bottom 아래쪽
		 * @param top 위쪽
		 * @param nearZ 카메라의 근평면 거리
		 * @param farZ 카메라의 원평면 거리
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
		 * @param[in] input 역행렬을 계산할 입력 아핀 변환 행렬
		 * @param[out] newResult 계산된 역행렬을 저장할 대상
		 * @return 지정한 행렬의 역행렬 계산 및 저장 성공 여부
		 */
		static bool TryInverse3DAffine(const Matrix4x4& input, Matrix4x4& newResult) noexcept;

		/**
		 * @brief 지정한 행렬을 DirectXMath SIMD 연산용 형식으로 불러옵니다.
		 * @param[in] matrix 변환할 4x4 행렬
		 * @return DirectXMath SIMD 행렬
		 */
		[[nodiscard]] static DirectX::XMMATRIX Load(const Matrix4x4& matrix) noexcept;

		/**
		 * @brief DirectXMath SIMD 행렬의 원소를 대상 행렬에 저장합니다.
		 * @param[out] newDestination 결과를 저장할 대상 행렬
		 * @param newSource 저장할 DirectXMath SIMD 행렬
		 */
		static void Store(Matrix4x4& newDestination, DirectX::XMMATRIX newSource) noexcept;
	};
}
