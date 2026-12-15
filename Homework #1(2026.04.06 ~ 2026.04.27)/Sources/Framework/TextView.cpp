/**
 * @file
 * @brief GDI 글꼴 생성과 그림자 포함 화면 텍스트 출력 명령 제출을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TextView.hpp"

#include "Renderer.hpp"

namespace TUK
{
	const std::wstring& TextView::GetText() const
	{
		return text;
	}

	void TextView::SetText(const std::wstring& newText)
	{
		text = newText;
	}

	const RECT& TextView::GetRect() const
	{
		return rect;
	}

	void TextView::SetRect(const RECT& newRect)
	{
		rect = newRect;
	}

	const ColorRGBA& TextView::GetTextColor() const
	{
		return textColor;
	}

	void TextView::SetTextColor(const ColorRGBA& color)
	{
		textColor = color;
	}

	const ColorRGBA& TextView::GetShadowColor() const
	{
		return shadowColor;
	}

	void TextView::SetShadowColor(const ColorRGBA& color)
	{
		shadowColor = color;
	}

	bool TextView::IsShadowEnabled() const
	{
		return shadowEnabled;
	}

	void TextView::SetShadowEnabled(bool enabled)
	{
		shadowEnabled = enabled;
	}

	void TextView::SetShadowOffset(int x, int y)
	{
		shadowOffset.x = x;
		shadowOffset.y = y;
	}

	void TextView::SetFontSize(int size)
	{
		fontSize = std::max(size, 1);
		isFontDirty = true;
	}

	void TextView::SetFontWeight(int weight)
	{
		fontWeight = weight;
		isFontDirty = true;
	}

	void TextView::SetFormat(UINT newFormat)
	{
		format = newFormat;
	}

	void TextView::OnRender()
	{
		if (text.empty())
		{
			return;
		}

		if (isFontDirty || !font)
		{
			RecreateFont();
		}

		Renderer::TextCommand command{};
		command.text = text;
		command.rect = rect;
		command.textColor = textColor;
		command.shadowColor = shadowColor;
		command.drawShadow = shadowEnabled;
		command.shadowOffset = shadowOffset;
		command.format = format;
		command.font = font;
		Renderer::QueueText(command);
	}

	void TextView::OnDetach()
	{
		if (font)
		{
			DeleteObject(font);
			font = nullptr;
		}
	}

	void TextView::RecreateFont()
	{
		if (font)
		{
			DeleteObject(font);
			font = nullptr;
		}

		font = CreateFontW(
			fontSize,
			0,
			0,
			0,
			fontWeight,
			FALSE,
			FALSE,
			FALSE,
			DEFAULT_CHARSET,
			OUT_DEFAULT_PRECIS,
			CLIP_DEFAULT_PRECIS,
			CLEARTYPE_QUALITY,
			DEFAULT_PITCH | FF_DONTCARE,
			L"Segoe UI");
		isFontDirty = false;
	}
}
