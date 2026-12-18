/**
 * @file
 * @brief 디스플레이 크기에 맞춘 카메라 컴포넌트를 OnStart에서 초기화하는 파생 액터를 선언합니다.
 */

#pragma once

#include <string>
#include <string_view>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"

class PlayerCameraController;

/**
 * @class CameraActor
 * @brief Camera 컴포넌트와 디스플레이 기반 뷰포트·시저 영역 초기화를 OnStart에서 수행하는 카메라 액터입니다.
 */
class CameraActor : public TUK::Actor
{
public:
	using TUK::Actor::Actor;

	/**
	 * @brief 첫 갱신 직전에 디스플레이 클라이언트 크기로 카메라와 선택적 플레이어 추적 컨트롤러를 초기화합니다.
	 * @param[in,out] context 디스플레이와 입력 서브시스템에 접근할 시스템 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

	/**
	 * @brief 내장 Camera 컴포넌트를 반환하며 없으면 생성해 부착합니다.
	 * @return Camera 컴포넌트 포인터
	 */
	[[nodiscard]] TUK::Camera* GetCamera();

	/**
	 * @brief 내장 PlayerCameraController 컴포넌트를 반환하며 없으면 생성해 부착합니다.
	 * @return PlayerCameraController 컴포넌트 포인터
	 */
	[[nodiscard]] PlayerCameraController* GetPlayerCameraController();

	/**
	 * @brief 화면 초기화 색상을 설정합니다.
	 * @param[in] value 클리어 색상
	 */
	void SetClearColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept;

	/**
	 * @brief 수직 시야각(도)을 설정합니다.
	 * @param[in] value 시야각(0 이하이면 기본값 유지)
	 */
	void SetFieldOfView(TUK::F32 value) noexcept;

	/**
	 * @brief 원거리 절단면 거리를 설정합니다.
	 * @param[in] value 원거리 절단면 거리(0 이하이면 기본값 유지)
	 */
	void SetFarPlane(TUK::F32 value) noexcept;

	/**
	 * @brief 플레이어 카메라 컨트롤러 및 커서 가두기 초기화를 사용할지 설정합니다.
	 * @param[in] value 플레이어 추적 카메라로 초기화하려면 참
	 */
	void SetPlayerCameraEnabled(bool value) noexcept;

	/**
	 * @brief 디스플레이가 없을 때 출력할 단언 메시지를 설정합니다.
	 * @param[in] value 단언 메시지
	 */
	void SetMissingDisplayMessage(std::string_view value);

private:
	/**
	 * @brief 화면 초기화 색상.
	 */
	TUK::ColorRGBA<TUK::F32> clearColor = TUK::ColorRGBA<TUK::F32>::GetBlack();

	/**
	 * @brief 수직 시야각(도). 0 이하이면 기본값을 유지합니다.
	 */
	TUK::F32 fieldOfView = 0.0f;

	/**
	 * @brief 원거리 절단면 거리. 0 이하이면 기본값을 유지합니다.
	 */
	TUK::F32 farPlane = 0.0f;

	/**
	 * @brief 플레이어 추적 카메라 및 커서 가두기 활성화 여부.
	 */
	bool isPlayerCamera = false;

	/**
	 * @brief 디스플레이가 없을 때 출력할 단언 메시지.
	 */
	std::string missingDisplayMessage = "화면을 표시할 디스플레이가 없습니다.";
};
