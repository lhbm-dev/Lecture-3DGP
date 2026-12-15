/**
 * @file
 * @brief 2차원 벡터의 산술 연산과 보간·정규화 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Vector2D.hpp"

#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	Vector2D::Vector2D()
		: XMFLOAT2(0.0f, 0.0f)
	{
	}

	Vector2D::Vector2D(float value)
		: XMFLOAT2(value, value)
	{
	}

	Vector2D::Vector2D(float newX, float newY)
		: XMFLOAT2(newX, newY)
	{
	}

	Vector2D::Vector2D(Vector2D&& other)
		: XMFLOAT2(other)
	{
	}

	Vector2D::Vector2D(const Vector2D& other)
		: XMFLOAT2(other)
	{
	}

	Vector2D Vector2D::operator+(const Vector2D& _other) const
	{
		Vector2D result;
		Store(result, DirectX::XMVectorAdd(Load(*this), Load(_other)));
		return result;
	}

	Vector2D& Vector2D::operator+=(const Vector2D& _other)
	{
		Store(*this, DirectX::XMVectorAdd(Load(*this), Load(_other)));
		return *this;
	}

	Vector2D Vector2D::operator-(const Vector2D& _other) const
	{
		Vector2D result;
		Store(result, DirectX::XMVectorSubtract(Load(*this), Load(_other)));
		return result;
	}

	Vector2D& Vector2D::operator-=(const Vector2D& _other)
	{
		Store(*this, DirectX::XMVectorSubtract(Load(*this), Load(_other)));
		return *this;
	}

	Vector2D Vector2D::operator*(float _scalar) const
	{
		Vector2D result;
		Store(result, DirectX::XMVectorScale(Load(*this), _scalar));
		return result;
	}

	Vector2D& Vector2D::operator*=(float _scalar)
	{
		Store(*this, DirectX::XMVectorScale(Load(*this), _scalar));
		return *this;
	}

	Vector2D Vector2D::operator/(float _scalar) const
	{
		Vector2D result;
		Store(result, DirectX::XMVectorScale(Load(*this), 1.0f / _scalar));
		return result;
	}

	Vector2D& Vector2D::operator/=(float _scalar)
	{
		Store(*this, DirectX::XMVectorScale(Load(*this), 1.0f / _scalar));
		return *this;
	}

	Vector2D& Vector2D::operator=(const Vector2D& _other)
	{
		x = _other.x;
		y = _other.y;
		return *this;
	}

	Vector2D& Vector2D::operator=(Vector2D&& _other)
	{
		x = _other.x;
		y = _other.y;
		return *this;
	}

	bool Vector2D::operator==(const Vector2D& other) const
	{
		return (*this <=> other) == std::partial_ordering::equivalent;
	}

	bool Vector2D::operator!=(const Vector2D& other) const
	{
		return !(*this == other);
	}

	std::partial_ordering Vector2D::operator<=>(const Vector2D& other) const
	{
		if (const auto order{ x <=> other.x }; order != 0)
		{
			return order;
		}

		return y <=> other.y;
	}

	float Vector2D::operator[](size_t index) const
	{
		return (&x)[index];
	}

	float& Vector2D::operator[](size_t index)
	{
		return (&x)[index];
	}

	float Vector2D::GetMagnitude() const
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2Length(Load(*this)));
	}

	float Vector2D::GetSqrMagnitude() const
	{
		return Dot(*this, *this);
	}

	Vector2D Vector2D::GetNormalized() const
	{
		return Normalize(*this);
	}

	void Vector2D::Normalize()
	{
		*this = GetNormalized();
	}

	void Vector2D::Set(float newX, float newY)
	{
		x = newX;
		y = newY;
	}

	bool Vector2D::IsZero(float epsilon) const
	{
		return std::abs(x) <= epsilon && std::abs(y) <= epsilon;
	}

	bool Vector2D::IsFinite() const
	{
		return std::isfinite(x) && std::isfinite(y);
	}

	Vector2D Vector2D::GetZero()
	{
		return Vector2D(0.0f, 0.0f);
	}

	Vector2D Vector2D::GetOne()
	{
		return Vector2D(1.0f, 1.0f);
	}

	Vector2D Vector2D::GetUp()
	{
		return Vector2D(0.0f, 1.0f);
	}

	Vector2D Vector2D::GetDown()
	{
		return Vector2D(0.0f, -1.0f);
	}

	Vector2D Vector2D::GetLeft()
	{
		return Vector2D(-1.0f, 0.0f);
	}

	Vector2D Vector2D::GetRight()
	{
		return Vector2D(1.0f, 0.0f);
	}

	Vector2D Vector2D::GetPositiveInfinity()
	{
		const float infinity{ std::numeric_limits<float>::infinity() };
		return Vector2D(infinity, infinity);
	}

	Vector2D Vector2D::GetNegativeInfinity()
	{
		const float negativeInfinity{ -std::numeric_limits<float>::infinity() };
		return Vector2D(negativeInfinity, negativeInfinity);
	}

	Vector Vector2D::Load(const Vector2D& vec)
	{
		return DirectX::XMLoadFloat2(&vec);
	}

	void Vector2D::Store(Vector2D& d, Vector s)
	{
		DirectX::XMStoreFloat2(&d, s);
	}

	bool Vector2D::IsApproximately(const Vector2D& lhs, const Vector2D& rhs, float epsilon)
	{
		return std::abs(lhs.x - rhs.x) <= epsilon && std::abs(lhs.y - rhs.y) <= epsilon;
	}

	Vector2D Vector2D::Max(const Vector2D& a, const Vector2D& b)
	{
		return Vector2D(std::max(a.x, b.x), std::max(a.y, b.y));
	}

	Vector2D Vector2D::Min(const Vector2D& a, const Vector2D& b)
	{
		return Vector2D(std::min(a.x, b.x), std::min(a.y, b.y));
	}

	float Vector2D::Angle(const Vector2D& a, const Vector2D& b)
	{
		const Vector2D from = Normalize(a);
		const Vector2D to = Normalize(b);
		const float    dot = std::clamp(Dot(from, to), -1.0f, 1.0f);
		return std::acos(dot);
	}

	float Vector2D::SignedAngle(const Vector2D& newFrom, const Vector2D& newTo)
	{
		const float angle = Angle(newFrom, newTo);
		const float det = newFrom.x * newTo.y - newFrom.y * newTo.x;
		return (det >= 0.0f) ? angle : -angle;
	}

	Vector2D Vector2D::Clamp(const Vector2D& value, const Vector2D& min, const Vector2D& max)
	{
		return Vector2D(Mathf::Clamp(value.x, min.x, max.x), Mathf::Clamp(value.y, min.y, max.y));
	}

	Vector2D Vector2D::ClampMagnitude(const Vector2D& vector, float maxLength)
	{
		const float sqrMagnitude = vector.GetSqrMagnitude();
		const float maxSqr = maxLength * maxLength;
		if (sqrMagnitude <= maxSqr)
		{
			return vector;
		}

		return Normalize(vector) * maxLength;
	}

	float Vector2D::Distance(const Vector2D& a, const Vector2D& b)
	{
		return (a - b).GetMagnitude();
	}

	Vector2D Vector2D::Scale(const Vector2D& vector, const Vector2D& scale)
	{
		return Vector2D(vector.x * scale.x, vector.y * scale.y);
	}

	Vector2D Vector2D::Normalize(const Vector2D& value)
	{
		Vector2D result;
		Store(result, DirectX::XMVector2Normalize(Load(value)));
		return result;
	}

	Vector2D Vector2D::Perpendicular(const Vector2D& vector)
	{
		return Vector2D(-vector.y, vector.x);
	}

	float Vector2D::Dot(const Vector2D& a, const Vector2D& b)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2Dot(Load(a), Load(b)));
	}

	Vector2D Vector2D::Lerp(const Vector2D& a, const Vector2D& b, float t)
	{
		Vector2D result;
		Store(result, DirectX::XMVectorLerp(Load(a), Load(b), Mathf::Clamp(t, 0.0f, 1.0f)));
		return result;
	}

	Vector2D Vector2D::LerpUnclamped(const Vector2D& a, const Vector2D& b, float t)
	{
		Vector2D result;
		Store(result, DirectX::XMVectorLerp(Load(a), Load(b), t));
		return result;
	}

	Vector2D Vector2D::Slerp(const Vector2D& a, const Vector2D& b, float t)
	{
		return SlerpUnclamped(a, b, Mathf::Clamp(t, 0.0f, 1.0f));
	}

	Vector2D Vector2D::SlerpUnclamped(const Vector2D& a, const Vector2D& b, float t)
	{
		const float aMag = a.GetMagnitude();
		const float bMag = b.GetMagnitude();

		if (aMag <= Mathf::EPSILON || bMag <= Mathf::EPSILON)
		{
			return LerpUnclamped(a, b, t);
		}

		const Vector2D from = a / aMag;
		const Vector2D to = b / bMag;

		float       dot = std::clamp(Dot(from, to), -1.0f, 1.0f);
		const float theta = std::acos(dot) * t;

		Vector2D    relative = to - from * dot;
		const float relativeMag = relative.GetMagnitude();
		if (relativeMag <= Mathf::EPSILON)
		{
			return LerpUnclamped(a, b, t);
		}

		relative /= relativeMag;
		const Vector2D direction = from * std::cos(theta) + relative * std::sin(theta);
		const float    magnitude = Mathf::Lerp(aMag, bMag, t);

		return direction * magnitude;
	}

	Vector2D Vector2D::Cross(const Vector2D& a, const Vector2D& b)
	{
		const float z = a.x * b.y - a.y * b.x;
		return Vector2D(0.0f, z);
	}

	Vector2D Vector2D::Reflect(const Vector2D& vector, const Vector2D& normal)
	{
		Vector2D result;
		Store(result, DirectX::XMVector2Reflect(Load(vector), Load(normal)));
		return result;
	}

	Vector2D Vector2D::MoveTowards(const Vector2D& current, const Vector2D& newTarget, float maxDistanceDelta)
	{
		const Vector2D delta = newTarget - current;
		const float    distance = delta.GetMagnitude();

		if (distance <= maxDistanceDelta || distance <= Mathf::EPSILON)
		{
			return newTarget;
		}

		return current + (delta / distance) * maxDistanceDelta;
	}

	Vector2D Vector2D::SmoothDamp(
		const Vector2D& current,
		const Vector2D& newTarget,
		Vector2D&       currentVelocity,
		float           smoothTime,
		float           maxSpeed,
		float           deltaTime)
	{
		smoothTime = std::max(0.0001f, smoothTime);
		const float omega{ 2.0f / smoothTime };
		const float x{ omega * deltaTime };
		const float exp{ 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x) };

		Vector2D       change{ current - newTarget };
		const Vector2D originalTarget{ newTarget };

		const float maxChange{ maxSpeed * smoothTime };
		change = ClampMagnitude(change, maxChange);
		const Vector2D target{ current - change };

		const Vector2D temp{ (currentVelocity + change * omega) * deltaTime };
		currentVelocity = (currentVelocity - temp * omega) * exp;
		Vector2D output{ target + (change + temp) * exp };

		if (Dot(originalTarget - current, output - originalTarget) > 0.0f)
		{
			output = originalTarget;
			currentVelocity = Vector2D(0.0f, 0.0f);
		}

		return output;
	}

	Vector2D::Vector2D(const Vector3D& vector)
		: XMFLOAT2(vector.x, vector.y)
	{
	}

	Vector2D::Vector2D(const Vector4D& vector)
		: XMFLOAT2(vector.x, vector.y)
	{
	}

	Vector2D::operator Vector3D() const
	{
		return Vector3D(x, y, 0.0f);
	}

	Vector2D::operator Vector4D() const
	{
		return Vector4D(x, y, 0.0f, 0.0f);
	}
}
