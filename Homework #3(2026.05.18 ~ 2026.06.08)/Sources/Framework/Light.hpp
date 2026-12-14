/**
 * @file
 * @brief 방향성 장면 광원 컴포넌트 `Light`와 셰이더 상수 레이아웃을 선언합니다.
 */

#pragma once

#include "ColorRGBA.hpp"
#include "Component.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	/**
	 * @struct LightConstants
	 * @brief 셰이더로 전달할 조명 상수 데이터를 정의합니다.
	 */
	struct alignas(256) LightConstants final
	{
		/**
		 * @brief 조명 방향.
		 */
		Vector4D lightDirection;

		/**
		 * @brief 조명 색상.
		 */
		ColorRGBA lightColor;
	};

	/**
	 * @class Light
	 * @brief 장면 조명 계산에 필요한 방향과 색상 정보를 제공합니다.
	 */
	class Light : public Component
	{
	public:
		Light() noexcept = default;
		~Light() noexcept override = default;

		/**
		 * @brief 조명 방향을 반환합니다.
		 * @return 조명 방향
		 */
		[[nodiscard]] Vector4D GetLightDirection() const noexcept;

		/**
		 * @brief 색상을 반환합니다.
		 * @return 색상 참조
		 */
		[[nodiscard]] const ColorRGBA& GetColor() const noexcept;

		/**
		 * @brief 광원 색상을 설정합니다.
		 * @param[in] newColor 새로 설정할 광원 색상
		 */
		void SetColor(const ColorRGBA& newColor) noexcept;

	protected:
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
		 * @brief 방출할 광원 색상.
		 */
		ColorRGBA color{ ColorRGBA::GetWhite() };
	};
}
