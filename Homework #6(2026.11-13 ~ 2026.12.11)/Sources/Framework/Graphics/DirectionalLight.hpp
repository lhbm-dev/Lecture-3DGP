/**
 * @file
 * @brief 월드 렌더링에서 사용할 방향광과 주변광 속성을 선언합니다.
 */

#pragma once

#include <algorithm>

#include "../Core/Types.hpp"

#include "../Math/ColorRGB.hpp"
#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector3D.hpp"

#include "../Objects/Component.hpp"

#include "GPUConstants.hpp"

namespace TUK
{
	/**
	 * @class DirectionalLight
	 * @brief 월드 렌더링에서 사용할 방향광과 주변광 속성을 제공합니다.
	 */
	class DirectionalLight final : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		void OnEnable(SystemContext&) override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable(SystemContext&) override;

		/**
		 * @brief 해당 방향광이 비추는 RGBA 색상을 반환합니다.
		 * @return 광원 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 지정한 RGBA 값으로 해당 방향광의 색상을 설정합니다.
		 * @param[in] value 새로 설정할 광원 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 해당 방향광의 알파를 제외한 RGB 색상을 반환합니다.
		 * @return 알파를 제외한 광원 색상
		 */
		[[nodiscard]] ColorRGB<F32> GetColorRGB() const noexcept;

		/**
		 * @brief 지정한 RGB 값으로 해당 방향광의 색상을 설정합니다.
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
		 * @brief 해당 방향광과 함께 적용되는 주변광 RGBA 색상을 반환합니다.
		 * @return 주변광 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetAmbientColor() const noexcept;

		/**
		 * @brief 지정한 RGBA 값으로 주변광 색상을 설정합니다.
		 * @param[in] value 새로 설정할 주변광 색상
		 */
		void SetAmbientColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 알파를 제외한 주변광 RGB 색상을 반환합니다.
		 * @return 알파를 제외한 주변광 색상
		 */
		[[nodiscard]] ColorRGB<F32> GetAmbientColorRGB() const noexcept;

		/**
		 * @brief 지정한 RGB 값으로 주변광 색상을 설정합니다.
		 * @param[in] value 새로 설정할 주변광 RGB 색상
		 */
		void SetAmbientColor(const ColorRGB<F32>& value) noexcept;

		/**
		 * @brief 빛이 진행하는 정규화된 월드 방향 벡터를 반환합니다.
		 * @return 해당 광원에서 빛이 진행하는 방향
		 */
		[[nodiscard]] Vector3D<F32> GetDirection() const noexcept;

		/**
		 * @brief 지정한 벡터로 빛이 진행할 기준 방향을 설정합니다.
		 * @param[in] value 엔티티의 회전을 적용하기 전의 빛 진행 방향
		 */
		void SetDirection(const Vector3D<F32>& value) noexcept;

		/**
		 * @brief 표면에서 광원 쪽을 향하는 반대 방향 벡터를 반환합니다.
		 * @return 빛의 진행 방향과 반대로 광원을 향하는 방향
		 */
		[[nodiscard]] Vector3D<F32> GetToLightDirection() const noexcept;

		/**
		 * @brief 빛의 방향을 소유 엔티티의 변환 회전으로 결정하는지 확인합니다.
		 * @return 소유 엔티티의 회전 사용 여부
		 */
		[[nodiscard]] bool IsUsingTransformRotation() const noexcept;

		/**
		 * @brief 지정한 값에 따라 광원 방향을 소유 엔티티의 회전으로 결정할지 설정합니다.
		 * @param[in] value 소유 엔티티의 회전을 따르려면 참, 직접 지정한 빛 방향을 쓰려면 거짓
		 */
		void SetUseTransformRotation(bool value) noexcept;

		/**
		 * @brief 밝기 세기를 곱해 실제로 셰이딩에 적용되는 광원 색상을 반환합니다.
		 * @return 세기가 반영된 유효 광원 색상
		 */
		[[nodiscard]] ColorRGBA<F32> GetEffectiveColor() const noexcept;

		/**
		 * @brief 밝기 세기를 곱해 실제로 셰이딩에 적용되는 주변광 색상을 반환합니다.
		 * @return 세기가 반영된 유효 주변광 색상
		 */
		[[nodiscard]] ColorRGBA<F32> GetEffectiveAmbientColor() const noexcept;

		/**
		 * @brief 셰이더에 전달할 방향광 상수 데이터를 반환합니다.
		 * @return 셰이더에 전달할 빛 방향, 세기, 광원 색상, 주변광 색상
		 */
		[[nodiscard]] DirectionalLightConstants GetConstants() const noexcept;

	private:
		/**
		 * @brief 해당 방향광이 대상에 비추는 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 간접 조명 표현에 사용하는 주변광 색상.
		 */
		ColorRGBA<F32> ambientColor{ 0.15f, 0.15f, 0.15f, 1.0f };

		/**
		 * @brief 객체 회전이 적용되기 전의 빛 진행 방향.
		 */
		Vector3D<F32> direction{ -0.5f, -1.0f, 0.5f };

		/**
		 * @brief 광원 색상에 적용하는 밝기 배율.
		 */
		F32 intensity = 1.0f;

		/**
		 * @brief 객체의 회전으로 광원 방향을 결정할지 여부.
		 */
		bool useTransformRotation = true;
	};

	inline const ColorRGBA<F32>& DirectionalLight::GetColor() const noexcept
	{
		return color;
	}

	inline void DirectionalLight::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
	}

	inline ColorRGB<F32> DirectionalLight::GetColorRGB() const noexcept
	{
		return color.ToColorRGB();
	}

	inline void DirectionalLight::SetColor(const ColorRGB<F32>& value) noexcept
	{
		color = value.ToColorRGBA(1.0f);
	}

	inline F32 DirectionalLight::GetIntensity() const noexcept
	{
		return intensity;
	}

	inline void DirectionalLight::SetIntensity(F32 value) noexcept
	{
		intensity = std::max(0.0f, value);
	}

	inline const ColorRGBA<F32>& DirectionalLight::GetAmbientColor() const noexcept
	{
		return ambientColor;
	}

	inline void DirectionalLight::SetAmbientColor(const ColorRGBA<F32>& value) noexcept
	{
		ambientColor = value;
	}

	inline ColorRGB<F32> DirectionalLight::GetAmbientColorRGB() const noexcept
	{
		return ambientColor.ToColorRGB();
	}

	inline void DirectionalLight::SetAmbientColor(const ColorRGB<F32>& value) noexcept
	{
		ambientColor = value.ToColorRGBA(1.0f);
	}

	inline void DirectionalLight::SetDirection(const Vector3D<F32>& value) noexcept
	{
		direction = value;
	}

	inline Vector3D<F32> DirectionalLight::GetToLightDirection() const noexcept
	{
		return -GetDirection();
	}

	inline bool DirectionalLight::IsUsingTransformRotation() const noexcept
	{
		return useTransformRotation;
	}

	inline void DirectionalLight::SetUseTransformRotation(bool value) noexcept
	{
		useTransformRotation = value;
	}

	inline ColorRGBA<F32> DirectionalLight::GetEffectiveColor() const noexcept
	{
		return color * intensity;
	}

	inline ColorRGBA<F32> DirectionalLight::GetEffectiveAmbientColor() const noexcept
	{
		return ambientColor * intensity;
	}
}
