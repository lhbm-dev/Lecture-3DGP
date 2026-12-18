/**
 * @file
 * @brief ImageView 컴포넌트를 내장해 이미지 UI를 표시하는 파생 위젯 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ImageWidget.hpp"

#include <utility>

#include "../Content/AssetSubsystem.hpp"
#include "../Content/MaterialAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/SystemContext.hpp"

#include "ImageView.hpp"

namespace TUK
{
	void ImageWidget::OnStart(SystemContext& context)
	{
		Widget::OnStart(context);

		AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
		if (!texture && !texturePath.empty() && assets)
		{
			texture = assets->LoadAsset<TextureAsset>(texturePath);
		}

		if (!material && !materialPath.empty() && assets)
		{
			material = assets->LoadAsset<MaterialAsset>(materialPath);
		}

		ImageView* view = GetImageView();
		view->SetImage(texture);
		view->SetMaterial(material);
		view->SetColor(color);
		ApplyOpacity(*view);
	}

	ImageView* ImageWidget::GetImageView()
	{
		if (ImageView* existing = GetComponent<ImageView>())
		{
			return existing;
		}

		return AddComponent<ImageView>();
	}

	void ImageWidget::SetImage(const TextureAsset* value) noexcept
	{
		texture = value;
		if (ImageView* existing = GetComponent<ImageView>())
		{
			existing->SetImage(value);
		}
	}

	void ImageWidget::SetImagePath(std::filesystem::path path)
	{
		texturePath = std::move(path);
	}

	void ImageWidget::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
		if (ImageView* existing = GetComponent<ImageView>())
		{
			existing->SetMaterial(value);
		}
	}

	void ImageWidget::SetMaterialPath(std::filesystem::path path)
	{
		materialPath = std::move(path);
	}

	void ImageWidget::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
		if (ImageView* existing = GetComponent<ImageView>())
		{
			existing->SetColor(value);
			ApplyOpacity(*existing);
		}
	}
}
