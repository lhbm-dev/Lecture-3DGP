/**
 * @file
 * @brief 큐브맵 스카이박스 렌더러와 선택적 자동 회전을 OnStart에서 초기화하는 파생 액터를 선언합니다.
 */

#pragma once

#include <filesystem>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"

/**
 * @class SkyboxActor
 * @brief SkyboxRenderer와 큐브맵·머티리얼·자동 회전 컴포넌트를 OnStart에서 초기화하는 스카이박스 액터입니다.
 */
class SkyboxActor final : public TUK::Actor
{
public:
	/**
	 * @brief 해 큐브맵의 +Z 면에서 알파 가중 중심을 향하는 로컬 방향.
	 */
	inline static const TUK::Vector3D<TUK::F32> SUN_DIRECTION{ -0.301619f, 0.476966f, 1.0f };

	/**
	 * @brief 달 큐브맵의 +Z 면에서 알파 가중 중심을 향하는 로컬 방향.
	 */
	inline static const TUK::Vector3D<TUK::F32> MOON_DIRECTION{ 0.330908f, 0.555245f, 1.0f };

	using TUK::Actor::Actor;

	/**
	 * @brief 첫 갱신 직전에 큐브맵, 머티리얼과 선택적 자동 회전 컴포넌트를 초기화합니다.
	 * @param[in,out] context 에셋 서브시스템에 접근할 시스템 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

	/**
	 * @brief 내장 SkyboxRenderer 컴포넌트를 반환하며 없으면 생성해 부착합니다.
	 * @return SkyboxRenderer 컴포넌트 포인터
	 */
	[[nodiscard]] TUK::SkyboxRenderer* GetSkyboxRenderer();

	/**
	 * @brief 불러올 큐브맵 에셋 경로를 설정합니다.
	 * @param[in] path 큐브맵 에셋 경로
	 */
	void SetCubemapPath(std::filesystem::path path);

	/**
	 * @brief 불러올 스카이박스 머티리얼 경로를 설정합니다.
	 * @param[in] path 머티리얼 에셋 경로
	 */
	void SetMaterialPath(std::filesystem::path path);

	/**
	 * @brief 초기 Y축 회전 각도(도)를 설정합니다.
	 * @param[in] value 초기 Y축 회전 각도(도)
	 */
	void SetInitialYaw(TUK::F32 value) noexcept;

	/**
	 * @brief 초기 X축 회전 각도(도)를 설정합니다.
	 * @param[in] value 초기 X축 회전 각도(도)
	 */
	void SetInitialPitch(TUK::F32 value) noexcept;

	/**
	 * @brief 초당 Y축 자동 회전 속도(도)를 설정합니다.
	 * @param[in] value 초당 Y축 회전 속도(도, 0이면 정지)
	 */
	void SetYawSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 자동 회전 시 타임 스케일을 무시할지 설정합니다.
	 * @param[in] value 언스케일 경과 시간을 사용하려면 참
	 */
	void SetUseUnscaledTime(bool value) noexcept;

private:
	/**
	 * @brief 불러올 큐브맵 에셋 경로.
	 */
	std::filesystem::path cubemapPath;

	/**
	 * @brief 불러올 스카이박스 머티리얼 경로.
	 */
	std::filesystem::path materialPath = "Content/Materials/Skybox.tukmat";

	/**
	 * @brief 초기 Y축 회전 각도(도).
	 */
	TUK::F32 initialYaw = 0.0f;

	/**
	 * @brief 초기 X축 회전 각도(도).
	 */
	TUK::F32 initialPitch = 0.0f;

	/**
	 * @brief 초당 Y축 자동 회전 속도(도).
	 */
	TUK::F32 yawSpeed = 0.0f;

	/**
	 * @brief 자동 회전 시 타임 스케일 무시 여부.
	 */
	bool useUnscaledTime = false;
};
