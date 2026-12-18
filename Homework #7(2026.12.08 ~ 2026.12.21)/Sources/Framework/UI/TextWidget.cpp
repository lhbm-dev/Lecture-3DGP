/**
 * @file
 * @brief TextView 컴포넌트와 선택적 ButtonUI를 내장하는 파생 위젯 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TextWidget.hpp"

#include <utility>

#include "../Content/AssetSubsystem.hpp"
#include "../Content/BitmapFontAsset.hpp"
#include "../Content/MaterialAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/SystemContext.hpp"

#include "ButtonUI.hpp"

namespace TUK
{
	void TextWidget::OnStart(SystemContext& context)
	{
		Widget::OnStart(context);

		AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
		if (!texture && !texturePath.empty() && assets)
		{
			texture = assets->LoadAsset<TextureAsset>(texturePath);
		}

		if (!font && !fontPath.empty() && assets)
		{
			font = assets->LoadAsset<BitmapFontAsset>(fontPath);
		}

		if (!material && !materialPath.empty() && assets)
		{
			material = assets->LoadAsset<MaterialAsset>(materialPath);
		}

		TextView* view = GetTextView();
		view->SetTexture(texture);
		view->SetFont(font);
		view->SetMaterial(material);
		view->SetText(text);
		view->SetFontSize(fontSize);
		view->SetGlyphWidthScale(glyphWidthScale);
		view->SetHorizontalAlignment(horizontalAlignment);
		view->SetColor(color);
		ApplyOpacity(*view);
	}

	TextView* TextWidget::GetTextView()
	{
		if (TextView* existing = GetComponent<TextView>())
		{
			return existing;
		}

		return AddComponent<TextView>();
	}

	ButtonUI* TextWidget::GetButton()
	{
		if (ButtonUI* existing = GetComponent<ButtonUI>())
		{
			return existing;
		}

		return AddComponent<ButtonUI>();
	}

	void TextWidget::SetTexture(const TextureAsset* value) noexcept
	{
		texture = value;
		if (TextView* existing = GetComponent<TextView>())
		{
			existing->SetTexture(value);
		}
	}

	void TextWidget::SetTexturePath(std::filesystem::path path)
	{
		texturePath = std::move(path);
	}

	void TextWidget::SetFont(const BitmapFontAsset* value) noexcept
	{
		font = value;
		if (TextView* existing = GetComponent<TextView>())
		{
			existing->SetFont(value);
		}
	}

	void TextWidget::SetFontPath(std::filesystem::path path)
	{
		fontPath = std::move(path);
	}

	void TextWidget::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
		if (TextView* existing = GetComponent<TextView>())
		{
			existing->SetMaterial(value);
		}
	}

	void TextWidget::SetMaterialPath(std::filesystem::path path)
	{
		materialPath = std::move(path);
	}

	void TextWidget::SetText(std::string value) noexcept
	{
		text = std::move(value);
		if (TextView* existing = GetComponent<TextView>())
		{
			existing->SetText(text);
		}
	}

	void TextWidget::SetFontSize(F32 value) noexcept
	{
		fontSize = value;
		if (TextView* existing = GetComponent<TextView>())
		{
			existing->SetFontSize(value);
		}
	}

	void TextWidget::SetGlyphWidthScale(F32 value) noexcept
	{
		glyphWidthScale = value;
		if (TextView* existing = GetComponent<TextView>())
		{
			existing->SetGlyphWidthScale(value);
		}
	}

	void TextWidget::SetHorizontalAlignment(TextHorizontalAlignment value) noexcept
	{
		horizontalAlignment = value;
		if (TextView* existing = GetComponent<TextView>())
		{
			existing->SetHorizontalAlignment(value);
		}
	}

	void TextWidget::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
		if (TextView* existing = GetComponent<TextView>())
		{
			existing->SetColor(value);
			ApplyOpacity(*existing);
		}
	}
}
