/**
 * @file
 * @brief 메시와 머티리얼을 사용해 게임 오브젝트를 그리는 `MeshRenderer` 컴포넌트를 선언합니다.
 */

#pragma once

#include "Component.hpp"

namespace TUK
{
	class Material;
	class Mesh;

	/**
	 * @class MeshRenderer
	 * @brief 객체의 변환을 적용해 메시를 그리는 렌더링 컴포넌트를 제공합니다.
	 */
	class MeshRenderer final : public Component
	{
	public:
		MeshRenderer() = default;
		~MeshRenderer() override = default;

		/**
		 * @brief 해당 렌더러가 화면에 그릴 메시 포인터를 반환합니다.
		 * @return 렌더링에 사용할 메시 포인터
		 * @retval nullptr 설정된 메시가 없는 경우
		 */
		[[nodiscard]] Mesh* GetMesh() const noexcept;

		/**
		 * @brief 지정한 메시를 해당 렌더러의 그리기 대상으로 설정합니다.
		 * @param[in] newMesh 화면에 그릴 메시 포인터
		 */
		void SetMesh(Mesh* newMesh) noexcept;

		/**
		 * @brief 해당 메시 렌더링에 사용하는 머티리얼 포인터를 반환합니다.
		 * @return 해당 메시 렌더링에 사용하는 머티리얼 포인터
		 * @retval nullptr 설정된 머티리얼이 없는 경우
		 */
		[[nodiscard]] Material* GetMaterial() const noexcept;

		/**
		 * @brief 지정한 머티리얼로 해당 메시를 그리는 방식을 설정합니다.
		 * @param[in] newMaterial 메시의 렌더링 방식과 표면 속성을 정할 머티리얼 포인터
		 */
		void SetMaterial(Material* newMaterial) noexcept;

	protected:
		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 */
		void OnRender() override;

	private:
		/**
		 * @brief 해당 렌더러가 화면에 그릴 메시 포인터.
		 */
		Mesh* mesh{ nullptr };

		/**
		 * @brief 해당 메시를 그릴 때 사용하는 머티리얼 포인터.
		 */
		Material* material{ nullptr };
	};
}
