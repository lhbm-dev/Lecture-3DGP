/**
 * @file
 * @brief 카메라 배경에 큐브맵 하늘을 그리는 스카이박스 렌더러 컴포넌트를 선언합니다.
 */

#pragma once

#include "../Math/ColorRGBA.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	class CubemapAsset;
	class MaterialAsset;

	/**
	 * @class SkyboxRenderer
	 * @brief 카메라를 둘러싼 배경에 큐브맵을 샘플링해 그립니다.
	 */
	class SkyboxRenderer final : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void OnRender(GPUCommandBuffer& commandBuffer) override;

		/**
		 * @brief 하늘 배경을 그릴 때 사용하는 큐브맵을 반환합니다.
		 * @return 하늘의 여섯 면을 나타내는 큐브맵
		 * @retval nullptr 큐브맵이 설정되지 않은 경우
		 */
		[[nodiscard]] const CubemapAsset* GetCubemap() const noexcept;

		/**
		 * @brief 지정한 큐브맵으로 하늘 배경의 이미지를 설정합니다.
		 * @param[in] value 하늘 배경의 여섯 면에 적용할 큐브맵
		 */
		void SetCubemap(const CubemapAsset* value) noexcept;

		/**
		 * @brief 해당 스카이박스 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 스카이박스 렌더링에 사용하는 머티리얼을 가리키는 포인터
		 * @retval nullptr 머티리얼이 설정되지 않은 경우
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 지정한 머티리얼로 하늘 배경을 그리는 방식을 설정합니다.
		 * @param[in] value 하늘 배경 렌더링에 사용할 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 색상을 반환합니다.
		 * @return 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 지정한 색으로 하늘 배경에 적용할 색상을 설정합니다.
		 * @param[in] value 하늘 배경을 그릴 때 적용할 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

	private:
		/**
		 * @brief 하늘 배경을 그릴 때 적용할 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 하늘 배경의 여섯 면에 사용할 큐브맵.
		 */
		const CubemapAsset* cubemap = nullptr;

		/**
		 * @brief 해당 스카이박스를 그릴 때 사용하는 머티리얼.
		 */
		const MaterialAsset* material = nullptr;
	};

	inline const CubemapAsset* SkyboxRenderer::GetCubemap() const noexcept
	{
		return cubemap;
	}

	inline void SkyboxRenderer::SetCubemap(const CubemapAsset* value) noexcept
	{
		cubemap = value;
	}

	inline const MaterialAsset* SkyboxRenderer::GetMaterial() const noexcept
	{
		return material;
	}

	inline void SkyboxRenderer::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}

	inline const ColorRGBA<F32>& SkyboxRenderer::GetColor() const noexcept
	{
		return color;
	}

	inline void SkyboxRenderer::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
	}
}
