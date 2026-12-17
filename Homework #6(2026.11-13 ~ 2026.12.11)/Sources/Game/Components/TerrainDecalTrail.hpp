/**
 * @file
 * @brief 전차의 이동 경로를 따라 지형 데칼 궤도 자국을 누적하는 컴포넌트를 선언합니다.
 */

#pragma once

#include <array>
#include <optional>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

namespace TUK
{
	class DecalProjector;
	class TextureAsset;
}

class TankControllerBase;

/**
 * @class TerrainDecalTrail
 * @brief 소유 전차의 좌우 궤도 접지점을 추적해 지형 데칼 투영기에 궤도 자국을 기록합니다.
 */
class TerrainDecalTrail final : public TUK::ComponentBase
{
public:
	using TUK::ComponentBase::ComponentBase;

	/**
	 * @brief 첫 갱신 직전에 궤도 자국 텍스처를 불러옵니다.
	 * @param[in,out] context 에셋 서브시스템에 접근할 시스템 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

	/**
	 * @brief 일반 갱신 뒤 이동 거리를 계산해 지형 데칼을 투영합니다.
	 * @param[in,out] context 현재 프레임의 시스템 컨텍스트
	 */
	void OnLateUpdate(TUK::SystemContext& context) override;

	/**
	 * @brief 컴포넌트가 비활성화될 때 이전 접지 기록을 초기화합니다.
	 * @param[in,out] context 현재 프레임의 시스템 컨텍스트
	 */
	void OnDisable(TUK::SystemContext& context) override;

private:
	/**
	 * @struct TrailTrack
	 * @brief 궤도 한쪽의 이전 접지 위치와 다음 자국까지 남은 거리를 정의합니다.
	 */
	struct TrailTrack final
	{
		/**
		 * @brief 직전 프레임의 월드 접지 위치.
		 */
		std::optional<TUK::Vector3D<TUK::F32>> previousContact;

		/**
		 * @brief 다음 궤도 자국을 찍기까지 남은 수평 거리.
		 */
		TUK::F32 distanceToNext = 0.0f;
	};

	/**
	 * @brief 한쪽 궤도의 이동 거리에 맞춰 일정 간격으로 데칼을 투영합니다.
	 * @param[in,out] track 갱신할 궤도 추적 상태
	 * @param[in] contact 현재 프레임의 월드 접지 위치
	 * @param[in] width 궤도 자국의 폭
	 * @param[in,out] decals 자국을 기록할 지형 데칼 투영기
	 */
	void UpdateTrack(
		TrailTrack&                    track,
		const TUK::Vector3D<TUK::F32>& contact,
		TUK::F32                       width,
		TUK::DecalProjector&           decals) const;

	/**
	 * @brief 현재 액터에서 활성화된 궤도 제어 컴포넌트를 찾습니다.
	 * @return 궤도 접지 정보를 제공하는 컴포넌트, 없으면 널 값
	 */
	[[nodiscard]] const TankControllerBase* FindTrackController() const noexcept;

	/**
	 * @brief 좌우 궤도의 접지 추적 상태.
	 */
	std::array<TrailTrack, 2> tracks{};

	/**
	 * @brief 지형에 투영할 궤도 자국 텍스처.
	 */
	const TUK::TextureAsset* decalTexture = nullptr;
};
