/**
 * @file
 * @brief 기동·제어 가능한 캐릭터 액터의 공통 기반 클래스 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Character.hpp"

namespace TUK
{
	void Character::NotifyComponentsReady()
	{
		onComponentsReady.Broadcast(this);
	}
}
