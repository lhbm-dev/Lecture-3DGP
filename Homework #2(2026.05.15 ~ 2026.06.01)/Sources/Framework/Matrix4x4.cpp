/**
 * @file
 * @brief 4x4 행렬의 변환 연산, 분해 및 뷰·투영 행렬 생성을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Matrix4x4.hpp"

#include "Quaternion.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	Matrix4x4::Matrix4x4() noexcept
	{
		Store(*this, DirectX::XMMatrixIdentity());
	}

	Matrix4x4::Matrix4x4(float value) noexcept
		: DirectX::XMFLOAT4X4(
			  value,
			  0.0f,
			  0.0f,
			  0.0f,
			  0.0f,
			  value,
			  0.0f,
			  0.0f,
			  0.0f,
			  0.0f,
			  value,
			  0.0f,
			  0.0f,
			  0.0f,
			  0.0f,
			  value)
	{
	}

	Matrix4x4::Matrix4x4(const float values[16]) noexcept
		: DirectX::XMFLOAT4X4(
			  values[0],
			  values[1],
			  values[2],
			  values[3],
			  values[4],
			  values[5],
			  values[6],
			  values[7],
			  values[8],
			  values[9],
			  values[10],
			  values[11],
			  values[12],
			  values[13],
			  values[14],
			  values[15])
	{
	}

	Matrix4x4::Matrix4x4(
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
		float m33) noexcept
		: DirectX::XMFLOAT4X4(m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33)
	{
	}

	Matrix4x4::Matrix4x4(DirectX::XMMATRIX matrix) noexcept
	{
		Store(*this, matrix);
	}

	Matrix4x4::Matrix4x4(const Matrix4x4& other) noexcept
		: DirectX::XMFLOAT4X4(other)
	{
	}

	Matrix4x4::Matrix4x4(Matrix4x4&& other) noexcept
		: DirectX::XMFLOAT4X4(other)
	{
	}

	Matrix4x4 Matrix4x4::operator*(const Matrix4x4& other) const noexcept
	{
		return Matrix4x4(DirectX::XMMatrixMultiply(Load(*this), Load(other)));
	}

	Matrix4x4& Matrix4x4::operator*=(const Matrix4x4& other) noexcept
	{
		Store(*this, DirectX::XMMatrixMultiply(Load(*this), Load(other)));
		return *this;
	}

	Matrix4x4& Matrix4x4::operator=(const Matrix4x4& other) noexcept
	{
		const float* source{ &other._11 };
		float*       destination{ &_11 };
		for (size_t index{ 0 }; index < 16; ++index)
		{
			destination[index] = source[index];
		}

		return *this;
	}

	Matrix4x4& Matrix4x4::operator=(Matrix4x4&& other) noexcept
	{
		return *this = other;
	}

	bool Matrix4x4::operator==(const Matrix4x4& other) const noexcept
	{
		return (*this <=> other) == std::partial_ordering::equivalent;
	}

	bool Matrix4x4::operator!=(const Matrix4x4& other) const noexcept
	{
		return !(*this == other);
	}

	std::partial_ordering Matrix4x4::operator<=>(const Matrix4x4& other) const noexcept
	{
		const float* lhs{ &_11 };
		const float* rhs{ &other._11 };
		for (size_t index{ 0 }; index < 16; ++index)
		{
			if (const std::partial_ordering order{ lhs[index] <=> rhs[index] }; order != 0)
			{
				return order;
			}
		}

		return std::partial_ordering::equivalent;
	}

	float Matrix4x4::operator[](size_t newIndex) const noexcept
	{
		return (&_11)[newIndex];
	}

	float& Matrix4x4::operator[](size_t newIndex) noexcept
	{
		return (&_11)[newIndex];
	}

	float Matrix4x4::GetDeterminant() const noexcept
	{
		return DirectX::XMVectorGetX(DirectX::XMMatrixDeterminant(Load(*this)));
	}

	Matrix4x4 Matrix4x4::GetTranspose() const noexcept
	{
		return Matrix4x4(DirectX::XMMatrixTranspose(Load(*this)));
	}

	Matrix4x4 Matrix4x4::GetInverse() const noexcept
	{
		return Matrix4x4(DirectX::XMMatrixInverse(nullptr, Load(*this)));
	}

	bool Matrix4x4::TryGetInverse(Matrix4x4& newResult) const noexcept
	{
		DirectX::XMVECTOR       determinant;
		const DirectX::XMMATRIX inverse{ DirectX::XMMatrixInverse(&determinant, Load(*this)) };
		if (DirectX::XMVector4Equal(determinant, DirectX::XMVectorZero()))
		{
			return false;
		}

		Store(newResult, inverse);
		return true;
	}

	bool Matrix4x4::CanInverse() const noexcept
	{
		return std::abs(GetDeterminant()) > Mathf::Epsilon;
	}

	bool Matrix4x4::IsValidTRS() const noexcept
	{
		const bool affine{ std::abs(_14) <= Mathf::Epsilon && std::abs(_24) <= Mathf::Epsilon &&
						   std::abs(_34) <= Mathf::Epsilon && std::abs(_44 - 1.0f) <= Mathf::Epsilon };

		const float* m{ &_11 };
		for (std::size_t i{ 0 }; i < 16; ++i)
		{
			if (!std::isfinite(m[i]))
			{
				return false;
			}
		}

		return affine;
	}

	bool Matrix4x4::IsIdentity(float epsilon) const noexcept
	{
		return IsApproximately(*this, GetIdentity(), epsilon);
	}

	bool Matrix4x4::IsApproximately(const Matrix4x4& newLhs, const Matrix4x4& newRhs, float epsilon) noexcept
	{
		const float* a{ &newLhs._11 };
		const float* b{ &newRhs._11 };
		for (std::size_t i{ 0 }; i < 16; ++i)
		{
			if (std::abs(a[i] - b[i]) > epsilon)
			{
				return false;
			}
		}

		return true;
	}

	Matrix4x4 Matrix4x4::GetIdentity() noexcept
	{
		return Matrix4x4(DirectX::XMMatrixIdentity());
	}

	Matrix4x4 Matrix4x4::GetZero() noexcept
	{
		return Matrix4x4(0.0f);
	}

	bool Matrix4x4::TryInverse3DAffine(const Matrix4x4& input, Matrix4x4& newResult) noexcept
	{
		DirectX::XMVECTOR       determinant;
		const DirectX::XMMATRIX inverse{ DirectX::XMMatrixInverse(&determinant, Load(input)) };
		if (DirectX::XMVector4Equal(determinant, DirectX::XMVectorZero()))
		{
			return false;
		}

		Store(newResult, inverse);
		return true;
	}

	DirectX::XMMATRIX Matrix4x4::Load(const Matrix4x4& matrix) noexcept
	{
		return DirectX::XMLoadFloat4x4(&matrix);
	}

	void Matrix4x4::Store(Matrix4x4& newDestination, DirectX::XMMATRIX newSource) noexcept
	{
		DirectX::XMStoreFloat4x4(&newDestination, newSource);
	}

	Vector3D Matrix4x4::GetForward() const noexcept
	{
		return Vector3D(_31, _32, _33).GetNormalized();
	}

	Vector3D Matrix4x4::GetUp() const noexcept
	{
		return Vector3D(_21, _22, _23).GetNormalized();
	}

	Vector3D Matrix4x4::GetRight() const noexcept
	{
		return Vector3D(_11, _12, _13).GetNormalized();
	}

	Vector3D Matrix4x4::MultiplyPoint3x4(const Vector3D& point) const noexcept
	{
		Vector3D result{};
		Vector3D::Store(result, DirectX::XMVector3Transform(Vector3D::Load(point), Load(*this)));
		return result;
	}

	Vector3D Matrix4x4::MultiplyPoint(const Vector3D& point) const noexcept
	{
		Vector3D result{};
		Vector3D::Store(result, DirectX::XMVector3TransformCoord(Vector3D::Load(point), Load(*this)));
		return result;
	}

	Vector3D Matrix4x4::MultiplyVector(const Vector3D& vector) const noexcept
	{
		Vector3D result{};
		Vector3D::Store(result, DirectX::XMVector3TransformNormal(Vector3D::Load(vector), Load(*this)));
		return result;
	}

	Vector3D Matrix4x4::GetWorldPosition() const noexcept
	{
		return Vector3D(_41, _42, _43);
	}

	Vector3D Matrix4x4::GetScale() const noexcept
	{
		const Vector3D xAxis{ _11, _12, _13 };
		const Vector3D yAxis{ _21, _22, _23 };
		const Vector3D zAxis{ _31, _32, _33 };
		return Vector3D(xAxis.GetMagnitude(), yAxis.GetMagnitude(), zAxis.GetMagnitude());
	}

	Vector3D Matrix4x4::GetLossyScale() const noexcept
	{
		return GetScale();
	}

	Vector4D Matrix4x4::GetRow(std::size_t newIndex) const noexcept
	{
		const float* base{ &_11 };
		return Vector4D(base[newIndex * 4 + 0], base[newIndex * 4 + 1], base[newIndex * 4 + 2], base[newIndex * 4 + 3]);
	}

	Vector4D Matrix4x4::GetColumn(std::size_t newIndex) const noexcept
	{
		switch (newIndex)
		{
			case 0: return Vector4D(_11, _21, _31, _41);
			case 1: return Vector4D(_12, _22, _32, _42);
			case 2: return Vector4D(_13, _23, _33, _43);
			default: return Vector4D(_14, _24, _34, _44);
		}
	}

	void Matrix4x4::SetRow(std::size_t newIndex, const Vector4D& row) noexcept
	{
		float* base{ &_11 };
		base[newIndex * 4 + 0] = row.x;
		base[newIndex * 4 + 1] = row.y;
		base[newIndex * 4 + 2] = row.z;
		base[newIndex * 4 + 3] = row.w;
	}

	void Matrix4x4::SetColumn(std::size_t newIndex, const Vector4D& column) noexcept
	{
		switch (newIndex)
		{
			case 0:
				_11 = column.x;
				_21 = column.y;
				_31 = column.z;
				_41 = column.w;
				return;
			case 1:
				_12 = column.x;
				_22 = column.y;
				_32 = column.z;
				_42 = column.w;
				return;
			case 2:
				_13 = column.x;
				_23 = column.y;
				_33 = column.z;
				_43 = column.w;
				return;
			default:
				_14 = column.x;
				_24 = column.y;
				_34 = column.z;
				_44 = column.w;
				return;
		}
	}

	Quaternion Matrix4x4::GetRotation() const noexcept
	{
		const Vector3D scale{ GetScale() };
		if (scale.x <= Mathf::Epsilon || scale.y <= Mathf::Epsilon || scale.z <= Mathf::Epsilon)
		{
			return Quaternion::GetIdentity();
		}

		DirectX::XMMATRIX rotation{ Load(*this) };
		rotation.r[0] = DirectX::XMVectorScale(rotation.r[0], 1.0f / scale.x);
		rotation.r[1] = DirectX::XMVectorScale(rotation.r[1], 1.0f / scale.y);
		rotation.r[2] = DirectX::XMVectorScale(rotation.r[2], 1.0f / scale.z);
		rotation.r[3] = DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);

		Quaternion result{};
		Quaternion::Store(result, DirectX::XMQuaternionRotationMatrix(rotation));
		return result;
	}

	void Matrix4x4::SetTRS(const Vector3D& position, const Quaternion& newRotation, const Vector3D& newScale) noexcept
	{
		*this = TRS(position, newRotation, newScale);
	}

	Matrix4x4 Matrix4x4::Translate(const Vector3D& translation) noexcept
	{
		return Matrix4x4(DirectX::XMMatrixTranslation(translation.x, translation.y, translation.z));
	}

	Matrix4x4 Matrix4x4::Rotate(const Quaternion& newRotation) noexcept
	{
		return Matrix4x4(DirectX::XMMatrixRotationQuaternion(Quaternion::Load(newRotation)));
	}

	Matrix4x4 Matrix4x4::Scale(const Vector3D& newScale) noexcept
	{
		return Matrix4x4(DirectX::XMMatrixScaling(newScale.x, newScale.y, newScale.z));
	}

	Matrix4x4 Matrix4x4::TRS(
		const Vector3D&   translation,
		const Quaternion& newRotation,
		const Vector3D&   newScale) noexcept
	{
		return Scale(newScale) * Rotate(newRotation) * Translate(translation);
	}

	Matrix4x4 Matrix4x4::LookAt(const Vector3D& from, const Vector3D& to, const Vector3D& up) noexcept
	{
		return Matrix4x4(DirectX::XMMatrixLookAtLH(Vector3D::Load(from), Vector3D::Load(to), Vector3D::Load(up)));
	}

	Matrix4x4 Matrix4x4::Perspective(float fovYDegrees, float aspect, float nearZ, float farZ) noexcept
	{
		return Matrix4x4(DirectX::XMMatrixPerspectiveFovLH(fovYDegrees * Mathf::Deg2Rad, aspect, nearZ, farZ));
	}

	Matrix4x4 Matrix4x4::Ortho(float left, float right, float bottom, float top, float nearZ, float farZ) noexcept
	{
		return Matrix4x4(DirectX::XMMatrixOrthographicOffCenterLH(left, right, bottom, top, nearZ, farZ));
	}

	Matrix4x4 Matrix4x4::Ortho(float width, float height, float nearZ, float farZ) noexcept
	{
		return Matrix4x4(DirectX::XMMatrixOrthographicLH(width, height, nearZ, farZ));
	}

	Matrix4x4 Matrix4x4::Frustum(float left, float right, float bottom, float top, float nearZ, float farZ) noexcept
	{
		return Matrix4x4(DirectX::XMMatrixPerspectiveOffCenterLH(left, right, bottom, top, nearZ, farZ));
	}
}
