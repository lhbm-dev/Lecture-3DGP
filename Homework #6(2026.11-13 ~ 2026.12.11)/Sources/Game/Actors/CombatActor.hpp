/**
 * @file
 * @brief 전투 액터의 컴포넌트 구성 알림과 공용 투사체 에셋 조회를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"

namespace TUK
{
	class MaterialAsset;
	class MeshAsset;
}

/**
 * @class CombatActor
 * @brief 전차와 제트기에 공통으로 필요한 시작 단계 인터페이스를 제공합니다.
 */
class CombatActor : public TUK::Actor
{
public:
	using TUK::Actor::Actor;

	/**
	 * @brief 전투 컴포넌트 구성이 완료되면 발생하는 이벤트를 반환합니다.
	 * @return 첫 갱신 전에 구독할 구성 완료 이벤트
	 */
	[[nodiscard]] TUK::Delegate<CombatActor*>& OnComponentsReady() noexcept;

protected:
	/**
	 * @struct ProjectileAssets
	 * @brief 투사체를 렌더링하는 에셋을 정의합니다.
	 */
	struct ProjectileAssets
	{
		/**
		 * @brief 투사체의 형상을 나타내는 메시.
		 */
		const TUK::MeshAsset* mesh;

		/**
		 * @brief 투사체 표면에 적용할 머티리얼.
		 */
		const TUK::MaterialAsset* material;
	};

	/**
	 * @brief 전차용 레트로 포탄 메시와 머티리얼을 불러옵니다.
	 * @param[in,out] context 에셋 서브시스템에 접근할 컨텍스트
	 * @return 전차 제어 컴포넌트에 연결할 포탄 에셋
	 */
	[[nodiscard]] static ProjectileAssets LoadTankProjectileAssets(TUK::SystemContext& context);

	/**
	 * @brief 비행 기체용 레트로 탄환 메시와 머티리얼을 불러옵니다.
	 * @param[in,out] context 에셋 서브시스템에 접근할 컨텍스트
	 * @return 비행 기체 제어 컴포넌트에 연결할 탄환 에셋
	 */
	[[nodiscard]] static ProjectileAssets LoadJetProjectileAssets(TUK::SystemContext& context);

	/**
	 * @brief 시작 콜백에서 전투 컴포넌트 구성이 완료되었음을 알립니다.
	 */
	void NotifyComponentsReady();

private:
	/**
	 * @brief 체력과 HUD 등의 구독자가 컴포넌트를 조회할 수 있는 시점의 알림.
	 */
	TUK::Delegate<CombatActor*> onComponentsReady;
};
