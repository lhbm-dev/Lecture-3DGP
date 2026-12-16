/**
 * @file
 * @brief 월드 위치와 유효 범위를 가진 점광원 컴포넌트를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/Vector3D.hpp"

#include "LightBase.hpp"

namespace TUK
{
	/**
	 * @class PointLight
	 * @brief 소유 엔티티의 월드 위치에서 사방으로 빛을 비추는 점광원 기능을 제공합니다.
	 */
	class PointLight final : public LightBase
	{
	public:
		explicit PointLight(Entity* entity) noexcept;

		/**
		 * @brief 해당 광원의 종류를 반환합니다.
		 * @return 점광원 종류
		 */
		[[nodiscard]] LightType GetLightType() const noexcept override;

		/**
		 * @brief 해당 광원의 렌더링에 사용할 월드 공간 데이터를 반환합니다.
		 * @return 종류에 해당하는 광원 데이터
		 */
		[[nodiscard]] LightConstants GetLightConstants() const noexcept override;

		/**
		 * @brief 소유 엔티티의 월드 위치를 반환합니다.
		 * @return 빛이 시작되는 월드 좌표
		 */
		[[nodiscard]] Vector3D<F32> GetPosition() const noexcept;

		/**
		 * @brief 해당 광원이 영향을 미치는 최대 거리를 반환합니다.
		 * @return 월드 단위로 측정한 유효 범위
		 */
		[[nodiscard]] F32 GetRange() const noexcept;

		/**
		 * @brief 지정한 월드 거리에서 광원의 기여도가 0이 되도록 범위를 설정합니다.
		 * @param[in] value 유효 범위, 양의 유한값이 아니면 0으로 처리
		 */
		void SetRange(F32 value) noexcept;

	private:
		/**
		 * @brief 광원에서 빛이 도달하는 최대 월드 거리.
		 */
		F32 range = 10.0f;
	};
}
