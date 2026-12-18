/**
 * @file
 * @brief 기동·제어 가능한 캐릭터 액터의 공통 기반 클래스를 선언합니다.
 */

#pragma once

#include "../Core/Delegate.hpp"

#include "Actor.hpp"

namespace TUK
{
	/**
	 * @class Character
	 * @brief 이동 및 제어가 가능한 액터의 공통 기반 클래스로 컴포넌트 구성 완료 알림을 제공합니다.
	 */
	class Character : public Actor
	{
	public:
		using Actor::Actor;

		/**
		 * @brief 캐릭터 컴포넌트 구성이 완료되면 발생하는 이벤트를 반환합니다.
		 * @return 첫 갱신 전에 구독할 구성 완료 이벤트
		 */
		[[nodiscard]] Delegate<Character*>& OnComponentsReady() noexcept;

	protected:
		/**
		 * @brief 시작 단계에서 캐릭터 컴포넌트 구성이 완료되었음을 구독자에게 알립니다.
		 */
		void NotifyComponentsReady();

	private:
		/**
		 * @brief 체력과 HUD 등의 구독자가 컴포넌트를 조회할 수 있는 시점의 알림.
		 */
		Delegate<Character*> onComponentsReady;
	};

	inline Delegate<Character*>& Character::OnComponentsReady() noexcept
	{
		return onComponentsReady;
	}
}
