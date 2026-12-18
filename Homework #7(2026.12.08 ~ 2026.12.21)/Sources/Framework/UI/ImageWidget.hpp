/**
 * @file
 * @brief ImageView 컴포넌트를 내장해 이미지 UI를 표시하는 파생 위젯 인터페이스를 선언합니다.
 */

#pragma once

#include <filesystem>

#include "../Math/ColorRGBA.hpp"

#include "Widget.hpp"

namespace TUK
{
	class ImageView;
	class MaterialAsset;
	class TextureAsset;

	/**
	 * @class ImageWidget
	 * @brief ImageView 컴포넌트를 내장하고 OnStart에서 텍스처·머티리얼·색상을 초기화하는 이미지 위젯입니다.
	 */
	class ImageWidget final : public Widget
	{
	public:
		using Widget::Widget;

		/**
		 * @brief 첫 갱신 직전에 ImageView를 준비하고 설정된 텍스처, 머티리얼과 색상을 적용합니다.
		 * @param[in,out] context 에셋 서브시스템에 접근할 시스템 컨텍스트
		 */
		void OnStart(SystemContext& context) override;

		/**
		 * @brief 내장 ImageView 컴포넌트를 반환하며 없으면 생성해 부착합니다.
		 * @return 이미지 렌더링 컴포넌트 포인터
		 */
		[[nodiscard]] ImageView* GetImageView();

		/**
		 * @brief 표시할 이미지 텍스처를 직접 설정합니다.
		 * @param[in] value 화면에 표시할 이미지 텍스처
		 */
		void SetImage(const TextureAsset* value) noexcept;

		/**
		 * @brief OnStart에서 불러올 이미지 텍스처 경로를 설정합니다.
		 * @param[in] path 이미지 텍스처 에셋 경로
		 */
		void SetImagePath(std::filesystem::path path);

		/**
		 * @brief 이미지 렌더링에 사용할 머티리얼을 직접 설정합니다.
		 * @param[in] value 이미지 렌더링용 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief OnStart에서 불러올 이미지 머티리얼 경로를 설정합니다.
		 * @param[in] path 머티리얼 에셋 경로
		 */
		void SetMaterialPath(std::filesystem::path path);

		/**
		 * @brief 이미지에 곱할 색상을 설정합니다.
		 * @param[in] value 이미지 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

	private:
		/**
		 * @brief 직접 지정된 이미지 텍스처.
		 */
		const TextureAsset* texture = nullptr;

		/**
		 * @brief OnStart에서 불러올 이미지 텍스처 경로.
		 */
		std::filesystem::path texturePath;

		/**
		 * @brief 직접 지정된 이미지 머티리얼.
		 */
		const MaterialAsset* material = nullptr;

		/**
		 * @brief OnStart에서 불러올 이미지 머티리얼 경로.
		 */
		std::filesystem::path materialPath;

		/**
		 * @brief 이미지에 적용할 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();
	};
}
