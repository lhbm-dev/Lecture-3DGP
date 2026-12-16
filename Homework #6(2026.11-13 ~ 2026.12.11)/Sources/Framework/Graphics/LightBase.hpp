/**
 * @file
 * @brief 광원 컴포넌트의 공통 색상과 밝기 속성을 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/ColorRGB.hpp"
#include "../Math/ColorRGBA.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	/**
	 * @class LightBase
	 * @brief 광원 색상과 밝기 배율을 관리하는 기능을 제공합니다.
	 */
	class LightBase : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 해당 광원이 비추는 RGBA 색상을 반환합니다.
		 * @return 광원 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 지정한 RGBA 값으로 해당 광원의 색상을 설정합니다.
		 * @param[in] value 새로 설정할 광원 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 해당 광원의 알파를 제외한 RGB 색상을 반환합니다.
		 * @return 알파를 제외한 광원 색상
		 */
		[[nodiscard]] ColorRGB<F32> GetColorRGB() const noexcept;

		/**
		 * @brief 지정한 RGB 값으로 해당 광원의 색상을 설정합니다.
		 * @param[in] value 새로 설정할 광원 RGB 색상
		 */
		void SetColor(const ColorRGB<F32>& value) noexcept;

		/**
		 * @brief 광원 색상에 곱하는 밝기 세기를 반환합니다.
		 * @return 광원 색상에 곱하는 밝기 배율
		 */
		[[nodiscard]] F32 GetIntensity() const noexcept;

		/**
		 * @brief 지정한 값으로 광원의 밝기 세기를 설정합니다.
		 * @param[in] value 광원 색상에 곱할 밝기 배율, 음수는 0으로 처리
		 */
		void SetIntensity(F32 value) noexcept;

		/**
		 * @brief 밝기 세기를 곱해 실제로 셰이딩에 적용되는 광원 색상을 반환합니다.
		 * @return 세기가 반영된 유효 광원 색상
		 */
		[[nodiscard]] ColorRGBA<F32> GetEffectiveColor() const noexcept;

	private:
		/**
		 * @brief 해당 광원이 대상에 비추는 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 광원 색상에 적용하는 밝기 배율.
		 */
		F32 intensity = 1.0f;
	};
}
