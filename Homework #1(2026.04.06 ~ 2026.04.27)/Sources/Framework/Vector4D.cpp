/**
 * @file
 * @brief 4차원 벡터의 산술 연산, 투영 및 보간 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Vector4D.hpp"

#include "Math.hpp"
#include "Vector2D.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	Vector4D::Vector4D()
		: XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f)
	{
	}

	Vector4D::Vector4D(float value)
		: XMFLOAT4(value, value, value, value)
	{
	}

	Vector4D::Vector4D(float newX, float newY, float newZ, float newW)
		: XMFLOAT4(newX, newY, newZ, newW)
	{
	}

	Vector4D::Vector4D(const Vector4D& other)
		: XMFLOAT4(other)
	{
	}

	Vector4D::Vector4D(Vector4D&& other)
		: XMFLOAT4(other)
	{
	}

	Vector4D Vector4D::operator+(const Vector4D& _other) const
	{
		Vector4D result;
		Store(result, DirectX::XMVectorAdd(Load(*this), Load(_other)));
		return result;
	}

	Vector4D& Vector4D::operator+=(const Vector4D& _other)
	{
		Store(*this, DirectX::XMVectorAdd(Load(*this), Load(_other)));
		return *this;
	}

	Vector4D Vector4D::operator-(const Vector4D& _other) const
	{
		Vector4D result;
		Store(result, DirectX::XMVectorSubtract(Load(*this), Load(_other)));
		return result;
	}

	Vector4D& Vector4D::operator-=(const Vector4D& _other)
	{
		Store(*this, DirectX::XMVectorSubtract(Load(*this), Load(_other)));
		return *this;
	}

	Vector4D Vector4D::operator*(float _scalar) const
	{
		Vector4D result;
		Store(result, DirectX::XMVectorScale(Load(*this), _scalar));
		return result;
	}

	Vector4D& Vector4D::operator*=(float _scalar)
	{
		Store(*this, DirectX::XMVectorScale(Load(*this), _scalar));
		return *this;
	}

	Vector4D Vector4D::operator/(float _scalar) const
	{
		Vector4D result;
		Store(result, DirectX::XMVectorScale(Load(*this), 1.0f / _scalar));
		return result;
	}

	Vector4D& Vector4D::operator/=(float _scalar)
	{
		Store(*this, DirectX::XMVectorScale(Load(*this), 1.0f / _scalar));
		return *this;
	}

	Vector4D& Vector4D::operator=(const Vector4D& _other)
	{
		x = _other.x;
		y = _other.y;
		z = _other.z;
		w = _other.w;
		return *this;
	}

	Vector4D& Vector4D::operator=(Vector4D&& _other)
	{
		x = _other.x;
		y = _other.y;
		z = _other.z;
		w = _other.w;
		return *this;
	}

	bool Vector4D::operator==(const Vector4D& other) const
	{
		return (*this <=> other) == std::partial_ordering::equivalent;
	}

	bool Vector4D::operator!=(const Vector4D& other) const
	{
		return !(*this == other);
	}

	std::partial_ordering Vector4D::operator<=>(const Vector4D& other) const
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

	float Vector4D::operator[](size_t index) const
	{
		return (&x)[index];
	}

	float& Vector4D::operator[](size_t index)
	{
		return (&x)[index];
	}

	Vector4D Vector4D::GetZero()
	{
		return Vector4D(0.0f, 0.0f, 0.0f, 0.0f);
	}

	Vector4D Vector4D::GetOne()
	{
		return Vector4D(1.0f, 1.0f, 1.0f, 1.0f);
	}

	Vector4D Vector4D::GetPositiveInfinity()
	{
		const float infinity{ std::numeric_limits<float>::infinity() };
		return Vector4D(infinity, infinity, infinity, infinity);
	}

	Vector4D Vector4D::GetNegativeInfinity()
	{
		const float negativeInfinity{ -std::numeric_limits<float>::infinity() };
		return Vector4D(negativeInfinity, negativeInfinity, negativeInfinity, negativeInfinity);
	}

	float Vector4D::GetMagnitude() const
	{
		return DirectX::XMVectorGetX(DirectX::XMVector4Length(Load(*this)));
	}

	float Vector4D::GetSqrMagnitude() const
	{
		return Dot(*this, *this);
	}

	Vector4D Vector4D::GetNormalized() const
	{
		return Normalize(*this);
	}

	void Vector4D::Normalize()
	{
		*this = GetNormalized();
	}

	void Vector4D::Set(float newX, float newY, float newZ, float newW)
	{
		x = newX;
		y = newY;
		z = newZ;
		w = newW;
	}

	bool Vector4D::IsZero(float epsilon) const
	{
		return std::abs(x) <= epsilon && std::abs(y) <= epsilon && std::abs(z) <= epsilon && std::abs(w) <= epsilon;
	}

	bool Vector4D::IsFinite() const
	{
		return std::isfinite(x) && std::isfinite(y) && std::isfinite(z) && std::isfinite(w);
	}

	Vector Vector4D::Load(const Vector4D& vec)
	{
		return DirectX::XMLoadFloat4(&vec);
	}

	void Vector4D::Store(Vector4D& d, Vector s)
	{
		DirectX::XMStoreFloat4(&d, s);
	}

	bool Vector4D::IsApproximately(const Vector4D& lhs, const Vector4D& rhs, float epsilon)
	{
		return std::abs(lhs.x - rhs.x) <= epsilon && std::abs(lhs.y - rhs.y) <= epsilon &&
			   std::abs(lhs.z - rhs.z) <= epsilon && std::abs(lhs.w - rhs.w) <= epsilon;
	}

	Vector4D Vector4D::Max(const Vector4D& a, const Vector4D& b)
	{
		return Vector4D(std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z), std::max(a.w, b.w));
	}

	Vector4D Vector4D::Min(const Vector4D& a, const Vector4D& b)
	{
		return Vector4D(std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z), std::min(a.w, b.w));
	}

	float Vector4D::Angle(const Vector4D& a, const Vector4D& b)
	{
		const Vector4D from = Normalize(a);
		const Vector4D to = Normalize(b);
		const float    dot = std::clamp(Dot(from, to), -1.0f, 1.0f);
		return std::acos(dot);
	}

	Vector4D Vector4D::Clamp(const Vector4D& value, const Vector4D& min, const Vector4D& max)
	{
		return Vector4D(
			Mathf::Clamp(value.x, min.x, max.x),
			Mathf::Clamp(value.y, min.y, max.y),
			Mathf::Clamp(value.z, min.z, max.z),
			Mathf::Clamp(value.w, min.w, max.w));
	}

	Vector4D Vector4D::ClampMagnitude(const Vector4D& vector, float maxLength)
	{
		const float sqrMagnitude = vector.GetSqrMagnitude();
		const float maxSqr = maxLength * maxLength;
		if (sqrMagnitude <= maxSqr)
		{
			return vector;
		}

		return Normalize(vector) * maxLength;
	}

	float Vector4D::Distance(const Vector4D& a, const Vector4D& b)
	{
		return (a - b).GetMagnitude();
	}

	Vector4D Vector4D::Scale(const Vector4D& vector, const Vector4D& newScale)
	{
		return Vector4D(vector.x * newScale.x, vector.y * newScale.y, vector.z * newScale.z, vector.w * newScale.w);
	}

	Vector4D Vector4D::Normalize(const Vector4D& value)
	{
		Vector4D result;
		Store(result, DirectX::XMVector4Normalize(Load(value)));
		return result;
	}

	float Vector4D::Dot(const Vector4D& a, const Vector4D& b)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector4Dot(Load(a), Load(b)));
	}

	Vector4D Vector4D::Lerp(const Vector4D& a, const Vector4D& b, float t)
	{
		Vector4D result;
		Store(result, DirectX::XMVectorLerp(Load(a), Load(b), Mathf::Clamp(t, 0.0f, 1.0f)));
		return result;
	}

	Vector4D Vector4D::LerpUnclamped(const Vector4D& a, const Vector4D& b, float t)
	{
		Vector4D result;
		Store(result, DirectX::XMVectorLerp(Load(a), Load(b), t));
		return result;
	}

	Vector4D Vector4D::Slerp(const Vector4D& a, const Vector4D& b, float t)
	{
		return SlerpUnclamped(a, b, Mathf::Clamp(t, 0.0f, 1.0f));
	}

	Vector4D Vector4D::SlerpUnclamped(const Vector4D& a, const Vector4D& b, float t)
	{
		const float aMag = a.GetMagnitude();
		const float bMag = b.GetMagnitude();

		if (aMag <= Mathf::EPSILON || bMag <= Mathf::EPSILON)
		{
			return LerpUnclamped(a, b, t);
		}

		const Vector4D from = a / aMag;
		const Vector4D to = b / bMag;

		float       dot = std::clamp(Dot(from, to), -1.0f, 1.0f);
		const float theta = std::acos(dot) * t;

		Vector4D    relative = to - from * dot;
		const float relativeMag = relative.GetMagnitude();
		if (relativeMag <= Mathf::EPSILON)
		{
			return LerpUnclamped(a, b, t);
		}

		relative /= relativeMag;
		const Vector4D direction = from * std::cos(theta) + relative * std::sin(theta);
		const float    magnitude = Mathf::Lerp(aMag, bMag, t);

		return direction * magnitude;
	}

	Vector4D Vector4D::Project(const Vector4D& vector, const Vector4D& onNormal)
	{
		const float denominator = Dot(onNormal, onNormal);
		if (denominator <= Mathf::EPSILON)
		{
			return GetZero();
		}

		const float scale = Dot(vector, onNormal) / denominator;
		return onNormal * scale;
	}

	Vector4D Vector4D::Reflect(const Vector4D& vector, const Vector4D& normal)
	{
		return vector - normal * (2.0f * Dot(vector, normal));
	}

	Vector4D Vector4D::MoveTowards(const Vector4D& current, const Vector4D& target, float maxDistanceDelta)
	{
		const Vector4D delta = target - current;
		const float    distance = delta.GetMagnitude();

		if (distance <= maxDistanceDelta || distance <= Mathf::EPSILON)
		{
			return target;
		}

		return current + (delta / distance) * maxDistanceDelta;
	}

	Vector4D::Vector4D(const Vector2D& vector, float newZ, float newW)
		: XMFLOAT4(vector.x, vector.y, newZ, newW)
	{
	}

	Vector4D::Vector4D(const Vector3D& vector, float newW)
		: XMFLOAT4(vector.x, vector.y, vector.z, newW)
	{
	}

	Vector4D::operator Vector2D() const
	{
		return Vector2D(x, y);
	}

	Vector4D::operator Vector3D() const
	{
		return Vector3D(x, y, z);
	}
}
