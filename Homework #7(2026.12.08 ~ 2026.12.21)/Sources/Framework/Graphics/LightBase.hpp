/**
 * @file
 * @brief 광원 컴포넌트와 공통 조명 상수 조회 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/ColorRGB.hpp"
#include "../Math/ColorRGBA.hpp"

#include "../Actors/ComponentBase.hpp"

#include "GPUConstants.hpp"

namespace TUK
{
	/**
	 * @enum LightType
	 * @brief 렌더러가 버퍼 슬롯을 선택하는 데 사용하는 광원 종류를 정의합니다.
	 */
	enum class LightType
	{
		/**
		 * @brief 일정한 방향에서 들어오는 방향광을 의미합니다.
		 */
		DIRECTIONAL,

		/**
		 * @brief 한 위치에서 사방으로 빛을 비추는 점광원을 의미합니다.
		 */
		POINT
	};

	/**
	 * @class LightBase
	 * @brief 광원의 월드 등록과 공통 조명 속성을 관리하는 기능을 제공합니다.
	 */
	class LightBase : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 해당 컴포넌트가 활성화되어 월드 광원으로 등록될 때 호출됩니다.
		 */
		void OnEnable(SystemContext&) override;

		/**
		 * @brief 해당 컴포넌트가 비활성화되어 월드 광원에서 해제될 때 호출됩니다.
		 */
		void OnDisable(SystemContext&) override;

		/**
		 * @brief 해당 광원의 종류를 반환합니다.
		 * @return 렌더러가 슬롯을 선택할 때 사용하는 광원 종류
		 */
		[[nodiscard]] virtual LightType GetLightType() const noexcept = 0;

		/**
		 * @brief 해당 광원의 렌더링에 사용할 월드 공간 데이터를 반환합니다.
		 * @return 광원에 적용되는 셰이더 상수
		 */
		[[nodiscard]] virtual LightConstants GetLightConstants() const noexcept = 0;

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
