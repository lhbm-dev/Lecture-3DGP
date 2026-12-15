/**
 * @file
 * @brief 지형 메시를 렌더링하는 지형 렌더러 컴포넌트를 선언합니다.
 */

#pragma once

#include "Component.hpp"

namespace TUK
{
	class Material;
	class Terrain;

	/**
	 * @class TerrainRenderer
	 * @brief 높이 데이터로 구성한 지형을 렌더링합니다.
	 */
	class TerrainRenderer final : public Component
	{
	public:
		TerrainRenderer() = default;
		~TerrainRenderer() override = default;

		/**
		 * @brief 지형을 반환합니다.
		 * @return 지형 포인터
		 */
		[[nodiscard]] Terrain* GetTerrain() const noexcept;

		/**
		 * @brief 지형을 지정합니다.
		 * @param[in] newTerrain 렌더링할 지형 리소스
		 */
		void SetTerrain(Terrain* newTerrain) noexcept;

		/**
		 * @brief 해당 지형 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 지형 렌더링에 사용하는 머티리얼을 가리키는 포인터
		 */
		[[nodiscard]] Material* GetMaterial() const noexcept;

		/**
		 * @brief 머티리얼을 지정합니다.
		 * @param[in] newMaterial 지형에 적용할 머티리얼
		 */
		void SetMaterial(Material* newMaterial) noexcept;

	protected:
		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 */
		void OnRender() override;

	private:
		/**
		 * @brief 지형.
		 */
		Terrain* terrain{ nullptr };

		/**
		 * @brief 해당 지형을 그릴 때 사용하는 머티리얼.
		 */
		Material* material{ nullptr };
	};
}
