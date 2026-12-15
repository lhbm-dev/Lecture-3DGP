/**
 * @file
 * @brief 객체의 변환을 적용해 메시를 그리는 렌더링 컴포넌트를 선언합니다.
 */

#pragma once

#include "ColorRGBA.hpp"
#include "Component.hpp"

namespace TUK
{
	class Mesh;

	/**
	 * @class MeshRenderer
	 * @brief 객체의 변환을 적용해 메시를 그리는 렌더링 컴포넌트를 제공합니다.
	 */
	class MeshRenderer : public Component
	{
	public:
		~MeshRenderer() override = default;

		/**
		 * @brief 해당 렌더러가 화면에 그릴 메시를 반환합니다.
		 * @return 렌더링에 사용할 메시
		 */
		[[nodiscard]] Mesh* GetMesh() const;

		/**
		 * @brief 지정한 메시를 해당 렌더러의 그리기 대상으로 설정합니다.
		 * @param[in] newMesh 렌더링에 사용할 메시
		 */
		void SetMesh(Mesh* newMesh);

		/**
		 * @brief 해당 메시를 그릴 때 적용하는 색상을 반환합니다.
		 * @return 렌더링에 적용하는 메시 색상
		 */
		[[nodiscard]] ColorRGBA GetColor() const;

		/**
		 * @brief 지정한 색으로 해당 메시를 렌더링할 때 적용할 색상을 설정합니다.
		 * @param[in] newColor 색상
		 */
		void SetColor(const ColorRGBA& newColor);

	protected:
		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 */
		void OnRender() override;

	private:
		/**
		 * @brief 해당 렌더러가 화면에 그릴 메시.
		 */
		Mesh* mesh{ nullptr };

		/**
		 * @brief 해당 메시를 그릴 때 적용할 색상.
		 */
		ColorRGBA color{ ColorRGBA::GetWhite() };
	};
}
