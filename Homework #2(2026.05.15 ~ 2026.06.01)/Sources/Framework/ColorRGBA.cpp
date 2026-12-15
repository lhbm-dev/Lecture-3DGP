/**
 * @file
 * @brief RGBA 색상 클래스의 연산과 보간 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ColorRGBA.hpp"

#include "ColorRGB.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	ColorRGBA::ColorRGBA() noexcept
		: DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f)
	{
	}

	ColorRGBA::ColorRGBA(float value) noexcept
		: DirectX::XMFLOAT4(value, value, value, value)
	{
	}

	ColorRGBA::ColorRGBA(float r, float g, float b, float a) noexcept
		: DirectX::XMFLOAT4(r, g, b, a)
	{
	}

	ColorRGBA::ColorRGBA(const float* values) noexcept
		: DirectX::XMFLOAT4(values)
	{
	}

	ColorRGBA::ColorRGBA(const ColorRGB& rgb, float a) noexcept
		: DirectX::XMFLOAT4(rgb.x, rgb.y, rgb.z, a)
	{
	}

	ColorRGBA::ColorRGBA(const Vector3D& vector, float alpha) noexcept
		: DirectX::XMFLOAT4(vector.x, vector.y, vector.z, alpha)
	{
	}

	ColorRGBA::ColorRGBA(const Vector4D& vector) noexcept
		: DirectX::XMFLOAT4(vector.x, vector.y, vector.z, vector.w)
	{
	}

	ColorRGBA& ColorRGBA::operator=(const ColorRGBA& other) noexcept
	{
		x = other.x;
		y = other.y;
		z = other.z;
		w = other.w;
		return *this;
	}

	ColorRGBA& ColorRGBA::operator=(ColorRGBA&& other) noexcept
	{
		x = other.x;
		y = other.y;
		z = other.z;
		w = other.w;
		return *this;
	}

	ColorRGBA& ColorRGBA::operator=(const Vector4D& other) noexcept
	{
		x = other.x;
		y = other.y;
		z = other.z;
		w = other.w;
		return *this;
	}

	bool ColorRGBA::operator==(const ColorRGBA& other) const noexcept
	{
		return std::abs(x - other.x) < Mathf::Epsilon && std::abs(y - other.y) < Mathf::Epsilon &&
			   std::abs(z - other.z) < Mathf::Epsilon && std::abs(w - other.w) < Mathf::Epsilon;
	}

	bool ColorRGBA::operator!=(const ColorRGBA& other) const noexcept
	{
		return !(*this == other);
	}

	ColorRGBA ColorRGBA::operator+(const ColorRGBA& other) const noexcept
	{
		ColorRGBA result;
		Store(result, DirectX::XMVectorAdd(Load(*this), Load(other)));
		return result;
	}

	ColorRGBA& ColorRGBA::operator+=(const ColorRGBA& other) noexcept
	{
		Store(*this, DirectX::XMVectorAdd(Load(*this), Load(other)));
		return *this;
	}

	ColorRGBA ColorRGBA::operator-(const ColorRGBA& other) const noexcept
	{
		ColorRGBA result;
		Store(result, DirectX::XMVectorSubtract(Load(*this), Load(other)));
		return result;
	}

	ColorRGBA& ColorRGBA::operator-=(const ColorRGBA& other) noexcept
	{
		Store(*this, DirectX::XMVectorSubtract(Load(*this), Load(other)));
		return *this;
	}

	ColorRGBA ColorRGBA::operator*(const ColorRGBA& other) const noexcept
	{
		ColorRGBA result;
		Store(result, DirectX::XMVectorMultiply(Load(*this), Load(other)));
		return result;
	}

	ColorRGBA& ColorRGBA::operator*=(const ColorRGBA& other) noexcept
	{
		Store(*this, DirectX::XMVectorMultiply(Load(*this), Load(other)));
		return *this;
	}

	ColorRGBA ColorRGBA::operator*(float scalar) const noexcept
	{
		ColorRGBA result;
		Store(result, DirectX::XMVectorScale(Load(*this), scalar));
		return result;
	}

	ColorRGBA& ColorRGBA::operator*=(float scalar) noexcept
	{
		Store(*this, DirectX::XMVectorScale(Load(*this), scalar));
		return *this;
	}

	ColorRGBA ColorRGBA::operator/(float scalar) const noexcept
	{
		ColorRGBA result;
		Store(result, DirectX::XMVectorScale(Load(*this), 1.0f / scalar));
		return result;
	}

	ColorRGBA& ColorRGBA::operator/=(float scalar) noexcept
	{
		Store(*this, DirectX::XMVectorScale(Load(*this), 1.0f / scalar));
		return *this;
	}

	ColorRGB ColorRGBA::ToColorRGB() const noexcept
	{
		return ColorRGB(x, y, z);
	}

	Vector4D ColorRGBA::ToVector4D() const noexcept
	{
		return Vector4D(x, y, z, w);
	}

	ColorRGBA ColorRGBA::Lerp(const ColorRGBA& start, const ColorRGBA& end, float t) noexcept
	{
		ColorRGBA result;
		Store(result, DirectX::XMVectorLerp(Load(start), Load(end), t));
		return result;
	}

	bool ColorRGBA::IsApproximately(const ColorRGBA& lhs, const ColorRGBA& rhs, float epsilon) noexcept
	{
		return std::abs(lhs.x - rhs.x) <= epsilon && std::abs(lhs.y - rhs.y) <= epsilon &&
			   std::abs(lhs.z - rhs.z) <= epsilon && std::abs(lhs.w - rhs.w) <= epsilon;
	}

	ColorRGBA ColorRGBA::GetBlack() noexcept
	{
		return ColorRGBA(0.0f, 0.0f, 0.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetWhite() noexcept
	{
		return ColorRGBA(1.0f, 1.0f, 1.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetRed() noexcept
	{
		return ColorRGBA(1.0f, 0.0f, 0.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetGreen() noexcept
	{
		return ColorRGBA(0.0f, 1.0f, 0.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetBlue() noexcept
	{
		return ColorRGBA(0.0f, 0.0f, 1.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetYellow() noexcept
	{
		return ColorRGBA(1.0f, 0.92f, 0.016f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetCyan() noexcept
	{
		return ColorRGBA(0.0f, 1.0f, 1.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetMagenta() noexcept
	{
		return ColorRGBA(1.0f, 0.0f, 1.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetClear() noexcept
	{
		return ColorRGBA(0.0f, 0.0f, 0.0f, 0.0f);
	}

	bool ColorRGBA::IsTransparent(float epsilon) const noexcept
	{
		return w <= epsilon;
	}

	bool ColorRGBA::IsOpaque(float epsilon) const noexcept
	{
		return w >= 1.0f - epsilon;
	}

	DirectX::XMVECTOR ColorRGBA::Load(const ColorRGBA& color) noexcept
	{
		return DirectX::XMLoadFloat4(&color);
	}

	void ColorRGBA::Store(ColorRGBA& destination, DirectX::XMVECTOR source) noexcept
	{
		DirectX::XMStoreFloat4(&destination, source);
	}

	ColorRGBA::operator Vector4D() const noexcept
	{
		return Vector4D(x, y, z, w);
	}
}
