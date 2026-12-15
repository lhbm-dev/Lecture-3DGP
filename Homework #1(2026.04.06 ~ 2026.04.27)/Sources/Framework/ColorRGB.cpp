/**
 * @file
 * @brief RGB 색상 구조체의 연산자와 색 공간 변환 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ColorRGB.hpp"

#include "ColorRGBA.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	ColorRGB::ColorRGB()
		: XMFLOAT3(0.0f, 0.0f, 0.0f)
	{
	}

	ColorRGB::ColorRGB(float value)
		: XMFLOAT3(value, value, value)
	{
	}

	ColorRGB::ColorRGB(float newR, float newG, float newB)
		: XMFLOAT3(newR, newG, newB)
	{
	}

	ColorRGB::ColorRGB(const Vector3D& vector)
		: XMFLOAT3(vector.x, vector.y, vector.z)
	{
	}

	ColorRGB::ColorRGB(const Vector4D& vector)
		: XMFLOAT3(vector.x, vector.y, vector.z)
	{
	}

	ColorRGB::ColorRGB(const ColorRGB& color)
		: XMFLOAT3(color)
	{
	}

	ColorRGB::ColorRGB(ColorRGB&& color) noexcept
		: XMFLOAT3(color)
	{
	}

	ColorRGB& ColorRGB::operator=(const ColorRGB& other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}

	ColorRGB& ColorRGB::operator=(ColorRGB&& other) noexcept
	{
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}

	ColorRGB ColorRGB::GetBlack()
	{
		return ColorRGB(0.0f, 0.0f, 0.0f);
	}

	ColorRGB ColorRGB::GetWhite()
	{
		return ColorRGB(1.0f, 1.0f, 1.0f);
	}

	ColorRGB ColorRGB::GetRed()
	{
		return ColorRGB(1.0f, 0.0f, 0.0f);
	}

	ColorRGB ColorRGB::GetGreen()
	{
		return ColorRGB(0.0f, 1.0f, 0.0f);
	}

	ColorRGB ColorRGB::GetBlue()
	{
		return ColorRGB(0.0f, 0.0f, 1.0f);
	}

	ColorRGB ColorRGB::GetYellow()
	{
		return ColorRGB(1.0f, 1.0f, 0.0f);
	}

	ColorRGB ColorRGB::GetCyan()
	{
		return ColorRGB(0.0f, 1.0f, 1.0f);
	}

	ColorRGB ColorRGB::GetMagenta()
	{
		return ColorRGB(1.0f, 0.0f, 1.0f);
	}

	ColorRGB ColorRGB::GetGray()
	{
		return ColorRGB(0.5f, 0.5f, 0.5f);
	}

	ColorRGB ColorRGB::GetGrey()
	{
		return GetGray();
	}

	float ColorRGB::LinearToGammaSpace(float value)
	{
		return std::pow(std::max(0.0f, value), 1.0f / 2.2f);
	}

	float ColorRGB::GammaToLinearSpace(float value)
	{
		return std::pow(std::max(0.0f, value), 2.2f);
	}

	ColorRGB ColorRGB::GetGamma() const
	{
		return ColorRGB(LinearToGammaSpace(x), LinearToGammaSpace(y), LinearToGammaSpace(z));
	}

	ColorRGB ColorRGB::GetLinear() const
	{
		return ColorRGB(GammaToLinearSpace(x), GammaToLinearSpace(y), GammaToLinearSpace(z));
	}

	float ColorRGB::GetGrayscale() const
	{
		return 0.299f * x + 0.587f * y + 0.114f * z;
	}

	float ColorRGB::GetMaxColorComponent() const
	{
		return std::max(x, std::max(y, z));
	}

	ColorRGB ColorRGB::HSVToRGB(float h, float s, float v)
	{
		return HSVToRGB(h, s, v, false);
	}

	ColorRGB ColorRGB::HSVToRGB(float h, float s, float v, bool hdr)
	{
		h = h - std::floor(h);
		s = std::clamp(s, 0.0f, 1.0f);
		if (!hdr)
		{
			v = std::clamp(v, 0.0f, 1.0f);
		}

		if (s <= Mathf::EPSILON)
		{
			return ColorRGB(v, v, v);
		}

		const float scaledH{ h * 6.0f };
		const int   sector{ static_cast<int>(std::floor(scaledH)) };
		const float f{ scaledH - static_cast<float>(sector) };
		const float p{ v * (1.0f - s) };
		const float q{ v * (1.0f - s * f) };
		const float t{ v * (1.0f - s * (1.0f - f)) };

		switch (sector % 6)
		{
			case 0: return ColorRGB(v, t, p);
			case 1: return ColorRGB(q, v, p);
			case 2: return ColorRGB(p, v, t);
			case 3: return ColorRGB(p, q, v);
			case 4: return ColorRGB(t, p, v);
			default: return ColorRGB(v, p, q);
		}
	}

	void ColorRGB::RGBToHSV(const ColorRGB& rgbColor, float& h, float& s, float& v)
	{
		const float r{ rgbColor.x };
		const float g{ rgbColor.y };
		const float b{ rgbColor.z };

		const float maxV{ std::max(r, std::max(g, b)) };
		const float minV{ std::min(r, std::min(g, b)) };
		const float delta{ maxV - minV };

		v = maxV;

		if (delta <= Mathf::EPSILON)
		{
			h = 0.0f;
			s = 0.0f;
			return;
		}

		s = (maxV <= Mathf::EPSILON) ? 0.0f : (delta / maxV);

		if (r >= maxV)
		{
			h = (g - b) / delta;
		}
		else if (g >= maxV)
		{
			h = 2.0f + (b - r) / delta;
		}
		else
		{
			h = 4.0f + (r - g) / delta;
		}

		h /= 6.0f;
		if (h < 0.0f)
		{
			h += 1.0f;
		}
	}

	ColorRGB ColorRGB::Lerp(const ColorRGB& a, const ColorRGB& newB, float newT)
	{
		return LerpUnclamped(a, newB, Mathf::Clamp(newT, 0.0f, 1.0f));
	}

	ColorRGB ColorRGB::LerpUnclamped(const ColorRGB& a, const ColorRGB& newB, float newT)
	{
		return ColorRGB(Mathf::Lerp(a.x, newB.x, newT), Mathf::Lerp(a.y, newB.y, newT), Mathf::Lerp(a.z, newB.z, newT));
	}

	bool ColorRGB::IsApproximately(const ColorRGB& lhs, const ColorRGB& rhs, float epsilon)
	{
		return std::abs(lhs.x - rhs.x) <= epsilon && std::abs(lhs.y - rhs.y) <= epsilon &&
			   std::abs(lhs.z - rhs.z) <= epsilon;
	}

	bool ColorRGB::operator==(const ColorRGB& other) const
	{
		return IsApproximately(*this, other);
	}

	bool ColorRGB::operator!=(const ColorRGB& other) const
	{
		return !(*this == other);
	}

	bool ColorRGB::IsFinite() const
	{
		return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
	}

	bool ColorRGB::IsHDR() const
	{
		return x > 1.0f || y > 1.0f || z > 1.0f;
	}

	Vector3D ColorRGB::ToVector3D() const
	{
		return Vector3D(x, y, z);
	}

	Vector4D ColorRGB::ToVector4D(float alpha) const
	{
		return Vector4D(x, y, z, alpha);
	}

	ColorRGB::ColorRGB(const ColorRGBA& color)
		: XMFLOAT3(color.x, color.y, color.z)
	{
	}

	ColorRGBA ColorRGB::ToColorRGBA(float alpha) const
	{
		return ColorRGBA(*this, alpha);
	}
}
