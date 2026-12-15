/**
 * @file
 * @brief 튜토리얼 스테이지 장면을 선언합니다.
 */

#pragma once

#include "Scene_Stage.hpp"

/**
 * @class Scene_Level0
 * @brief 튜토리얼 장면의 플레이 요소를 구성합니다.
 */
class Scene_Level0 final : public Scene_Stage
{
public:
	Scene_Level0() noexcept = default;
	~Scene_Level0() noexcept override = default;

protected:
	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

	/**
	 * @brief 지형 경로를 반환합니다.
	 * @return 지형 경로
	 */
	[[nodiscard]] std::wstring_view GetTerrainPath() const noexcept override;

	/**
	 * @brief 지형 머티리얼 경로를 반환합니다.
	 * @return 지형 머티리얼 경로
	 */
	[[nodiscard]] std::wstring_view GetTerrainMaterialPath() const noexcept override;

	/**
	 * @brief 지형 객체 이름을 반환합니다.
	 * @return 지형 객체 이름
	 */
	[[nodiscard]] std::wstring_view GetTerrainObjectName() const noexcept override;

	/**
	 * @brief 플레이어 생성 위치를 반환합니다.
	 * @return 플레이어 생성 위치
	 */
	[[nodiscard]] TUK::Vector3D GetPlayerSpawnPosition() const noexcept override;

	/**
	 * @brief 플레이어 충돌체 크기를 반환합니다.
	 * @return 플레이어 충돌체 크기
	 */
	[[nodiscard]] TUK::Vector3D GetPlayerColliderSize() const noexcept override;

	/**
	 * @brief 플레이어 충돌체 중심을 반환합니다.
	 * @return 플레이어 충돌체 중심
	 */
	[[nodiscard]] TUK::Vector3D GetPlayerColliderCenter() const noexcept override;

	/**
	 * @brief 적 생성 영역의 반폭을 반환합니다.
	 * @return 적 생성 영역의 반폭
	 */
	[[nodiscard]] TUK::Vector3D GetEnemySpawnHalfExtents() const noexcept override;

	/**
	 * @brief 적 생성 개수를 반환합니다.
	 * @return 적 생성 개수
	 */
	[[nodiscard]] int GetEnemySpawnCount() const noexcept override;

	/**
	 * @brief 조명 방향을 반환합니다.
	 * @return 조명 방향
	 */
	[[nodiscard]] TUK::Vector3D GetLightDirection() const noexcept override;

	/**
	 * @brief 하늘 배경 색상을 반환합니다.
	 * @return 하늘 배경 색상
	 */
	[[nodiscard]] TUK::ColorRGBA GetSkyColor() const noexcept override;
};
