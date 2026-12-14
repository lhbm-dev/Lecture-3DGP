/**
 * @file
 * @brief 모델과 머티리얼을 사용해 엔티티를 그리는 `MeshRenderer` 클래스를 선언합니다.
 */

#pragma once

#include "../Entities/Component.hpp"

namespace TUK
{
	class MaterialAsset;
	class ModelAsset;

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
		 * @brief 렌더링에 사용할 모델 에셋 참조를 반환합니다.
		 * @return 모델 에셋 참조
		 */
		[[nodiscard]] const ModelAsset& GetModel() const noexcept;

		/**
		 * @brief 렌더링에 사용할 모델 에셋을 설정합니다.
		 * @param[in] value 새로 설정할 모델 에셋
		 */
		void SetModel(const ModelAsset& value) noexcept;

		/**
		 * @brief 해당 메시 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 메시 렌더링에 사용하는 머티리얼 에셋 참조
		 */
		[[nodiscard]] const MaterialAsset& GetMaterial() const noexcept;

		/**
		 * @brief 지정한 머티리얼로 해당 메시를 그리는 방식을 설정합니다.
		 * @param[in] value 메시의 렌더링 방식과 표면 속성을 정할 머티리얼 에셋
		 */
		void SetMaterial(const MaterialAsset& value) noexcept;

		/**
		 * @brief 설정된 머티리얼 참조를 해제합니다.
		 */
		void ClearMaterial() noexcept;

	private:
		/**
		 * @brief 렌더링할 모델 에셋 포인터.
		 */
		const ModelAsset* model = nullptr;

		/**
		 * @brief 해당 메시를 그릴 때 사용하는 머티리얼 에셋 포인터.
		 */
		const MaterialAsset* material = nullptr;
	};

	inline const ModelAsset& MeshRenderer::GetModel() const noexcept
	{
		return *model;
	}

	inline void MeshRenderer::SetModel(const ModelAsset& value) noexcept
	{
		model = &value;
	}

	inline const MaterialAsset& MeshRenderer::GetMaterial() const noexcept
	{
		return *material;
	}

	inline void MeshRenderer::SetMaterial(const MaterialAsset& value) noexcept
	{
		material = &value;
	}

	inline void MeshRenderer::ClearMaterial() noexcept
	{
		material = nullptr;
	}
}
