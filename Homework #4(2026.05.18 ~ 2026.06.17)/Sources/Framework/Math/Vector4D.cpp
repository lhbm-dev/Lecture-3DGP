/**
 * @file
 * @brief `Vector4D` 템플릿 인스턴스화와 4차원 동차 벡터 연산 및 직렬화 함수를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Vector4D.hpp"

#include <cstring>

#include "Mathf.hpp"
#include "Vector2D.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	Vector4D<TScalar>::Vector4D() noexcept
		: value(TScalar{}, TScalar{}, TScalar{}, TScalar{})
	{
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>::Vector4D(TScalar scalar) noexcept
		: value(scalar, scalar, scalar, scalar)
	{
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>::Vector4D(TScalar x, TScalar y, TScalar z, TScalar w) noexcept
		: value(x, y, z, w)
	{
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>::Vector4D(const Vector4D& other) noexcept
		: value(other.value)
	{
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>::Vector4D(Vector4D&& other) noexcept
		: value(std::move(other.value))
	{
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>::Vector4D(const Vector2D<TScalar>& vector, TScalar z, TScalar w) noexcept
		: value(TScalar{}, TScalar{}, TScalar{}, TScalar{})
	{
		Set(vector.GetX(), vector.GetY(), z, w);
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>::Vector4D(const Vector3D<TScalar>& vector, TScalar w) noexcept
		: value(TScalar{}, TScalar{}, TScalar{}, TScalar{})
	{
		Set(vector.GetX(), vector.GetY(), vector.GetZ(), w);
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>& Vector4D<TScalar>::operator=(const Vector4D& other) noexcept
	{
		value = other.value;
		return *this;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>& Vector4D<TScalar>::operator=(Vector4D&& other) noexcept
	{
		value = std::move(other.value);
		return *this;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>::operator Vector2D<TScalar>() const noexcept
	{
		return Vector2D<TScalar>(GetX(), GetY());
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>::operator Vector3D<TScalar>() const noexcept
	{
		return Vector3D<TScalar>(GetX(), GetY(), GetZ());
	}

	template <Scalarable TScalar>
	TScalar Vector4D<TScalar>::operator[](USize index) const noexcept
	{
		assert(index < 4);

		switch (index)
		{
			case 0: return value.x;
			case 1: return value.y;
			case 2: return value.z;
			default: return value.w;
		}
	}

	template <Scalarable TScalar>
	TScalar& Vector4D<TScalar>::operator[](USize index) noexcept
	{
		assert(index < 4);

		switch (index)
		{
			case 0: return value.x;
			case 1: return value.y;
			case 2: return value.z;
			default: return value.w;
		}
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::operator+() const noexcept
	{
		return *this;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::operator+(const Vector4D& other) const noexcept
	{
		if constexpr (std::same_as<TScalar, F32>)
		{
			Vector4D result;
			Store(result, DirectX::XMVectorAdd(Load(*this), Load(other)));
			return result;
		}
		else
		{
			return Vector4D(GetX() + other.GetX(), GetY() + other.GetY(), GetZ() + other.GetZ(), GetW() + other.GetW());
		}
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>& Vector4D<TScalar>::operator+=(const Vector4D& other) noexcept
	{
		*this = *this + other;
		return *this;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::operator-() const noexcept
	{
		return Vector4D(-GetX(), -GetY(), -GetZ(), -GetW());
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::operator-(const Vector4D& other) const noexcept
	{
		if constexpr (std::same_as<TScalar, F32>)
		{
			Vector4D result;
			Store(result, DirectX::XMVectorSubtract(Load(*this), Load(other)));
			return result;
		}
		else
		{
			return Vector4D(GetX() - other.GetX(), GetY() - other.GetY(), GetZ() - other.GetZ(), GetW() - other.GetW());
		}
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>& Vector4D<TScalar>::operator-=(const Vector4D& other) noexcept
	{
		*this = *this - other;
		return *this;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::operator*(TScalar scalar) const noexcept
	{
		if constexpr (std::same_as<TScalar, F32>)
		{
			Vector4D result;
			Store(result, DirectX::XMVectorScale(Load(*this), scalar));
			return result;
		}
		else
		{
			return Vector4D(GetX() * scalar, GetY() * scalar, GetZ() * scalar, GetW() * scalar);
		}
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>& Vector4D<TScalar>::operator*=(TScalar scalar) noexcept
	{
		*this = *this * scalar;
		return *this;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::operator/(TScalar scalar) const noexcept
	{
		assert(scalar != TScalar{});

		if constexpr (std::same_as<TScalar, F32>)
		{
			Vector4D result;
			Store(result, DirectX::XMVectorDivide(Load(*this), DirectX::XMVectorReplicate(scalar)));
			return result;
		}
		else
		{
			return Vector4D(GetX() / scalar, GetY() / scalar, GetZ() / scalar, GetW() / scalar);
		}
	}

	template <Scalarable TScalar>
	Vector4D<TScalar>& Vector4D<TScalar>::operator/=(TScalar scalar) noexcept
	{
		*this = *this / scalar;
		return *this;
	}

	template <Scalarable TScalar>
	bool Vector4D<TScalar>::operator==(const Vector4D& other) const noexcept
	{
		return GetX() == other.GetX() && GetY() == other.GetY() && GetZ() == other.GetZ() && GetW() == other.GetW();
	}

	template <Scalarable TScalar>
	bool Vector4D<TScalar>::operator!=(const Vector4D& other) const noexcept
	{
		return !(*this == other);
	}

	template <Scalarable TScalar>
	std::partial_ordering Vector4D<TScalar>::operator<=>(const Vector4D& other) const noexcept
	{
		if (const auto order = GetX() <=> other.GetX(); order != 0)
		{
			return order;
		}

		if (const auto order = GetY() <=> other.GetY(); order != 0)
		{
			return order;
		}

		if (const auto order = GetZ() <=> other.GetZ(); order != 0)
		{
			return order;
		}

		return GetW() <=> other.GetW();
	}

	template <Scalarable TScalar>
	TScalar Vector4D<TScalar>::GetX() const noexcept
	{
		return value.x;
	}

	template <Scalarable TScalar>
	void Vector4D<TScalar>::SetX(TScalar x) noexcept
	{
		value.x = x;
	}

	template <Scalarable TScalar>
	TScalar Vector4D<TScalar>::GetY() const noexcept
	{
		return value.y;
	}

	template <Scalarable TScalar>
	void Vector4D<TScalar>::SetY(TScalar y) noexcept
	{
		value.y = y;
	}

	template <Scalarable TScalar>
	TScalar Vector4D<TScalar>::GetZ() const noexcept
	{
		return value.z;
	}

	template <Scalarable TScalar>
	void Vector4D<TScalar>::SetZ(TScalar z) noexcept
	{
		value.z = z;
	}

	template <Scalarable TScalar>
	TScalar Vector4D<TScalar>::GetW() const noexcept
	{
		return value.w;
	}

	template <Scalarable TScalar>
	void Vector4D<TScalar>::SetW(TScalar w) noexcept
	{
		value.w = w;
	}

	template <Scalarable TScalar>
	void Vector4D<TScalar>::Set(TScalar x, TScalar y, TScalar z, TScalar w) noexcept
	{
		SetX(x);
		SetY(y);
		SetZ(z);
		SetW(w);
	}

	template <Scalarable TScalar>
	F32 Vector4D<TScalar>::GetMagnitude() const noexcept requires std::same_as<TScalar, F32>
	{
		return DirectX::XMVectorGetX(DirectX::XMVector4Length(Load(*this)));
	}

	template <Scalarable TScalar>
	F32 Vector4D<TScalar>::GetSqrMagnitude() const noexcept requires std::same_as<TScalar, F32>
	{
		return Dot(*this, *this);
	}

	template <Scalarable TScalar>
	F32 Vector4D<TScalar>::GetLength() const noexcept requires std::same_as<TScalar, F32>
	{
		return GetMagnitude();
	}

	template <Scalarable TScalar>
	F32 Vector4D<TScalar>::GetLengthSquared() const noexcept requires std::same_as<TScalar, F32>
	{
		return GetSqrMagnitude();
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::GetNormalized() const noexcept requires std::same_as<TScalar, F32>
	{
		return Normalize(*this);
	}

	template <Scalarable TScalar>
	bool Vector4D<TScalar>::IsZero(F32 epsilon) const noexcept
	{
		assert(epsilon >= 0.0f);

		return std::abs(static_cast<F64>(GetX())) <= epsilon && std::abs(static_cast<F64>(GetY())) <= epsilon &&
			   std::abs(static_cast<F64>(GetZ())) <= epsilon && std::abs(static_cast<F64>(GetW())) <= epsilon;
	}

	template <Scalarable TScalar>
	bool Vector4D<TScalar>::IsFinite() const noexcept
	{
		return std::isfinite(static_cast<F64>(GetX())) && std::isfinite(static_cast<F64>(GetY())) &&
			   std::isfinite(static_cast<F64>(GetZ())) && std::isfinite(static_cast<F64>(GetW()));
	}

	template <Scalarable TScalar>
	void Vector4D<TScalar>::Normalize() noexcept requires std::same_as<TScalar, F32>
	{
		*this = GetNormalized();
	}

	template <Scalarable TScalar>
	F32 Vector4D<TScalar>::Dot(const Vector4D& other) const noexcept requires std::same_as<TScalar, F32>
	{
		return Dot(*this, other);
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::GetZero() noexcept
	{
		return Vector4D<TScalar>(
			static_cast<TScalar>(0),
			static_cast<TScalar>(0),
			static_cast<TScalar>(0),
			static_cast<TScalar>(0));
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::GetOne() noexcept
	{
		return Vector4D<TScalar>(
			static_cast<TScalar>(1),
			static_cast<TScalar>(1),
			static_cast<TScalar>(1),
			static_cast<TScalar>(1));
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::GetPositiveInfinity() noexcept requires std::same_as<TScalar, F32>
	{
		const F32 infinity = std::numeric_limits<F32>::infinity();
		return Vector4D<TScalar>(infinity, infinity, infinity, infinity);
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::GetNegativeInfinity() noexcept requires std::same_as<TScalar, F32>
	{
		const F32 negativeInfinity = -std::numeric_limits<F32>::infinity();
		return Vector4D<TScalar>(negativeInfinity, negativeInfinity, negativeInfinity, negativeInfinity);
	}

	template <Scalarable TScalar>
	DirectX::XMVECTOR Vector4D<TScalar>::Load(const Vector4D& vector) noexcept requires std::same_as<TScalar, F32>
	{
		return DirectX::XMLoadFloat4(&vector.value);
	}

	template <Scalarable TScalar>
	void Vector4D<TScalar>::Store(Vector4D& destination, DirectX::XMVECTOR source) noexcept
		requires std::same_as<TScalar, F32>
	{
		DirectX::XMStoreFloat4(&destination.value, source);
	}

	template <Scalarable TScalar>
	bool Vector4D<TScalar>::IsApproximately(
		const Vector4D<TScalar>& lhs,
		const Vector4D<TScalar>& rhs,
		F32                      epsilon) noexcept requires std::same_as<TScalar, F32>
	{
		return std::abs(lhs.GetX() - rhs.GetX()) <= epsilon && std::abs(lhs.GetY() - rhs.GetY()) <= epsilon &&
			   std::abs(lhs.GetZ() - rhs.GetZ()) <= epsilon && std::abs(lhs.GetW() - rhs.GetW()) <= epsilon;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::Max(const Vector4D<TScalar>& a, const Vector4D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		return Vector4D<TScalar>(
			std::max(a.GetX(), b.GetX()),
			std::max(a.GetY(), b.GetY()),
			std::max(a.GetZ(), b.GetZ()),
			std::max(a.GetW(), b.GetW()));
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::Min(const Vector4D<TScalar>& a, const Vector4D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		return Vector4D<TScalar>(
			std::min(a.GetX(), b.GetX()),
			std::min(a.GetY(), b.GetY()),
			std::min(a.GetZ(), b.GetZ()),
			std::min(a.GetW(), b.GetW()));
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::Clamp(
		const Vector4D<TScalar>& value,
		const Vector4D<TScalar>& min,
		const Vector4D<TScalar>& max) noexcept requires std::same_as<TScalar, F32>
	{
		return Vector4D<TScalar>(
			std::clamp(value.GetX(), min.GetX(), max.GetX()),
			std::clamp(value.GetY(), min.GetY(), max.GetY()),
			std::clamp(value.GetZ(), min.GetZ(), max.GetZ()),
			std::clamp(value.GetW(), min.GetW(), max.GetW()));
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::ClampMagnitude(const Vector4D<TScalar>& vector, F32 maxLength) noexcept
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
	Vector4D<TScalar> Vector4D<TScalar>::Scale(const Vector4D<TScalar>& vector, const Vector4D<TScalar>& scale) noexcept
		requires std::same_as<TScalar, F32>
	{
		return Vector4D<TScalar>(
			vector.GetX() * scale.GetX(),
			vector.GetY() * scale.GetY(),
			vector.GetZ() * scale.GetZ(),
			vector.GetW() * scale.GetW());
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::Normalize(const Vector4D<TScalar>& value) noexcept
		requires std::same_as<TScalar, F32>
	{
		Vector4D<TScalar> result{};
		Store(result, DirectX::XMVector4Normalize(Load(value)));
		return result;
	}

	template <Scalarable TScalar>
	F32 Vector4D<TScalar>::Dot(const Vector4D<TScalar>& a, const Vector4D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		return DirectX::XMVectorGetX(DirectX::XMVector4Dot(Load(a), Load(b)));
	}

	template <Scalarable TScalar>
	F32 Vector4D<TScalar>::Distance(const Vector4D<TScalar>& a, const Vector4D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		return (a - b).GetMagnitude();
	}

	template <Scalarable TScalar>
	F32 Vector4D<TScalar>::Angle(const Vector4D<TScalar>& a, const Vector4D<TScalar>& b) noexcept
		requires std::same_as<TScalar, F32>
	{
		const Vector4D<TScalar> from = Normalize(a);
		const Vector4D<TScalar> to = Normalize(b);
		const F32               dot = std::clamp(Dot(from, to), -1.0f, 1.0f);
		return std::acos(dot);
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::Project(
		const Vector4D<TScalar>& vector,
		const Vector4D<TScalar>& onNormal) noexcept requires std::same_as<TScalar, F32>
	{
		const F32 denominator = Dot(onNormal, onNormal);
		if (denominator <= std::numeric_limits<F32>::epsilon())
		{
			return GetZero();
		}

		const F32 scale = Dot(vector, onNormal) / denominator;
		return onNormal * scale;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::Reflect(
		const Vector4D<TScalar>& vector,
		const Vector4D<TScalar>& normal) noexcept requires std::same_as<TScalar, F32>
	{
		return vector - normal * (2.0f * Dot(vector, normal));
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::Lerp(const Vector4D<TScalar>& a, const Vector4D<TScalar>& b, F32 t) noexcept
		requires std::same_as<TScalar, F32>
	{
		Vector4D<TScalar> result{};
		Store(result, DirectX::XMVectorLerp(Load(a), Load(b), std::clamp(t, 0.0f, 1.0f)));
		return result;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::LerpUnclamped(
		const Vector4D<TScalar>& a,
		const Vector4D<TScalar>& b,
		F32                      t) noexcept requires std::same_as<TScalar, F32>
	{
		Vector4D<TScalar> result{};
		Store(result, DirectX::XMVectorLerp(Load(a), Load(b), t));
		return result;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::Slerp(const Vector4D<TScalar>& a, const Vector4D<TScalar>& b, F32 t) noexcept
		requires std::same_as<TScalar, F32>
	{
		return SlerpUnclamped(a, b, std::clamp(t, 0.0f, 1.0f));
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::SlerpUnclamped(
		const Vector4D<TScalar>& a,
		const Vector4D<TScalar>& b,
		F32                      t) noexcept requires std::same_as<TScalar, F32>
	{
		const F32 aMag = a.GetMagnitude();
		const F32 bMag = b.GetMagnitude();

		if (aMag <= std::numeric_limits<F32>::epsilon() || bMag <= std::numeric_limits<F32>::epsilon())
		{
			return LerpUnclamped(a, b, t);
		}

		const Vector4D<TScalar> from = a / aMag;
		const Vector4D<TScalar> to = b / bMag;

		F32       dot = std::clamp(Dot(from, to), -1.0f, 1.0f);
		const F32 theta = std::acos(dot) * t;

		Vector4D<TScalar> relative = to - from * dot;
		const F32         relativeMag = relative.GetMagnitude();
		if (relativeMag <= std::numeric_limits<F32>::epsilon())
		{
			return LerpUnclamped(a, b, t);
		}

		relative /= relativeMag;
		const Vector4D<TScalar> direction = from * std::cos(theta) + relative * std::sin(theta);
		const F32               magnitude = Mathf::Lerp(aMag, bMag, t);

		return direction * magnitude;
	}

	template <Scalarable TScalar>
	Vector4D<TScalar> Vector4D<TScalar>::MoveTowards(
		const Vector4D<TScalar>& current,
		const Vector4D<TScalar>& target,
		F32                      maxDistanceDelta) noexcept requires std::same_as<TScalar, F32>
	{
		const Vector4D<TScalar> delta = target - current;
		const F32               distance = delta.GetMagnitude();

		if (distance <= maxDistanceDelta || distance <= std::numeric_limits<F32>::epsilon())
		{
			return target;
		}

		return current + (delta / distance) * maxDistanceDelta;
	}

	template <Scalarable TScalar>
	std::string Vector4D<TScalar>::Serialize() const
	{
		const TScalar components[]{ GetX(), GetY(), GetZ(), GetW() };
		return std::string(reinterpret_cast<const char*>(components), sizeof(components));
	}

	template <Scalarable TScalar>
	bool Vector4D<TScalar>::Deserialize(std::string_view text) noexcept
	{
		TScalar components[4]{};
		if (text.size() != sizeof(components))
		{
			return false;
		}

		std::memcpy(components, text.data(), sizeof(components));
		*this = Vector4D<TScalar>{ components[0], components[1], components[2], components[3] };
		return true;
	}

	template class Vector4D<I32>;
	template class Vector4D<F32>;

	Vector4D<I32> operator*(I32 scalar, const Vector4D<I32>& vector) noexcept
	{
		return vector * scalar;
	}

	Vector4D<F32> operator*(F32 scalar, const Vector4D<F32>& vector) noexcept
	{
		return vector * scalar;
	}

}
