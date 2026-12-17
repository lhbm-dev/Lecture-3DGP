/**
 * @file
 * @brief 타이틀 메뉴와 플레이어 기체 미리보기 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

class MyGame;

/**
 * @class World_Title
 * @brief 타이틀 메뉴와 플레이어 기체 미리보기를 제공합니다.
 */
class World_Title : public TUK::WorldBase
{
public:
	/**
	 * @brief 해당 월드에 들어갈 때 호출됩니다.
	 */
	void OnEnter(TUK::SystemContext& context) override;

	/**
	 * @brief 매 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate(TUK::SystemContext& context) override;

private:
	/**
	 * @brief 낮·밤 큐브맵과 구름 레이어를 타이틀 구도에 맞춰 배치합니다.
	 * @param[in,out] assets 큐브맵과 머티리얼을 불러올 서브시스템
	 */
	void CreateSkyboxes(TUK::AssetSubsystem* assets);

	/**
	 * @brief 우상단 타이틀과 메뉴를 배치하고 미리보기 및 레벨 시작 동작을 연결합니다.
	 * @param[in,out] assets 글꼴과 머티리얼을 불러올 서브시스템
	 * @param[in,out] game 레벨 시작을 요청할 게임
	 * @param[in] clientSize 타이틀을 표시할 클라이언트 영역의 크기
	 */
	void CreateMenu(TUK::AssetSubsystem* assets, MyGame& game, const TUK::Vector2D<TUK::I32>& clientSize);

	/**
	 * @brief 전환 진행도에 따라 하늘과 지면 및 조명을 갱신합니다.
	 * @param[in] nightBlend 낮에서 밤으로 진행한 비율
	 */
	void ApplyEnvironment(TUK::F32 nightBlend);

	/**
	 * @brief 지면 가까이에서 기체를 비추는 카메라의 변환.
	 */
	TUK::Transform* cameraTransform = nullptr;

	/**
	 * @brief 낮·밤 하늘 위에 합성할 구름 레이어의 렌더러.
	 */
	TUK::SkyboxRenderer* cloudSkybox = nullptr;

	/**
	 * @brief 전환 중 암석과 초지 텍스처를 교차 블렌딩하는 지면 렌더러.
	 */
	TUK::MeshRenderer* terrainRenderer = nullptr;

	/**
	 * @brief 낮하늘 위에 합성할 밤하늘 렌더러.
	 */
	TUK::SkyboxRenderer* nightSkybox = nullptr;

	/**
	 * @brief 기체와 지형을 비추는 방향광.
	 */
	TUK::DirectionalLight* titleLight = nullptr;

	/**
	 * @brief 전차 전시 모델의 루트 변환.
	 */
	TUK::Transform* tankTransform = nullptr;

	/**
	 * @brief 헬기 전시 모델의 루트 변환.
	 */
	TUK::Transform* aircraftTransform = nullptr;

	/**
	 * @brief 카메라를 한 바퀴 돌리는 전환의 진행 비율.
	 */
	TUK::F32 turnProgress = 1.0f;

	/**
	 * @brief 구름 레이어의 수평 회전 각도(도).
	 */
	TUK::F32 cloudYaw = 0.0f;

	/**
	 * @brief 현재 미리보기 대상으로 헬기를 선택했는지 여부.
	 */
	bool isAircraftSelected = false;

	/**
	 * @brief 전시 위치에 현재 헬기를 표시하는지 여부.
	 */
	bool isAircraftVisible = false;

	/**
	 * @brief 진행 중인 회전이 헬기 전시로 이어지는지 여부.
	 */
	bool isTurnToAircraft = false;
};
