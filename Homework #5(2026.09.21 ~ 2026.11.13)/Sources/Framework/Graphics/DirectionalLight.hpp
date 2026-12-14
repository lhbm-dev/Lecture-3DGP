/**
 * @file
 * @brief 장면 렌더링에 사용하는 방향광과 주변광 속성 컴포넌트를 선언합니다.
 */

#pragma once

#include <algorithm>

#include "../Core/Common.hpp"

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
		void OnEnable() override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable() override;

		/**
		 * @brief 색상을 반환합니다.
		 * @return 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 색상을 지정합니다.
		 * @param[in] value 새로 설정할 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 투명도를 제외한 적색·녹색·청색 색상을 반환합니다.
		 * @return 투명도를 제외한 적색·녹색·청색 색상
		 */
		[[nodiscard]] ColorRGB<F32> GetColorRGB() const noexcept;

		/**
		 * @brief 색상을 지정합니다.
		 * @param[in] value 새로 설정할 색상
		 */
		void SetColor(const ColorRGB<F32>& value) noexcept;

		/**
		 * @brief 세기를 반환합니다.
		 * @return 세기
		 */
		[[nodiscard]] F32 GetIntensity() const noexcept;

		/**
		 * @brief 세기를 지정합니다.
		 * @param[in] value 새로 설정할 세기
		 */
		void SetIntensity(F32 value) noexcept;

		/**
		 * @brief 주변광 색상을 반환합니다.
		 * @return 주변광 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetAmbientColor() const noexcept;

		/**
		 * @brief 주변광 색상을 지정합니다.
		 * @param[in] value 새로 설정할 주변광 색상
		 */
		void SetAmbientColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 투명도를 제외한 적색·녹색·청색 주변광 색상을 반환합니다.
		 * @return 투명도를 제외한 적색·녹색·청색 주변광 색상
		 */
		[[nodiscard]] ColorRGB<F32> GetAmbientColorRGB() const noexcept;

		/**
		 * @brief 주변광 색상을 지정합니다.
		 * @param[in] value 새로 설정할 주변광 색상
		 */
		void SetAmbientColor(const ColorRGB<F32>& value) noexcept;

		/**
		 * @brief 방향을 반환합니다.
		 * @return 방향
		 */
		[[nodiscard]] Vector3D<F32> GetDirection() const noexcept;

		/**
		 * @brief 방향을 지정합니다.
		 * @param[in] value 새로 설정할 방향
		 */
		void SetDirection(const Vector3D<F32>& value) noexcept;

		/**
		 * @brief 광원을 향하는 방향을 반환합니다.
		 * @return 광원을 향하는 방향
		 */
		[[nodiscard]] Vector3D<F32> GetToLightDirection() const noexcept;

		/**
		 * @brief 조명 방향 계산에 게임 객체의 회전을 사용하는지 확인합니다.
		 * @return 조명 방향에 해당 객체의 회전을 사용하는지 여부
		 */
		[[nodiscard]] bool IsUsingTransformRotation() const noexcept;

		/**
		 * @brief 조명 방향 계산에 게임 객체의 회전 사용 여부를 설정합니다.
		 * @param[in] value 게임 객체의 회전으로 조명 방향을 정하려면 참
		 */
		void SetUseTransformRotation(bool value) noexcept;

		/**
		 * @brief 실제로 적용되는 색상을 반환합니다.
		 * @return 실제로 적용되는 색상
		 */
		[[nodiscard]] ColorRGBA<F32> GetEffectiveColor() const noexcept;

		/**
		 * @brief 실제로 적용되는 주변광 색상을 반환합니다.
		 * @return 실제로 적용되는 주변광 색상
		 */
		[[nodiscard]] ColorRGBA<F32> GetEffectiveAmbientColor() const noexcept;

		/**
		 * @brief 셰이더에 전달할 방향성 조명 상수 데이터를 생성해 반환합니다.
		 * @return 방향성 조명 상수 구조체
		 */
		[[nodiscard]] DirectionalLightConstants GetConstants() const noexcept;

	private:
		/**
		 * @brief 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 주변광 색상.
		 */
		ColorRGBA<F32> ambientColor{ 0.15f, 0.15f, 0.15f, 1.0f };

		/**
		 * @brief 방향.
		 */
		Vector3D<F32> direction{ -0.5f, -1.0f, 0.5f };

		/**
		 * @brief 세기.
		 */
		F32 intensity = 1.0f;

		/**
		 * @brief 변환 회전 여부.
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
