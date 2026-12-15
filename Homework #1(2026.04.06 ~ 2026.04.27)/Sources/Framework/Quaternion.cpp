/**
 * @file
 * @brief 사원수 회전 연산, 오일러 각 변환 및 구면 보간 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Quaternion.hpp"

#include "Math.hpp"
#include "Matrix4x4.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	Quaternion::Quaternion()
		: XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f)
	{
	}

	Quaternion::Quaternion(float value)
		: XMFLOAT4(value, value, value, value)
	{
	}

	Quaternion::Quaternion(float newX, float newY, float newZ, float newW)
		: XMFLOAT4(newX, newY, newZ, newW)
	{
	}

	Quaternion::Quaternion(const Quaternion& other)
		: XMFLOAT4(other)
	{
	}

	Quaternion::Quaternion(Quaternion&& other)
		: XMFLOAT4(other)
	{
	}

	Quaternion Quaternion::operator+(const Quaternion& _other) const
	{
		return Quaternion(x + _other.x, y + _other.y, z + _other.z, w + _other.w);
	}

	Quaternion& Quaternion::operator+=(const Quaternion& _other)
	{
		x += _other.x;
		y += _other.y;
		z += _other.z;
		w += _other.w;
		return *this;
	}

	Quaternion Quaternion::operator-(const Quaternion& _other) const
	{
		return Quaternion(x - _other.x, y - _other.y, z - _other.z, w - _other.w);
	}

	Quaternion& Quaternion::operator-=(const Quaternion& _other)
	{
		x -= _other.x;
		y -= _other.y;
		z -= _other.z;
		w -= _other.w;
		return *this;
	}

	Quaternion Quaternion::operator*(float _scalar) const
	{
		return Quaternion(x * _scalar, y * _scalar, z * _scalar, w * _scalar);
	}

	Quaternion& Quaternion::operator*=(float _scalar)
	{
		x *= _scalar;
		y *= _scalar;
		z *= _scalar;
		w *= _scalar;
		return *this;
	}

	Quaternion Quaternion::operator*(const Quaternion& _other) const
	{
		Quaternion result;
		Store(result, DirectX::XMQuaternionMultiply(Load(*this), Load(_other)));
		return result;
	}

	Quaternion& Quaternion::operator*=(const Quaternion& _other)
	{
		Store(*this, DirectX::XMQuaternionMultiply(Load(*this), Load(_other)));
		return *this;
	}

	Vector3D Quaternion::operator*(const Vector3D& vector) const
	{
		Vector3D result;
		Vector3D::Store(result, DirectX::XMVector3Rotate(Vector3D::Load(vector), Load(*this)));
		return result;
	}

	Quaternion Quaternion::operator/(float _scalar) const
	{
		return Quaternion(x / _scalar, y / _scalar, z / _scalar, w / _scalar);
	}

	Quaternion& Quaternion::operator/=(float _scalar)
	{
		x /= _scalar;
		y /= _scalar;
		z /= _scalar;
		w /= _scalar;
		return *this;
	}

	void Quaternion::Normalize()
	{
		*this = GetNormalized();
	}

	void Quaternion::Set(float newX, float newY, float newZ, float newW)
	{
		x = newX;
		y = newY;
		z = newZ;
		w = newW;
	}

	void Quaternion::SetEulerAngles(const Vector3D& eulerDegrees)
	{
		*this = Euler(eulerDegrees);
	}

	Quaternion& Quaternion::operator=(const Quaternion& _other)
	{
		x = _other.x;
		y = _other.y;
		z = _other.z;
		w = _other.w;
		return *this;
	}

	Quaternion& Quaternion::operator=(Quaternion&& _other)
	{
		x = _other.x;
		y = _other.y;
		z = _other.z;
		w = _other.w;
		return *this;
	}

	bool Quaternion::operator==(const Quaternion& other) const
	{
		return (*this <=> other) == std::partial_ordering::equivalent;
	}

	bool Quaternion::operator!=(const Quaternion& other) const
	{
		return !(*this == other);
	}

	std::partial_ordering Quaternion::operator<=>(const Quaternion& other) const
	{
		if (const auto order{ x <=> other.x }; order != 0)
		{
			return order;
		}

		if (const auto order{ y <=> other.y }; order != 0)
		{
			return order;
		}

		if (const auto order{ z <=> other.z }; order != 0)
		{
			return order;
		}

		return w <=> other.w;
	}

	float Quaternion::operator[](size_t index) const
	{
		return (&x)[index];
	}

	float& Quaternion::operator[](size_t index)
	{
		return (&x)[index];
	}

	Vector3D Quaternion::GetEulerAngles() const
	{
		Quaternion result;
		Store(result, Load(*this));

		const float qx{ result.x };
		const float qy{ result.y };
		const float qz{ result.z };
		const float qw{ result.w };

		Vector3D eulerAngles;

		const float sinr_cosp{ 2.0f * (qw * qx + qy * qz) };
		const float cosr_cosp{ 1.0f - 2.0f * (qx * qx + qy * qy) };
		eulerAngles.x = std::atan2(sinr_cosp, cosr_cosp);

		const float sinp{ 2.0f * (qw * qy - qz * qx) };
		eulerAngles.y = (std::abs(sinp) >= 1.0f) ? std::copysign(Mathf::PI / 2.0f, sinp) : std::asin(sinp);

		const float siny_cosp{ 2.0f * (qw * qz + qx * qy) };
		const float cosy_cosp{ 1.0f - 2.0f * (qy * qy + qz * qz) };
		eulerAngles.z = std::atan2(siny_cosp, cosy_cosp);

		return eulerAngles * Mathf::RAD2DEG;
	}

	float Quaternion::GetMagnitude() const
	{
		return DirectX::XMVectorGetX(DirectX::XMVector4Length(Load(*this)));
	}

	float Quaternion::GetSqrMagnitude() const
	{
		return Dot(*this, *this);
	}

	Quaternion Quaternion::GetNormalized() const
	{
		return Normalize(*this);
	}

	void Quaternion::ToAngleAxis(float& newAngleDegrees, Vector3D& newAxis) const
	{
		Vector axis;
		float  angleRadians;
		DirectX::XMQuaternionToAxisAngle(&axis, &angleRadians, Load(*this));

		Vector3D::Store(newAxis, axis);
		newAngleDegrees = angleRadians * Mathf::RAD2DEG;
	}

	bool Quaternion::IsNormalized(float epsilon) const
	{
		const float lenSqr{ GetSqrMagnitude() };
		return std::abs(lenSqr - 1.0f) <= epsilon;
	}

	bool Quaternion::IsFinite() const
	{
		return std::isfinite(x) && std::isfinite(y) && std::isfinite(z) && std::isfinite(w);
	}

	void Quaternion::SetFromToRotation(const Vector3D& newFrom, const Vector3D& newTo)
	{
		Vector3D from{ Vector3D::Normalize(newFrom) };
		Vector3D to{ Vector3D::Normalize(newTo) };

		const float dot{ std::clamp(Vector3D::Dot(from, to), -1.0f, 1.0f) };

		if (dot > 1.0f - Mathf::EPSILON)
		{
			*this = GetIdentity();
			return;
		}

		if (dot < -1.0f + Mathf::EPSILON)
		{
			Vector3D axis{ Vector3D::Cross(Vector3D::GetRight(), from) };
			if (axis.GetSqrMagnitude() <= Mathf::EPSILON)
			{
				axis = Vector3D::Cross(Vector3D::GetUp(), from);
			}

			*this = AngleAxis(180.0f, axis);
			return;
		}

		Vector3D    axis{ Vector3D::Cross(from, to) };
		const float angleDegrees{ std::acos(dot) * Mathf::RAD2DEG };
		*this = AngleAxis(angleDegrees, axis);
	}

	void Quaternion::SetLookRotation(const Vector3D& view)
	{
		*this = LookRotation(view, Vector3D::GetUp());
	}

	void Quaternion::SetLookRotation(const Vector3D& view, const Vector3D& newUp)
	{
		*this = LookRotation(view, newUp);
	}

	Quaternion Quaternion::GetIdentity()
	{
		Quaternion result;
		Store(result, DirectX::XMQuaternionIdentity());
		return result;
	}

	Vector Quaternion::Load(const Quaternion& quat)
	{
		return DirectX::XMLoadFloat4(&quat);
	}

	void Quaternion::Store(Quaternion& newD, Vector s)
	{
		DirectX::XMStoreFloat4(&newD, s);
	}

	float Quaternion::Angle(const Quaternion& a, const Quaternion& b)
	{
		const float d{ std::clamp(std::abs(Dot(a, b)), 0.0f, 1.0f) };
		return (2.0f * std::acos(d)) * Mathf::RAD2DEG;
	}

	Quaternion Quaternion::AngleAxis(float newAngleDegrees, Vector3D newAxis)
	{
		Vector3D normalizedAxis{ Vector3D::Normalize(newAxis) };

		Quaternion result;
		Store(
			result,
			DirectX::XMQuaternionRotationAxis(
				DirectX::XMLoadFloat3(&normalizedAxis),
				newAngleDegrees * Mathf::DEG2RAD));
		return result;
	}

	Quaternion Quaternion::Euler(float xDegrees, float yDegrees, float zDegrees)
	{
		Quaternion result;
		Store(
			result,
			DirectX::XMQuaternionRotationRollPitchYaw(
				xDegrees * Mathf::DEG2RAD,
				yDegrees * Mathf::DEG2RAD,
				zDegrees * Mathf::DEG2RAD));
		return result;
	}

	Quaternion Quaternion::Euler(const Vector3D& eulerDegrees)
	{
		return Euler(eulerDegrees.x, eulerDegrees.y, eulerDegrees.z);
	}

	Quaternion Quaternion::Inverse(const Quaternion& rotation)
	{
		Quaternion result;
		Store(result, DirectX::XMQuaternionInverse(Load(rotation)));
		return result;
	}

	Quaternion Quaternion::Normalize(const Quaternion& rotation)
	{
		Quaternion result;
		Store(result, DirectX::XMQuaternionNormalize(Load(rotation)));
		return result;
	}

	Quaternion Quaternion::Conjugate(const Quaternion& rotation)
	{
		Quaternion result;
		Store(result, DirectX::XMQuaternionConjugate(Load(rotation)));
		return result;
	}

	float Quaternion::Dot(const Quaternion& a, const Quaternion& b)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector4Dot(Load(a), Load(b)));
	}

	bool Quaternion::IsApproximately(const Quaternion& lhs, const Quaternion& rhs, float epsilon)
	{
		return std::abs(Dot(lhs, rhs)) >= (1.0f - epsilon);
	}

	Quaternion Quaternion::Lerp(const Quaternion& a, const Quaternion& b, float newT)
	{
		return LerpUnclamped(a, b, Mathf::Clamp(newT, 0.0f, 1.0f));
	}

	Quaternion Quaternion::LerpUnclamped(const Quaternion& a, const Quaternion& b, float newT)
	{
		Quaternion result;
		Store(result, DirectX::XMQuaternionNormalize(DirectX::XMVectorLerp(Load(a), Load(b), newT)));
		return result;
	}

	Quaternion Quaternion::Slerp(const Quaternion& a, const Quaternion& b, float newT)
	{
		return SlerpUnclamped(a, b, Mathf::Clamp(newT, 0.0f, 1.0f));
	}

	Quaternion Quaternion::SlerpUnclamped(const Quaternion& a, const Quaternion& b, float newT)
	{
		Quaternion result;
		Store(result, DirectX::XMQuaternionSlerp(Load(a), Load(b), newT));
		return result;
	}

	Quaternion Quaternion::FromToRotation(const Vector3D& fromDirection, const Vector3D& toDirection)
	{
		Vector3D from{ Vector3D::Normalize(fromDirection) };
		Vector3D to{ Vector3D::Normalize(toDirection) };

		const float dot{ std::clamp(Vector3D::Dot(from, to), -1.0f, 1.0f) };

		if (dot > 1.0f - Mathf::EPSILON)
		{
			return GetIdentity();
		}

		if (dot < -1.0f + Mathf::EPSILON)
		{
			Vector3D axis{ Vector3D::Cross(Vector3D::GetRight(), from) };
			if (axis.GetSqrMagnitude() <= Mathf::EPSILON)
			{
				axis = Vector3D::Cross(Vector3D::GetUp(), from);
			}

			return AngleAxis(180.0f, axis);
		}

		Vector3D    axis{ Vector3D::Cross(from, to) };
		const float angleDegrees{ std::acos(dot) * Mathf::RAD2DEG };
		return AngleAxis(angleDegrees, axis);
	}

	Quaternion Quaternion::LookRotation(const Vector3D& newForward, const Vector3D& newUp = Vector3D::GetUp())
	{
		Vector3D forward{ Vector3D::Normalize(newForward) };
		if (forward.GetSqrMagnitude() <= Mathf::EPSILON)
		{
			return GetIdentity();
		}

		Vector3D right{ Vector3D::Normalize(Vector3D::Cross(newUp, forward)) };
		if (right.GetSqrMagnitude() <= Mathf::EPSILON)
		{
			right = Vector3D::Normalize(Vector3D::Cross(Vector3D::GetUp(), forward));
			if (right.GetSqrMagnitude() <= Mathf::EPSILON)
			{
				right = Vector3D::Normalize(Vector3D::Cross(Vector3D::GetRight(), forward));
			}
		}

		Vector3D up{ Vector3D::Cross(forward, right) };

		Matrix basis = DirectX::XMMatrixIdentity();
		basis.r[0] = Vector3D::Load(right);
		basis.r[1] = Vector3D::Load(up);
		basis.r[2] = Vector3D::Load(forward);

		Quaternion result;
		Store(result, DirectX::XMQuaternionRotationMatrix(basis));
		return result;
	}

	Quaternion Quaternion::RotateTowards(const Quaternion& newFrom, const Quaternion& newTo, float maxDegreesDelta)
	{
		const float angleDegrees{ Angle(newFrom, newTo) };
		if (angleDegrees <= Mathf::EPSILON)
		{
			return newTo;
		}

		const float t{ std::min(1.0f, maxDegreesDelta / angleDegrees) };
		return SlerpUnclamped(newFrom, newTo, t);
	}
}
