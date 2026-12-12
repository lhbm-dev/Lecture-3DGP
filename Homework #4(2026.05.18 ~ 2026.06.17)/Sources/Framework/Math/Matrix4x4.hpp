#pragma once

#include <array>
#include <compare>
#include <concepts>
#include <cstddef>
#include <limits>
#include <string>
#include <string_view>
#include <type_traits>

#include <directxmath/DirectXMath.h>

#include "Vector3D.hpp"
#include "Vector4D.hpp"

#include "../Core/Common.hpp"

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
		 * @brief `Matrix4x4` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param value 값
		 */
		explicit Matrix4x4(TScalar value) noexcept;
		/**
		 * @brief `Matrix4x4` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] values `values`
		 */
		explicit Matrix4x4(const TScalar values[16]) noexcept;
		/**
		 * @brief `Matrix4x4` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param m00 `m00`
		 * @param m01 `m01`
		 * @param m02 `m02`
		 * @param m03 `m03`
		 * @param m10 `m10`
		 * @param m11 `m11`
		 * @param m12 `m12`
		 * @param m13 `m13`
		 * @param m20 `m20`
		 * @param m21 `m21`
		 * @param m22 `m22`
		 * @param m23 `m23`
		 * @param m30 `m30`
		 * @param m31 `m31`
		 * @param m32 `m32`
		 * @param m33 `m33`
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
		 * @brief `Matrix4x4` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param matrix 행렬
		 */
		explicit Matrix4x4(DirectX::XMMATRIX matrix) noexcept requires std::same_as<TScalar, F32>;

		Matrix4x4(const Matrix4x4& other) noexcept;
		Matrix4x4& operator=(const Matrix4x4& other) noexcept;

		Matrix4x4(Matrix4x4&& other) noexcept;
		Matrix4x4& operator=(Matrix4x4&& other) noexcept;

		[[nodiscard]] TScalar& operator[](size_t index) noexcept;
		[[nodiscard]] TScalar operator[](size_t index) const noexcept;

		[[nodiscard]] Matrix4x4 operator*(const Matrix4x4& other) const noexcept;

		Matrix4x4& operator*=(const Matrix4x4& other) noexcept;

		[[nodiscard]] bool operator==(const Matrix4x4& other) const noexcept;
		[[nodiscard]] bool operator!=(const Matrix4x4& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const Matrix4x4& other) const noexcept;

		/**
		 * @brief 행을 반환합니다.
		 * @param index 인덱스
		 * @return 행
		 */
		[[nodiscard]] Vector4D<TScalar> GetRow(USize index) const noexcept;

		/**
		 * @brief 행을 지정합니다.
		 * @param index 인덱스
		 * @param[in] row 행
		 */
		void SetRow(USize index, const Vector4D<TScalar>& row) noexcept;

		/**
		 * @brief 열을 반환합니다.
		 * @param index 인덱스
		 * @return 열
		 */
		[[nodiscard]] Vector4D<TScalar> GetColumn(USize index) const noexcept;

		/**
		 * @brief 열을 지정합니다.
		 * @param index 인덱스
		 * @param[in] column 열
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
		 * @brief 월드 위치를 반환합니다.
		 * @return 월드 위치
		 */
		[[nodiscard]] Vector3D<TScalar> GetWorldPosition() const noexcept;

		/**
		 * @brief 회전을 반환합니다.
		 * @return 회전
		 */
		[[nodiscard]] Quaternion<TScalar> GetRotation() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 스케일을 반환합니다.
		 * @return 스케일
		 */
		[[nodiscard]] Vector3D<F32> GetScale() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 근사한 월드 축척을 반환합니다.
		 * @return 근사한 월드 축척
		 */
		[[nodiscard]] Vector3D<F32> GetLossyScale() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 전방을 반환합니다.
		 * @return 전방
		 */
		[[nodiscard]] Vector3D<F32> GetForward() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 위쪽을 반환합니다.
		 * @return 위쪽
		 */
		[[nodiscard]] Vector3D<F32> GetUp() const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 오른쪽을 반환합니다.
		 * @return 오른쪽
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
		 * @param[in] point 점
		 * @return 해당 행렬의 아핀 변환을 적용한 점
		 */
		[[nodiscard]] Vector3D<TScalar> MultiplyPoint3x4(const Vector3D<TScalar>& point) const noexcept;

		/**
		 * @brief 해당 행렬로 입력 점을 변환합니다.
		 * @param[in] point 점
		 * @return 해당 행렬로 변환한 점
		 */
		[[nodiscard]] Vector3D<F32> MultiplyPoint(const Vector3D<F32>& point) const noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 평행 이동 성분을 제외하고 해당 행렬로 입력 벡터를 변환합니다.
		 * @param[in] vector 벡터
		 * @return 평행 이동 성분을 제외하고 해당 행렬로 변환한 벡터
		 */
		[[nodiscard]] Vector3D<TScalar> MultiplyVector(const Vector3D<TScalar>& vector) const noexcept;

		/**
		 * @brief 해당 행렬을 위치·회전·크기로 분해합니다.
		 * @param position 분해한 평행이동을 받을 변수
		 * @param rotation 분해한 회전을 받을 변수
		 * @param scale 분해한 축별 배율을 받을 변수
		 * @return 행렬의 평행이동·회전·크기 분해 가능 여부
		 */
		[[nodiscard]] bool TryDecompose(Vector3D<F32>& position, Quaternion<TScalar>& rotation, Vector3D<F32>& scale)
			const noexcept requires std::same_as<TScalar, F32>;

		/**
		 * @brief 해당 행렬의 역행렬을 구해 출력 인자에 저장합니다.
		 * @param result 결과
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
		 * @brief 항등 상태에 해당하는지 확인합니다.
		 * @param epsilon 비교 시 허용할 오차
		 * @return 허용 오차를 적용한 항등행렬 여부
		 */
		[[nodiscard]] bool IsIdentity(F32 epsilon = std::numeric_limits<F32>::epsilon()) const noexcept;

		/**
		 * @brief 변환을 적용하지 않는 항등 값을 반환합니다.
		 * @return 항등
		 */
		[[nodiscard]] static Matrix4x4 GetIdentity() noexcept;

		/**
		 * @brief 모든 성분이 0인 값을 반환합니다.
		 * @return `Zero`
		 */
		[[nodiscard]] static Matrix4x4 GetZero() noexcept;

		/**
		 * @brief 지정한 행렬을 다이렉트엑스 수학 연산에 사용할 형식으로 불러옵니다.
		 * @param[in] matrix 변환할 원본 행렬
		 * @return 다이렉트엑스 수학 연산에 사용할 행렬
		 */
		[[nodiscard]] static DirectX::XMMATRIX Load(const Matrix4x4& matrix) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief `Matrix4x4`를 저장합니다.
		 * @param destination 결과를 저장할 대상
		 * @param source 연산에 사용할 원본 데이터
		 */
		static void Store(Matrix4x4& destination, DirectX::XMMATRIX source) noexcept requires std::same_as<TScalar, F32>
		;

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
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
		 * @param fovYDegrees 시야각 도 단위의 와이축 각도
		 * @param aspect 종횡비
		 * @param nearZ 카메라의 근평면 거리
		 * @param farZ 카메라의 원평면 거리
		 * @return 지정한 시야각과 절두체 범위에 대한 원근 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Perspective(F32 fovYDegrees, F32 aspect, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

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
		[[nodiscard]] static Matrix4x4 Frustum(F32 left, F32 right, F32 bottom, F32 top, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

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
		[[nodiscard]] static Matrix4x4 Ortho(F32 left, F32 right, F32 bottom, F32 top, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 지정한 범위에 대한 직교 투영 행렬을 구성합니다.
		 * @param width 너비
		 * @param height 높이
		 * @param nearZ 카메라의 근평면 거리
		 * @param farZ 카메라의 원평면 거리
		 * @return 지정한 범위에 대한 직교 투영 행렬
		 */
		[[nodiscard]] static Matrix4x4 Ortho(F32 width, F32 height, F32 nearZ, F32 farZ) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief 3차원 아핀 변환의 역행렬을 구해 출력 인자에 저장합니다.
		 * @param[in] input 역변환을 구할 3차원 아핀 변환 행렬
		 * @param result 계산한 역행렬을 받을 변수
		 * @return 지정한 행렬의 역행렬 계산 및 저장 성공 여부
		 */
		static bool TryInverse3DAffine(const Matrix4x4& input, Matrix4x4& result) noexcept
			requires std::same_as<TScalar, F32>;

		/**
		 * @brief `Serialize`를 처리합니다.
		 * @return 해당 값을 직렬화한 문자열
		 */
		[[nodiscard]] std::string Serialize() const;

		/**
		 * @brief `Deserialize`를 처리합니다.
		 * @param text 텍스트
		 * @return 입력 데이터에서 해당 값을 역직렬화했는지 여부
		 */
		[[nodiscard]] bool Deserialize(std::string_view text) noexcept;

	private:
		/**
		 * @brief 값 목록.
		 */
		std::conditional_t<std::same_as<TScalar, I32>, std::array<I32, 16>, DirectX::XMFLOAT4X4> value;
	};

	extern template class Matrix4x4<I32>;
	extern template class Matrix4x4<F32>;
}
