/**
 * @file
 * @brief 사용자 인터페이스 이미지의 텍스처와 색상을 화면에 렌더링하는 인터페이스를 선언합니다.
 */

#pragma once

#include "UIElement.hpp"

namespace TUK
{
	class TextureAsset;

	/**
	 * @class ImageView
	 * @brief 사용자 인터페이스 이미지의 텍스처와 색상을 화면에 렌더링하는 기능을 제공합니다.
	 */
	class ImageView final : public UIElement
	{
	public:
		using UIElement::UIElement;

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

	protected:
		/**
		 * @brief 이미지 텍스처가 설정되어 렌더링할 수 있는지 확인합니다.
		 * @return 이미지 텍스처가 유효하면 참
		 */
		[[nodiscard]] bool CanRender() const noexcept override;

		/**
		 * @brief 이미지 사각형을 GPU 명령 버퍼에 기록합니다.
		 * @param[in,out] context 렌더링 서브시스템에 접근할 시스템 컨텍스트
		 */
		void OnRenderUI(
			SystemContext& context,
			GPUCommandBuffer& commandBuffer,
			const Vector2D<F32>& viewportSize) override;

	private:
		/**
		 * @brief 해당 화면 요소에 표시할 이미지 텍스처.
		 */
		const TextureAsset* texture = nullptr;
	};

	inline const TextureAsset* ImageView::GetImage() const noexcept
	{
		return texture;
	}

	inline void ImageView::SetImage(const TextureAsset* value) noexcept
	{
		texture = value;
	}
}
