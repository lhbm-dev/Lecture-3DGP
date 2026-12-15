/**
 * @file
 * @brief 입력에 따른 플레이어 이동, 사격 및 충돌 판정을 담당하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class PlayerController
 * @brief 입력에 따른 플레이어의 이동과 공격을 처리합니다.
 */
class PlayerController final : public TUK::Component
{
public:
	PlayerController() = default;
	~PlayerController() override = default;

protected:
	/**
	 * @brief 해당 컴포넌트의 첫 일반 갱신 직전에 호출됩니다.
	 */
	void OnStart() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

	/**
	 * @brief 충돌이 시작될 때 호출됩니다.
	 * @param[in] other 충돌한 상대 충돌체
	 */
	void OnCollisionEnter(TUK::Collider* other) override;

private:
	/**
	 * @brief 지정한 바닥 제외 조건으로 플레이어 객체의 충돌을 검사합니다.
	 * @param ignoreFloor 바닥을 검사 대상에서 제외하려면 true
	 * @return 지정한 대상과 해당 객체의 충돌 여부
	 */
	[[nodiscard]] bool IsColliding(bool ignoreFloor);

	/**
	 * @brief 현재 장면의 지형 리소스와 지형 변환을 찾아 캐시합니다.
	 */
	void CacheTerrain();

	/**
	 * @brief 해당 객체가 지형과 충돌 중인지 확인합니다.
	 * @return 지정한 대상과 지형의 충돌 여부
	 */
	[[nodiscard]] bool IsCollidingWithTerrain() const;

	/**
	 * @brief 게임 오버 상태로 전환합니다.
	 * @param causeName 게임 오버를 유발한 충돌 대상 이름
	 * @param causeTag 게임 오버를 유발한 충돌 대상 태그
	 */
	void TriggerGameOver(std::wstring_view causeName, std::wstring_view causeTag);

	/**
	 * @brief 플레이어 포탑 머리 변환.
	 */
	TUK::Transform* headTransform{ nullptr };

	/**
	 * @brief 지형.
	 */
	TUK::Terrain* terrain{ nullptr };

	/**
	 * @brief 지형 변환.
	 */
	TUK::Transform* terrainTransform{ nullptr };

	/**
	 * @brief 이동 속도.
	 */
	float moveSpeed{ 40.0f };

	/**
	 * @brief 고도 속도.
	 */
	float altitudeSpeed{ 30.0f };

	/**
	 * @brief 회전 속도.
	 */
	float rotationSpeed{ 180.0f };

	/**
	 * @brief 다음 발사가 가능한 시점을 판정하는 시간값.
	 */
	float fireTimer{ 0.0f };

	/**
	 * @brief 발사한 뒤 다음 발사까지 필요한 최소 간격.
	 */
	float fireCooldown{ 0.2f };

	/**
	 * @brief 발사체 속도.
	 */
	float projectileSpeed{ 150.0f };

	/**
	 * @brief 발사체 수명.
	 */
	float projectileLifetime{ 4.0f };

	/**
	 * @brief 지형 충돌 판정 시 허용하는 여유 높이.
	 */
	float terrainCrashMargin{ 0.25f };

	/**
	 * @brief 게임 오버 발생 여부.
	 */
	bool gameOverTriggered{ false };
};
