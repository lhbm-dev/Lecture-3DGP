/**
 * @file
 * @brief 사용자 인터페이스 이미지의 텍스처와 색상을 화면에 렌더링하는 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Graphics/GPUGraphicsPipeline.hpp"

#include "../Math/ColorRGBA.hpp"

#include "../Actors/ComponentBase.hpp"

namespace TUK
{
	class TextureAsset;
	class MaterialAsset;

	/**
	 * @class ImageView
	 * @brief 사용자 인터페이스 이미지의 텍스처와 색상을 화면에 렌더링하는 기능을 제공합니다.
	 */
	class ImageView final : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
		 */
		void OnPostRender(SystemContext&) override;

		/**
		 * @brief 해당 화면 요소에 표시할 이미지 텍스처를 반환합니다.
		 * @return 해당 화면 요소에 설정된 이미지 텍스처, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const TextureAsset* GetImage() const noexcept;

		/**
		 * @brief 지정한 텍스처를 해당 화면 요소의 이미지로 설정합니다.
		 * @param[in] value 화면에 표시할 이미지 텍스처
		 */
		void SetImage(const TextureAsset* value) noexcept;

		/**
		 * @brief 해당 이미지 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 이미지 렌더링에 사용하는 머티리얼 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 지정한 머티리얼로 화면에 이미지를 그리는 방식을 설정합니다.
		 * @param[in] value 이미지 렌더링에 사용할 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 이미지 렌더링 시 곱해 적용할 색상을 반환합니다.
		 * @return 이미지에 적용할 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 지정한 색상으로 화면에 그릴 이미지의 색을 설정합니다.
		 * @param[in] value 화면에 이미지를 그릴 때 적용할 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

	private:
		/**
		 * @brief 화면에 이미지를 그릴 때 적용할 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 해당 화면 요소에 표시할 이미지 텍스처.
		 */
		const TextureAsset* texture = nullptr;

		/**
		 * @brief 해당 이미지를 그릴 때 사용하는 머티리얼.
		 */
		const MaterialAsset* material = nullptr;
	};

	inline const TextureAsset* ImageView::GetImage() const noexcept
	{
		return texture;
	}

	inline void ImageView::SetImage(const TextureAsset* value) noexcept
	{
		texture = value;
	}

	inline const MaterialAsset* ImageView::GetMaterial() const noexcept
	{
		return material;
	}

	inline void ImageView::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}

	inline const ColorRGBA<F32>& ImageView::GetColor() const noexcept
	{
		return color;
	}

	inline void ImageView::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
	}
}
