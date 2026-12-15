/**
 * @file
 * @brief 플레이 장면의 객체 배치, 점수 표시 및 카메라 전환을 관리하는 장면을 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class Scene_Game
 * @brief 플레이 장면을 구성하고 게임 객체를 배치합니다.
 */
class Scene_Game : public TUK::Scene
{
public:
	~Scene_Game() override = default;

	/**
	 * @brief 플레이어 점수를 반환합니다.
	 * @return 플레이어 점수
	 */
	[[nodiscard]] static std::size_t GetPlayerScore();

	/**
	 * @brief 플레이어 점수를 지정합니다.
	 * @param score 설정할 플레이어 점수
	 */
	static void SetPlayerScore(std::size_t score);

	/**
	 * @brief 플레이어 점수를 추가합니다.
	 * @param score 추가할 점수
	 */
	static void AddPlayerScore(std::size_t score);

protected:
	/**
	 * @brief 해당 장면을 불러오는 단계에서 호출됩니다.
	 */
	void OnLoad() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

	/**
	 * @brief 해당 렌더링 단계에서 호출됩니다.
	 */
	void OnRender() override;

private:
	/**
	 * @brief 원근 카메라와 직교 카메라 간의 활성 상태를 전환합니다.
	 */
	void ToggleCameraProjection();

	/**
	 * @brief 카메라 설정을 적용합니다.
	 * @param[in] newCamera 뷰포트와 클립 평면 설정을 적용할 카메라
	 */
	void ApplyCameraSettings(TUK::Camera* newCamera) const;

	/**
	 * @brief 플레이어 점수.
	 */
	static std::size_t playerScore;

	/**
	 * @brief 점수 텍스트 뷰.
	 */
	TUK::TextView* scoreTextView{ nullptr };

	/**
	 * @brief 카메라 객체.
	 */
	TUK::Object* cameraObject{ nullptr };

	/**
	 * @brief 직교 카메라 활성 여부.
	 */
	bool isOrthographicCameraActive{ false };
};
