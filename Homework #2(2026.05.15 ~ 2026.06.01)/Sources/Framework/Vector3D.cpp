/**
 * @file
 * @brief 3차원 벡터의 산술 연산, 투영, 반사 및 보간 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Vector3D.hpp"

#include "Vector2D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	Vector3D::Vector3D() noexcept
		: DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f)
	{
	}

	Vector3D::Vector3D(float value) noexcept
		: DirectX::XMFLOAT3(value, value, value)
	{
	}

	Vector3D::Vector3D(float newX, float newY, float newZ) noexcept
		: DirectX::XMFLOAT3(newX, newY, newZ)
	{
	}

	Vector3D::Vector3D(DirectX::XMVECTOR vector) noexcept
	{
		DirectX::XMStoreFloat3(this, vector);
	}

	Vector3D::Vector3D(const Vector3D& other) noexcept
		: DirectX::XMFLOAT3(other)
	{
	}

	Vector3D::Vector3D(Vector3D&& other) noexcept
		: DirectX::XMFLOAT3(other)
	{
	}

	Vector3D Vector3D::operator+(const Vector3D& _other) const noexcept
	{
		Vector3D result;
		Store(result, DirectX::XMVectorAdd(Load(*this), Load(_other)));
		return result;
	}

	Vector3D& Vector3D::operator+=(const Vector3D& _other) noexcept
	{
		Store(*this, DirectX::XMVectorAdd(Load(*this), Load(_other)));
		return *this;
	}

	Vector3D Vector3D::operator-(const Vector3D& _other) const noexcept
	{
		Vector3D result;
		Store(result, DirectX::XMVectorSubtract(Load(*this), Load(_other)));
		return result;
	}

	Vector3D& Vector3D::operator-=(const Vector3D& _other) noexcept
	{
		Store(*this, DirectX::XMVectorSubtract(Load(*this), Load(_other)));
		return *this;
	}

	Vector3D Vector3D::operator*(float _scalar) const noexcept
	{
		Vector3D result;
		Store(result, DirectX::XMVectorScale(Load(*this), _scalar));
		return result;
	}

	Vector3D& Vector3D::operator*=(float _scalar) noexcept
	{
		Store(*this, DirectX::XMVectorScale(Load(*this), _scalar));
		return *this;
	}

	Vector3D Vector3D::operator/(float _scalar) const noexcept
	{
		Vector3D result;
		Store(result, DirectX::XMVectorScale(Load(*this), 1.0f / _scalar));
		return result;
	}

	Vector3D& Vector3D::operator/=(float _scalar) noexcept
	{
		Store(*this, DirectX::XMVectorScale(Load(*this), 1.0f / _scalar));
		return *this;
	}

	Vector3D& Vector3D::operator=(const Vector3D& _other) noexcept
	{
		x = _other.x;
		y = _other.y;
		z = _other.z;
		return *this;
	}

	Vector3D& Vector3D::operator=(Vector3D&& _other) noexcept
	{
		x = _other.x;
		y = _other.y;
		z = _other.z;
		return *this;
	}

	bool Vector3D::operator==(const Vector3D& other) const noexcept
	{
		return (*this <=> other) == std::partial_ordering::equivalent;
	}

	bool Vector3D::operator!=(const Vector3D& other) const noexcept
	{
		return !(*this == other);
	}

	std::partial_ordering Vector3D::operator<=>(const Vector3D& other) const noexcept
	{
		if (const std::partial_ordering order{ x <=> other.x }; order != 0)
		{
			return order;
		}

		if (const std::partial_ordering order{ y <=> other.y }; order != 0)
		{
			return order;
		}

		return z <=> other.z;
	}

	float Vector3D::operator[](size_t index) const noexcept
	{
		return (&x)[index];
	}

	float& Vector3D::operator[](size_t index) noexcept
	{
		return (&x)[index];
	}

	float Vector3D::GetMagnitude() const noexcept
	{
		return DirectX::XMVectorGetX(DirectX::XMVector3Length(Load(*this)));
	}

	float Vector3D::GetSqrMagnitude() const noexcept
	{
		return Dot(*this, *this);
	}

	Vector3D Vector3D::GetNormalized() const noexcept
	{
		return Normalize(*this);
	}

	void Vector3D::Normalize() noexcept
	{
		*this = GetNormalized();
	}

	void Vector3D::Set(float newX, float newY, float newZ) noexcept
	{
		x = newX;
		y = newY;
		z = newZ;
	}

	bool Vector3D::IsZero(float epsilon) const noexcept
	{
		return std::abs(x) <= epsilon && std::abs(y) <= epsilon && std::abs(z) <= epsilon;
	}

	bool Vector3D::IsFinite() const noexcept
	{
		return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
	}

	Vector3D Vector3D::GetZero() noexcept
	{
		return Vector3D(0.0f, 0.0f, 0.0f);
	}

	Vector3D Vector3D::GetOne() noexcept
	{
		return Vector3D(1.0f, 1.0f, 1.0f);
	}

	Vector3D Vector3D::GetUp() noexcept
	{
		return Vector3D(0.0f, 1.0f, 0.0f);
	}

	Vector3D Vector3D::GetDown() noexcept
	{
		return Vector3D(0.0f, -1.0f, 0.0f);
	}

	Vector3D Vector3D::GetLeft() noexcept
	{
		return Vector3D(-1.0f, 0.0f, 0.0f);
	}

	Vector3D Vector3D::GetRight() noexcept
	{
		return Vector3D(1.0f, 0.0f, 0.0f);
	}

	Vector3D Vector3D::GetForward() noexcept
	{
		return Vector3D(0.0f, 0.0f, 1.0f);
	}

	Vector3D Vector3D::GetBack() noexcept
	{
		return Vector3D(0.0f, 0.0f, -1.0f);
	}

	Vector3D Vector3D::GetPositiveInfinity() noexcept
	{
		const float infinity{ std::numeric_limits<float>::infinity() };
		return Vector3D(infinity, infinity, infinity);
	}

	Vector3D Vector3D::GetNegativeInfinity() noexcept
	{
		const float negativeInfinity{ -std::numeric_limits<float>::infinity() };
		return Vector3D(negativeInfinity, negativeInfinity, negativeInfinity);
	}

	DirectX::XMVECTOR Vector3D::Load(const Vector3D& vec) noexcept
	{
		return DirectX::XMLoadFloat3(&vec);
	}

	void Vector3D::Store(Vector3D& d, DirectX::XMVECTOR s) noexcept
	{
		DirectX::XMStoreFloat3(&d, s);
	}

	bool Vector3D::IsApproximately(const Vector3D& lhs, const Vector3D& rhs, float epsilon) noexcept
	{
		return std::abs(lhs.x - rhs.x) <= epsilon && std::abs(lhs.y - rhs.y) <= epsilon &&
			   std::abs(lhs.z - rhs.z) <= epsilon;
	}

	Vector3D Vector3D::Max(const Vector3D& a, const Vector3D& b) noexcept
	{
		return Vector3D(std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z));
	}

	Vector3D Vector3D::Min(const Vector3D& a, const Vector3D& b) noexcept
	{
		return Vector3D(std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z));
	}

	float Vector3D::Angle(const Vector3D& a, const Vector3D& b) noexcept
	{
		const Vector3D from{ Normalize(a) };
		const Vector3D to{ Normalize(b) };
		const float    dot{ std::clamp(Dot(from, to), -1.0f, 1.0f) };
		return std::acos(dot);
	}

	float Vector3D::SignedAngle(const Vector3D& newFrom, const Vector3D& newTo, const Vector3D& axis) noexcept
	{
		const Vector3D cross{ Cross(newFrom, newTo) };
		const float    angle{ Angle(newFrom, newTo) };
		const float    sign{ (Dot(axis, cross) >= 0.0f) ? 1.0f : -1.0f };
		return angle * sign;
	}

	Vector3D Vector3D::Clamp(const Vector3D& value, const Vector3D& min, const Vector3D& max) noexcept
	{
		return Vector3D(
			Mathf::Clamp(value.x, min.x, max.x),
			Mathf::Clamp(value.y, min.y, max.y),
			Mathf::Clamp(value.z, min.z, max.z));
	}

	Vector3D Vector3D::ClampMagnitude(const Vector3D& vector, float maxLength) noexcept
	{
		const float sqrMagnitude{ vector.GetSqrMagnitude() };
		const float maxSqr{ maxLength * maxLength };
		if (sqrMagnitude <= maxSqr)
		{
			return vector;
		}

		return Normalize(vector) * maxLength;
	}

	float Vector3D::Distance(const Vector3D& _v1, const Vector3D& _v2) noexcept
	{
		return (_v1 - _v2).GetMagnitude();
	}

	Vector3D Vector3D::Scale(const Vector3D& vector, const Vector3D& newScale) noexcept
	{
		return Vector3D(vector.x * newScale.x, vector.y * newScale.y, vector.z * newScale.z);
	}

	Vector3D Vector3D::Normalize(const Vector3D& value) noexcept
	{
		Vector3D res;
		Store(res, DirectX::XMVector3Normalize(Load(value)));
		return res;
	}

	Vector3D Vector3D::Lerp(const Vector3D& a, const Vector3D& b, float newT) noexcept
	{
		Vector3D res;
		Store(res, DirectX::XMVectorLerp(Load(a), Load(b), Mathf::Clamp(newT, 0.0f, 1.0f)));
		return res;
	}

	Vector3D Vector3D::LerpUnclamped(const Vector3D& a, const Vector3D& b, float newT) noexcept
	{
		Vector3D res;
		Store(res, DirectX::XMVectorLerp(Load(a), Load(b), newT));
		return res;
	}

	Vector3D Vector3D::Slerp(const Vector3D& a, const Vector3D& b, float newT) noexcept
	{
		return SlerpUnclamped(a, b, Mathf::Clamp(newT, 0.0f, 1.0f));
	}

	Vector3D Vector3D::SlerpUnclamped(const Vector3D& a, const Vector3D& b, float newT) noexcept
	{
		const float aMag{ a.GetMagnitude() };
		const float bMag{ b.GetMagnitude() };

		if (aMag <= Mathf::Epsilon || bMag <= Mathf::Epsilon)
		{
			return LerpUnclamped(a, b, newT);
		}

		const Vector3D from{ a / aMag };
		const Vector3D to{ b / bMag };

		float       dot{ std::clamp(Dot(from, to), -1.0f, 1.0f) };
		const float theta{ std::acos(dot) * newT };

		Vector3D    relative{ to - from * dot };
		const float relativeMag{ relative.GetMagnitude() };
		if (relativeMag <= Mathf::Epsilon)
		{
			return LerpUnclamped(a, b, newT);
		}

		relative /= relativeMag;
		const Vector3D direction{ from * std::cos(theta) + relative * std::sin(theta) };
		const float    magnitude{ Mathf::Lerp(aMag, bMag, newT) };

		return direction * magnitude;
	}

	Vector3D Vector3D::Cross(const Vector3D& a, const Vector3D& b) noexcept
	{
		Vector3D res;
		Store(res, DirectX::XMVector3Cross(Load(a), Load(b)));
		return res;
	}

	float Vector3D::Dot(const Vector3D& a, const Vector3D& b) noexcept
	{
		return DirectX::XMVectorGetX(DirectX::XMVector3Dot(Load(a), Load(b)));
	}

	Vector3D Vector3D::Project(const Vector3D& vector, const Vector3D& onNormal) noexcept
	{
		const float denominator{ Dot(onNormal, onNormal) };
		if (denominator <= Mathf::Epsilon)
		{
			return GetZero();
		}

		const float scale{ Dot(vector, onNormal) / denominator };
		return onNormal * scale;
	}

	Vector3D Vector3D::ProjectOnPlane(const Vector3D& vector, const Vector3D& planeNormal) noexcept
	{
		return vector - Project(vector, planeNormal);
	}

	Vector3D Vector3D::Reflect(const Vector3D& _vector, const Vector3D& _normal) noexcept
	{
		Vector3D res;
		Store(res, DirectX::XMVector3Reflect(Load(_vector), Load(_normal)));
		return res;
	}

	Vector3D Vector3D::Refract(const Vector3D& _vector, const Vector3D& _normal, float _eta) noexcept
	{
		Vector3D res;
		Store(res, DirectX::XMVector3Refract(Load(_vector), Load(_normal), _eta));
		return res;
	}

	void Vector3D::OrthoNormalize(Vector3D& normal, Vector3D& tangent) noexcept
	{
		normal = Normalize(normal);
		tangent = tangent - normal * Dot(normal, tangent);
		tangent = Normalize(tangent);
	}

	void Vector3D::OrthoNormalize(Vector3D& normal, Vector3D& tangent, Vector3D& binormal) noexcept
	{
		OrthoNormalize(normal, tangent);
		binormal = Normalize(Cross(normal, tangent));
	}

	Vector3D Vector3D::SmoothDamp(
		const Vector3D& current,
		const Vector3D& newTarget,
		Vector3D&       currentVelocity,
		float           smoothTime,
		float           maxSpeed,
		float           deltaTime) noexcept
	{
		smoothTime = std::max(0.0001f, smoothTime);
		const float omega{ 2.0f / smoothTime };
		const float x{ omega * deltaTime };
		const float exp{ 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x) };

		Vector3D       change{ current - newTarget };
		const Vector3D originalTarget{ newTarget };

		const float maxChange{ maxSpeed * smoothTime };
		change = ClampMagnitude(change, maxChange);
		const Vector3D target{ current - change };

		const Vector3D temp{ (currentVelocity + change * omega) * deltaTime };
		currentVelocity = (currentVelocity - temp * omega) * exp;
		Vector3D output{ target + (change + temp) * exp };

		if (Dot(originalTarget - current, output - originalTarget) > 0.0f)
		{
			output = originalTarget;
			currentVelocity = Vector3D(0.0f, 0.0f, 0.0f);
		}

		return output;
	}

	Vector3D Vector3D::MoveTowards(const Vector3D& current, const Vector3D& newTarget, float maxDistanceDelta) noexcept
	{
		const Vector3D delta{ newTarget - current };
		const float    distance{ delta.GetMagnitude() };

		if (distance <= maxDistanceDelta || distance <= Mathf::Epsilon)
		{
			return newTarget;
		}

		return current + (delta / distance) * maxDistanceDelta;
	}

	Vector3D Vector3D::RotateTowards(
		const Vector3D& current,
		const Vector3D& newTarget,
		float           maxRadiansDelta,
		float           maxMagnitudeDelta) noexcept
	{
		const float currentMag{ current.GetMagnitude() };
		const float targetMag{ newTarget.GetMagnitude() };

		if (currentMag <= Mathf::Epsilon || targetMag <= Mathf::Epsilon)
		{
			return MoveTowards(current, newTarget, maxMagnitudeDelta);
		}

		const Vector3D currentDir{ current / currentMag };
		const Vector3D targetDir{ newTarget / targetMag };

		const float angle{ Angle(currentDir, targetDir) };
		const float t{ (angle <= Mathf::Epsilon) ? 1.0f : std::min(1.0f, maxRadiansDelta / angle) };

		const Vector3D newDir{ SlerpUnclamped(currentDir, targetDir, t).GetNormalized() };

		float deltaMag{ targetMag - currentMag };
		deltaMag = std::clamp(deltaMag, -maxMagnitudeDelta, maxMagnitudeDelta);
		const float newMag{ currentMag + deltaMag };

		return newDir * newMag;
	}

	Vector3D::Vector3D(const Vector2D& vector, float newZ) noexcept
		: DirectX::XMFLOAT3(vector.x, vector.y, newZ)
	{
	}

	Vector3D::Vector3D(const Vector4D& vector) noexcept
		: DirectX::XMFLOAT3(vector.x, vector.y, vector.z)
	{
	}

	Vector3D::operator Vector2D() const noexcept
	{
		return Vector2D(x, y);
	}

	Vector3D::operator Vector4D() const noexcept
	{
		return Vector4D(x, y, z, 0.0f);
	}
}
