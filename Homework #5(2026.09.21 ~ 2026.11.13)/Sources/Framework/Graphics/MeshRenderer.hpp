/**
 * @file
 * @brief 월드 변환과 머티리얼을 사용해 메시를 그리는 렌더러 컴포넌트를 선언합니다.
 */

#pragma once

#include "../Math/ColorRGBA.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	class MaterialAsset;
	class MeshAsset;

	/**
	 * @class MeshRenderer
	 * @brief 월드 변환과 머티리얼을 사용해 메시의 그리기 명령을 기록합니다.
	 */
	class MeshRenderer final : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void OnRender(GPUCommandBuffer& commandBuffer) override;

		/**
		 * @brief 해당 렌더러가 화면에 그릴 메시를 반환합니다.
		 * @return 렌더링에 사용할 메시
		 * @retval nullptr 메시가 설정되지 않은 경우
		 */
		[[nodiscard]] const MeshAsset* GetMesh() const noexcept;

		/**
		 * @brief 지정한 메시를 해당 렌더러의 그리기 대상으로 설정합니다.
		 * @param[in] value 해당 렌더러가 화면에 그릴 메시
		 */
		void SetMesh(const MeshAsset* value) noexcept;

		/**
		 * @brief 해당 메시 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 메시 렌더링에 사용하는 머티리얼을 가리키는 포인터
		 * @retval nullptr 머티리얼이 설정되지 않은 경우
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 지정한 머티리얼로 해당 메시를 그리는 방식을 설정합니다.
		 * @param[in] value 메시의 렌더링 방식과 표면 속성을 정할 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 해당 메시를 그릴 때 적용하는 색상을 반환합니다.
		 * @return 렌더링에 적용하는 메시 색상
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 지정한 색으로 해당 메시를 렌더링할 때 적용할 색상을 설정합니다.
		 * @param[in] value 해당 메시를 그릴 때 적용할 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

	private:
		/**
		 * @brief 해당 메시를 그릴 때 적용할 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 해당 렌더러가 화면에 그릴 메시.
		 */
		const MeshAsset* mesh = nullptr;

		/**
		 * @brief 해당 메시를 그릴 때 사용하는 머티리얼.
		 */
		const MaterialAsset* material = nullptr;
	};

	inline const MeshAsset* MeshRenderer::GetMesh() const noexcept
	{
		return mesh;
	}

	inline void MeshRenderer::SetMesh(const MeshAsset* value) noexcept
	{
		mesh = value;
	}

	inline const MaterialAsset* MeshRenderer::GetMaterial() const noexcept
	{
		return material;
	}

	inline void MeshRenderer::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}

	inline const ColorRGBA<F32>& MeshRenderer::GetColor() const noexcept
	{
		return color;
	}

	inline void MeshRenderer::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
	}
}
