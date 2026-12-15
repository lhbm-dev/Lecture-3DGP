/**
 * @file
 * @brief RGBA 색상 구조체의 연산자와 색 공간·보간 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ColorRGBA.hpp"

#include "ColorRGB.hpp"
#include "Math.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	ColorRGBA::ColorRGBA()
		: XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f)
	{
	}

	ColorRGBA::ColorRGBA(float value)
		: XMFLOAT4(value, value, value, 1.0f)
	{
	}

	ColorRGBA::ColorRGBA(float newR, float newG, float newB)
		: XMFLOAT4(newR, newG, newB, 1.0f)
	{
	}

	ColorRGBA::ColorRGBA(float newR, float newG, float newB, float a)
		: XMFLOAT4(newR, newG, newB, a)
	{
	}

	ColorRGBA::ColorRGBA(const ColorRGB& newRgb, float a)
		: XMFLOAT4(newRgb.x, newRgb.y, newRgb.z, a)
	{
	}

	ColorRGBA::ColorRGBA(const Vector3D& vector, float alpha)
		: XMFLOAT4(vector.x, vector.y, vector.z, alpha)
	{
	}

	ColorRGBA::ColorRGBA(const Vector4D& vector)
		: XMFLOAT4(vector.x, vector.y, vector.z, vector.w)
	{
	}

	ColorRGBA::ColorRGBA(const ColorRGBA& color)
		: XMFLOAT4(color)
	{
	}

	ColorRGBA::ColorRGBA(ColorRGBA&& color) noexcept
		: XMFLOAT4(color)
	{
	}

	ColorRGBA& ColorRGBA::operator=(const ColorRGBA& other)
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

	ColorRGBA::operator COLORREF() const
	{
		const auto r = static_cast<unsigned char>(std::clamp(x, 0.0f, 1.0f) * 255.0f);
		const auto g = static_cast<unsigned char>(std::clamp(y, 0.0f, 1.0f) * 255.0f);
		const auto b = static_cast<unsigned char>(std::clamp(z, 0.0f, 1.0f) * 255.0f);
		return RGB(r, g, b);
	}

	ColorRGBA ColorRGBA::GetClear()
	{
		return ColorRGBA(0.0f, 0.0f, 0.0f, 0.0f);
	}

	ColorRGBA ColorRGBA::GetBlack()
	{
		return ColorRGBA(0.0f, 0.0f, 0.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetWhite()
	{
		return ColorRGBA(1.0f, 1.0f, 1.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetRed()
	{
		return ColorRGBA(1.0f, 0.0f, 0.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetGreen()
	{
		return ColorRGBA(0.0f, 1.0f, 0.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetBlue()
	{
		return ColorRGBA(0.0f, 0.0f, 1.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetYellow()
	{
		return ColorRGBA(1.0f, 1.0f, 0.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetCyan()
	{
		return ColorRGBA(0.0f, 1.0f, 1.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetMagenta()
	{
		return ColorRGBA(1.0f, 0.0f, 1.0f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetGray()
	{
		return ColorRGBA(0.5f, 0.5f, 0.5f, 1.0f);
	}

	ColorRGBA ColorRGBA::GetGrey()
	{
		return GetGray();
	}

	ColorRGBA ColorRGBA::GetGamma() const
	{
		const ColorRGB gamma{ ColorRGB(x, y, z).GetGamma() };
		return ColorRGBA(gamma.x, gamma.y, gamma.z, w);
	}

	ColorRGBA ColorRGBA::GetLinear() const
	{
		const ColorRGB linear{ ColorRGB(x, y, z).GetLinear() };
		return ColorRGBA(linear.x, linear.y, linear.z, w);
	}

	float ColorRGBA::GetGrayscale() const
	{
		return ColorRGB(x, y, z).GetGrayscale();
	}

	float ColorRGBA::GetMaxColorComponent() const
	{
		return ColorRGB(x, y, z).GetMaxColorComponent();
	}

	ColorRGBA ColorRGBA::HSVToRGB(float h, float s, float v)
	{
		return HSVToRGB(h, s, v, false);
	}

	ColorRGBA ColorRGBA::HSVToRGB(float h, float s, float v, bool hdr)
	{
		const ColorRGB rgb{ ColorRGB::HSVToRGB(h, s, v, hdr) };
		return ColorRGBA(rgb.x, rgb.y, rgb.z, 1.0f);
	}

	void ColorRGBA::RGBToHSV(const ColorRGBA& rgbColor, float& h, float& s, float& v)
	{
		ColorRGB::RGBToHSV(ColorRGB(rgbColor.x, rgbColor.y, rgbColor.z), h, s, v);
	}

	ColorRGBA ColorRGBA::Lerp(const ColorRGBA& a, const ColorRGBA& newB, float t)
	{
		return LerpUnclamped(a, newB, Mathf::Clamp(t, 0.0f, 1.0f));
	}

	ColorRGBA ColorRGBA::LerpUnclamped(const ColorRGBA& a, const ColorRGBA& newB, float t)
	{
		return ColorRGBA(
			Mathf::Lerp(a.x, newB.x, t),
			Mathf::Lerp(a.y, newB.y, t),
			Mathf::Lerp(a.z, newB.z, t),
			Mathf::Lerp(a.w, newB.w, t));
	}

	bool ColorRGBA::IsApproximately(const ColorRGBA& lhs, const ColorRGBA& rhs, float epsilon)
	{
		return std::abs(lhs.x - rhs.x) <= epsilon && std::abs(lhs.y - rhs.y) <= epsilon &&
			   std::abs(lhs.z - rhs.z) <= epsilon && std::abs(lhs.w - rhs.w) <= epsilon;
	}

	bool ColorRGBA::operator==(const ColorRGBA& other) const
	{
		return IsApproximately(*this, other);
	}

	bool ColorRGBA::operator!=(const ColorRGBA& other) const
	{
		return !(*this == other);
	}

	bool ColorRGBA::IsFinite() const
	{
		return std::isfinite(x) && std::isfinite(y) && std::isfinite(z) && std::isfinite(w);
	}

	bool ColorRGBA::IsHDR() const
	{
		return x > 1.0f || y > 1.0f || z > 1.0f;
	}

	bool ColorRGBA::IsTransparent(float epsilon) const
	{
		return std::abs(w) <= epsilon;
	}

	bool ColorRGBA::IsOpaque(float epsilon) const
	{
		return std::abs(w - 1.0f) <= epsilon;
	}

	Vector3D ColorRGBA::ToVector3D() const
	{
		return Vector3D(x, y, z);
	}

	Vector4D ColorRGBA::ToVector4D() const
	{
		return Vector4D(x, y, z, w);
	}

	ColorRGB ColorRGBA::ToColorRGB() const
	{
		return ColorRGB(x, y, z);
	}
}
