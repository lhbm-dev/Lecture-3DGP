/**
 * @file
 * @brief 장면 조명 계산에 필요한 광원 컴포넌트를 선언합니다.
 */

#pragma once
#include "ColorRGBA.hpp"
#include "Component.hpp"

namespace TUK
{
	/**
	 * @class Light
	 * @brief 장면 조명 계산에 필요한 방향과 색상 정보를 제공합니다.
	 */
	class Light final : public Component
	{
	public:
		Light() = default;
		~Light() override = default;

		/**
		 * @brief 세기를 반환합니다.
		 * @return 세기
		 */
		[[nodiscard]] float GetIntensity() const;

		/**
		 * @brief 세기를 지정합니다.
		 * @param newIntensity 세기
		 */
		void SetIntensity(float newIntensity);

		/**
		 * @brief 색상을 반환합니다.
		 * @return 색상
		 */
		[[nodiscard]] ColorRGBA GetColor() const;

		/**
		 * @brief 색상을 지정합니다.
		 * @param[in] newColor 색상
		 */
		void SetColor(const ColorRGBA& newColor);

		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		void OnEnable() override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable() override;

	private:
		/**
		 * @brief 세기.
		 */
		float intensity{ 1.0f };

		/**
		 * @brief 색상.
		 */
		ColorRGBA color{ ColorRGBA::GetWhite() };
	};
}
