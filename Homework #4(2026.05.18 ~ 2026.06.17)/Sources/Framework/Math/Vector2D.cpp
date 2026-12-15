/**
 * @file
 * @brief `Vector2D` 템플릿 인스턴스화와 2차원 벡터 연산 및 직렬화 함수를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Vector2D.hpp"

#include <cstring>

#include "Mathf.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	Vector2D<TScalar>::Vector2D() noexcept
		: value(TScalar{}, TScalar{})
	{
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>::Vector2D(TScalar scalar) noexcept
		: value(scalar, scalar)
	{
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>::Vector2D(TScalar x, TScalar y) noexcept
		: value(x, y)
	{
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>::Vector2D(const Vector2D& other) noexcept
		: value(other.value)
	{
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>::Vector2D(Vector2D&& other) noexcept
		: value(std::move(other.value))
	{
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>::Vector2D(const Vector3D<TScalar>& vector) noexcept
		: value(TScalar{}, TScalar{})
	{
		Set(vector.GetX(), vector.GetY());
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>::Vector2D(const Vector4D<TScalar>& vector) noexcept
		: value(TScalar{}, TScalar{})
	{
		Set(vector.GetX(), vector.GetY());
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>& Vector2D<TScalar>::operator=(const Vector2D& other) noexcept
	{
		value = other.value;
		return *this;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>& Vector2D<TScalar>::operator=(Vector2D&& other) noexcept
	{
		value = std::move(other.value);
		return *this;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>::operator Vector3D<TScalar>() const noexcept
	{
		return Vector3D<TScalar>(GetX(), GetY(), TScalar{});
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>::operator Vector4D<TScalar>() const noexcept
	{
		return Vector4D<TScalar>(GetX(), GetY(), TScalar{}, TScalar{});
	}

	template <Scalarable TScalar>
	TScalar Vector2D<TScalar>::operator[](USize index) const noexcept
	{
		assert(index < 2);

		switch (index)
		{
			case 0: return value.x;
			default: return value.y;
		}
	}

	template <Scalarable TScalar>
	TScalar& Vector2D<TScalar>::operator[](USize index) noexcept
	{
		assert(index < 2);

		switch (index)
		{
			case 0: return value.x;
			default: return value.y;
		}
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::operator+() const noexcept
	{
		return *this;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::operator+(const Vector2D& other) const noexcept
	{
		if constexpr (std::same_as<TScalar, F32>)
		{
			Vector2D result;
			Store(result, DirectX::XMVectorAdd(Load(*this), Load(other)));
			return result;
		}
		else
		{
			return Vector2D(GetX() + other.GetX(), GetY() + other.GetY());
		}
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>& Vector2D<TScalar>::operator+=(const Vector2D& other) noexcept
	{
		*this = *this + other;
		return *this;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::operator-() const noexcept
	{
		return Vector2D(-GetX(), -GetY());
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::operator-(const Vector2D& other) const noexcept
	{
		if constexpr (std::same_as<TScalar, F32>)
		{
			Vector2D result;
			Store(result, DirectX::XMVectorSubtract(Load(*this), Load(other)));
			return result;
		}
		else
		{
			return Vector2D(GetX() - other.GetX(), GetY() - other.GetY());
		}
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>& Vector2D<TScalar>::operator-=(const Vector2D& other) noexcept
	{
		*this = *this - other;
		return *this;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::operator*(TScalar scalar) const noexcept
	{
		if constexpr (std::same_as<TScalar, F32>)
		{
			Vector2D result;
			Store(result, DirectX::XMVectorScale(Load(*this), scalar));
			return result;
		}
		else
		{
			return Vector2D(GetX() * scalar, GetY() * scalar);
		}
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>& Vector2D<TScalar>::operator*=(TScalar scalar) noexcept
	{
		*this = *this * scalar;
		return *this;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::operator/(TScalar scalar) const noexcept
	{
		assert(scalar != TScalar{});

		if constexpr (std::same_as<TScalar, F32>)
		{
			Vector2D result;
			Store(result, DirectX::XMVectorDivide(Load(*this), DirectX::XMVectorReplicate(scalar)));
			return result;
		}
		else
		{
			return Vector2D(GetX() / scalar, GetY() / scalar);
		}
	}

	template <Scalarable TScalar>
	Vector2D<TScalar>& Vector2D<TScalar>::operator/=(TScalar scalar) noexcept
	{
		*this = *this / scalar;
		return *this;
	}

	template <Scalarable TScalar>
	bool Vector2D<TScalar>::operator==(const Vector2D& other) const noexcept
	{
		return GetX() == other.GetX() && GetY() == other.GetY();
	}

	template <Scalarable TScalar>
	bool Vector2D<TScalar>::operator!=(const Vector2D& other) const noexcept
	{
		return !(*this == other);
	}

	template <Scalarable TScalar>
	std::partial_ordering Vector2D<TScalar>::operator<=>(const Vector2D& other) const noexcept
	{
		if (const auto order = GetX() <=> other.GetX(); order != 0)
		{
			return order;
		}

		return GetY() <=> other.GetY();
	}

	template <Scalarable TScalar>
	TScalar Vector2D<TScalar>::GetX() const noexcept
	{
		return value.x;
	}

	template <Scalarable TScalar>
	void Vector2D<TScalar>::SetX(TScalar x) noexcept
	{
		value.x = x;
	}

	template <Scalarable TScalar>
	TScalar Vector2D<TScalar>::GetY() const noexcept
	{
		return value.y;
	}

	template <Scalarable TScalar>
	void Vector2D<TScalar>::SetY(TScalar y) noexcept
	{
		value.y = y;
	}

	template <Scalarable TScalar>
	void Vector2D<TScalar>::Set(TScalar x, TScalar y) noexcept
	{
		SetX(x);
		SetY(y);
	}

	template <Scalarable TScalar>
	F32 Vector2D<TScalar>::GetMagnitude() const noexcept requires std::same_as<TScalar, F32>
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2Length(Load(*this)));
	}

	template <Scalarable TScalar>
	F32 Vector2D<TScalar>::GetSqrMagnitude() const noexcept requires std::same_as<TScalar, F32>
	{
		return Dot(*this, *this);
	}

	template <Scalarable TScalar>
	F32 Vector2D<TScalar>::GetLength() const noexcept requires std::same_as<TScalar, F32>
	{
		return GetMagnitude();
	}

	template <Scalarable TScalar>
	F32 Vector2D<TScalar>::GetLengthSquared() const noexcept requires std::same_as<TScalar, F32>
	{
		return GetSqrMagnitude();
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::GetNormalized() const noexcept requires std::same_as<TScalar, F32>
	{
		return Normalize(*this);
	}

	template <Scalarable TScalar>
	bool Vector2D<TScalar>::IsZero(F32 epsilon) const noexcept
	{
		assert(epsilon >= 0.0f);

		return std::abs(static_cast<F64>(GetX())) <= epsilon && std::abs(static_cast<F64>(GetY())) <= epsilon;
	}

	template <Scalarable TScalar>
	bool Vector2D<TScalar>::IsFinite() const noexcept
	{
		return std::isfinite(static_cast<F64>(GetX())) && std::isfinite(static_cast<F64>(GetY()));
	}

	template <Scalarable TScalar>
	void Vector2D<TScalar>::Normalize() noexcept requires std::same_as<TScalar, F32>
	{
		*this = GetNormalized();
	}

	template <Scalarable TScalar>
	F32 Vector2D<TScalar>::Dot(const Vector2D& other) const noexcept requires std::same_as<TScalar, F32>
	{
		return Dot(*this, other);
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::GetZero() noexcept
	{
		return Vector2D<TScalar>(static_cast<TScalar>(0), static_cast<TScalar>(0));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::GetOne() noexcept
	{
		return Vector2D<TScalar>(static_cast<TScalar>(1), static_cast<TScalar>(1));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::GetUp() noexcept
	{
		return Vector2D<TScalar>(static_cast<TScalar>(0), static_cast<TScalar>(1));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::GetDown() noexcept
	{
		return Vector2D<TScalar>(static_cast<TScalar>(0), static_cast<TScalar>(-1));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::GetLeft() noexcept
	{
		return Vector2D<TScalar>(static_cast<TScalar>(-1), static_cast<TScalar>(0));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::GetRight() noexcept
	{
		return Vector2D<TScalar>(static_cast<TScalar>(1), static_cast<TScalar>(0));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::GetPositiveInfinity() noexcept requires std::same_as<TScalar, F32>
	{
		const F32 infinity = std::numeric_limits<F32>::infinity();
		return Vector2D<TScalar>(infinity, infinity);
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::GetNegativeInfinity() noexcept requires std::same_as<TScalar, F32>
	{
		const F32 negativeInfinity = -std::numeric_limits<F32>::infinity();
		return Vector2D<TScalar>(negativeInfinity, negativeInfinity);
	}

	template <Scalarable TScalar>
	DirectX::XMVECTOR Vector2D<TScalar>::Load(const Vector2D& vector) noexcept requires std::same_as<TScalar, F32>
	{
		return DirectX::XMLoadFloat2(&vector.value);
	}

	template <Scalarable TScalar>
	void Vector2D<TScalar>::Store(Vector2D& destination, DirectX::XMVECTOR source) noexcept
		requires std::same_as<TScalar, F32>
	{
		DirectX::XMStoreFloat2(&destination.value, source);
	}

	template <Scalarable TScalar>
	bool Vector2D<TScalar>::IsApproximately(
		const Vector2D<TScalar>& lhs,
		const Vector2D<TScalar>& rhs,
		F32                      epsilon) noexcept requires std::same_as<TScalar, F32>
	{
		return std::abs(lhs.GetX() - rhs.GetX()) <= epsilon && std::abs(lhs.GetY() - rhs.GetY()) <= epsilon;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Max(const Vector2D<TScalar>& a, const Vector2D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		return Vector2D<TScalar>(std::max(a.GetX(), b.GetX()), std::max(a.GetY(), b.GetY()));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Min(const Vector2D<TScalar>& a, const Vector2D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		return Vector2D<TScalar>(std::min(a.GetX(), b.GetX()), std::min(a.GetY(), b.GetY()));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Clamp(
		const Vector2D<TScalar>& value,
		const Vector2D<TScalar>& min,
		const Vector2D<TScalar>& max) noexcept requires std::same_as<TScalar, F32>
	{
		return Vector2D<TScalar>(
			std::clamp(value.GetX(), min.GetX(), max.GetX()),
			std::clamp(value.GetY(), min.GetY(), max.GetY()));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::ClampMagnitude(const Vector2D<TScalar>& vector, F32 maxLength) noexcept
		requires std::same_as<TScalar, F32>
	{
		const F32 sqrMagnitude = vector.GetSqrMagnitude();
		const F32 maxSqr = maxLength * maxLength;
		if (sqrMagnitude <= maxSqr)
		{
			return vector;
		}

		return Normalize(vector) * maxLength;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Scale(const Vector2D<TScalar>& vector, const Vector2D<TScalar>& scale) noexcept
		requires std::same_as<TScalar, F32>
	{
		return Vector2D<TScalar>(vector.GetX() * scale.GetX(), vector.GetY() * scale.GetY());
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Normalize(const Vector2D<TScalar>& value) noexcept
		requires std::same_as<TScalar, F32>
	{
		Vector2D<TScalar> result{};
		Store(result, DirectX::XMVector2Normalize(Load(value)));
		return result;
	}

	template <Scalarable TScalar>
	F32 Vector2D<TScalar>::Dot(const Vector2D<TScalar>& a, const Vector2D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2Dot(Load(a), Load(b)));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Cross(const Vector2D<TScalar>& a, const Vector2D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		const F32 z = a.GetX() * b.GetY() - a.GetY() * b.GetX();
		return Vector2D<TScalar>(0.0f, z);
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Perpendicular(const Vector2D<TScalar>& vector) noexcept
		requires std::same_as<TScalar, F32>
	{
		return Vector2D<TScalar>(-vector.GetY(), vector.GetX());
	}

	template <Scalarable TScalar>
	F32 Vector2D<TScalar>::Distance(const Vector2D<TScalar>& a, const Vector2D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		return (a - b).GetMagnitude();
	}

	template <Scalarable TScalar>
	F32 Vector2D<TScalar>::Angle(const Vector2D<TScalar>& a, const Vector2D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		const Vector2D<TScalar> from = Normalize(a);
		const Vector2D<TScalar> to = Normalize(b);
		const F32               dot = std::clamp(Dot(from, to), -1.0f, 1.0f);
		return std::acos(dot);
	}

	template <Scalarable TScalar>
	F32 Vector2D<TScalar>::SignedAngle(const Vector2D<TScalar>& from, const Vector2D<TScalar>& to) noexcept
		requires std::same_as<TScalar, F32>
	{
		const F32 angle = Angle(from, to);
		const F32 det = from.GetX() * to.GetY() - from.GetY() * to.GetX();
		return (det >= 0.0f) ? angle : -angle;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Reflect(
		const Vector2D<TScalar>& vector,
		const Vector2D<TScalar>& normal) noexcept requires std::same_as<TScalar, F32>
	{
		Vector2D<TScalar> result{};
		Store(result, DirectX::XMVector2Reflect(Load(vector), Load(normal)));
		return result;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Lerp(const Vector2D<TScalar>& a, const Vector2D<TScalar>& b, F32 t) noexcept
		requires std::same_as<TScalar, F32>
	{
		Vector2D<TScalar> result{};
		Store(result, DirectX::XMVectorLerp(Load(a), Load(b), std::clamp(t, 0.0f, 1.0f)));
		return result;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::LerpUnclamped(
		const Vector2D<TScalar>& a,
		const Vector2D<TScalar>& b,
		F32                      t) noexcept requires std::same_as<TScalar, F32>
	{
		Vector2D<TScalar> result{};
		Store(result, DirectX::XMVectorLerp(Load(a), Load(b), t));
		return result;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::Slerp(const Vector2D<TScalar>& a, const Vector2D<TScalar>& b, F32 t) noexcept
		requires std::same_as<TScalar, F32>
	{
		return SlerpUnclamped(a, b, std::clamp(t, 0.0f, 1.0f));
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::SlerpUnclamped(
		const Vector2D<TScalar>& a,
		const Vector2D<TScalar>& b,
		F32                      t) noexcept requires std::same_as<TScalar, F32>
	{
		const F32 aMag = a.GetMagnitude();
		const F32 bMag = b.GetMagnitude();

		if (aMag <= std::numeric_limits<F32>::epsilon() || bMag <= std::numeric_limits<F32>::epsilon())
		{
			return LerpUnclamped(a, b, t);
		}

		const Vector2D<TScalar> from = a / aMag;
		const Vector2D<TScalar> to = b / bMag;

		F32       dot = std::clamp(Dot(from, to), -1.0f, 1.0f);
		const F32 theta = std::acos(dot) * t;

		Vector2D<TScalar> relative = to - from * dot;
		const F32         relativeMag = relative.GetMagnitude();
		if (relativeMag <= std::numeric_limits<F32>::epsilon())
		{
			return LerpUnclamped(a, b, t);
		}

		relative /= relativeMag;
		const Vector2D<TScalar> direction = from * std::cos(theta) + relative * std::sin(theta);
		const F32               magnitude = Mathf::Lerp(aMag, bMag, t);

		return direction * magnitude;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::MoveTowards(
		const Vector2D<TScalar>& current,
		const Vector2D<TScalar>& target,
		F32                      maxDistanceDelta) noexcept requires std::same_as<TScalar, F32>
	{
		const Vector2D<TScalar> delta = target - current;
		const F32               distance = delta.GetMagnitude();

		if (distance <= maxDistanceDelta || distance <= std::numeric_limits<F32>::epsilon())
		{
			return target;
		}

		return current + (delta / distance) * maxDistanceDelta;
	}

	template <Scalarable TScalar>
	Vector2D<TScalar> Vector2D<TScalar>::SmoothDamp(
		const Vector2D<TScalar>& current,
		const Vector2D<TScalar>& target,
		Vector2D<TScalar>&       currentVelocity,
		F32                      smoothTime,
		F32                      maxSpeed,
		F32                      deltaTime) noexcept requires std::same_as<TScalar, F32>
	{
		smoothTime = std::max(0.0001f, smoothTime);
		const F32 omega = 2.0f / smoothTime;
		const F32 x = omega * deltaTime;
		const F32 exp = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);

		Vector2D<TScalar>       change = current - target;
		const Vector2D<TScalar> originalTarget = target;

		const F32 maxChange = maxSpeed * smoothTime;
		change = ClampMagnitude(change, maxChange);
		const Vector2D<TScalar> adjustedTarget = current - change;

		const Vector2D<TScalar> temp = (currentVelocity + change * omega) * deltaTime;
		currentVelocity = (currentVelocity - temp * omega) * exp;
		Vector2D<TScalar> output = adjustedTarget + (change + temp) * exp;

		if (Dot(originalTarget - current, output - originalTarget) > 0.0f)
		{
			output = originalTarget;
			currentVelocity = Vector2D<TScalar>(0.0f, 0.0f);
		}

		return output;
	}

	template <Scalarable TScalar>
	std::string Vector2D<TScalar>::Serialize() const
	{
		const TScalar components[]{ GetX(), GetY() };
		return std::string(reinterpret_cast<const char*>(components), sizeof(components));
	}

	template <Scalarable TScalar>
	bool Vector2D<TScalar>::Deserialize(std::string_view text) noexcept
	{
		TScalar components[2]{};
		if (text.size() != sizeof(components))
		{
			return false;
		}

		std::memcpy(components, text.data(), sizeof(components));
		*this = Vector2D<TScalar>{ components[0], components[1] };
		return true;
	}

	template class Vector2D<I32>;
	template class Vector2D<F32>;

	Vector2D<I32> operator*(I32 scalar, const Vector2D<I32>& vector) noexcept
	{
		return vector * scalar;
	}

	Vector2D<F32> operator*(F32 scalar, const Vector2D<F32>& vector) noexcept
	{
		return vector * scalar;
	}

}
