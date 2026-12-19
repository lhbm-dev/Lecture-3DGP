/**
 * @file
 * @brief 플레이어 모델의 가속 잔상 기록과 렌더링 인터페이스를 선언합니다.
 */

#pragma once

#include <array>
#include <optional>
#include <vector>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"

namespace TUK
{
	class MeshAsset;
	class TextureAsset;
}

/**
 * @class PlayerBoostTrail
 * @brief 플레이어가 가속으로 지나간 자리에 반투명한 모델 잔상을 표시합니다.
 */
class PlayerBoostTrail final : public TUK::ComponentBase
{
public:
	using ComponentBase::ComponentBase;

	/**
	 * @brief 해당 컴포넌트의 첫 갱신 직전에 호출됩니다.
	 */
	void OnStart(TUK::SystemContext& context) override;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate(TUK::SystemContext& context) override;

	/**
	 * @brief 새 모델 자세를 기록할지 설정합니다.
	 * @param[in] value 새 잔상을 기록하려면 참
	 */
	void SetEmitting(bool value) noexcept;

	/**
	 * @brief 현재 카메라의 깊이 버퍼를 사용해 남아 있는 잔상을 그립니다.
	 * @param[in,out] context 현재 렌더링의 시스템 컨텍스트
	 */
	void Draw(TUK::SystemContext& context) const;

private:
	/**
	 * @brief 동시에 남길 수 있는 잔상의 최대 수.
	 */
	static constexpr TUK::USize MAX_SNAPSHOT_COUNT = 4;

	/**
	 * @brief 연속 가속 중 모델 자세를 기록하는 시간 간격.
	 */
	static constexpr TUK::F32 CAPTURE_INTERVAL = 0.08f;

	/**
	 * @brief 한 잔상이 완전히 사라지기까지의 시간.
	 */
	static constexpr TUK::F32 SNAPSHOT_LIFETIME = 0.32f;

	/**
	 * @brief 잔상 파이프라인이 사용하는 컬러 타깃 형식.
	 */
	static constexpr DXGI_FORMAT TARGET_FORMAT = DXGI_FORMAT_R8G8B8A8_UNORM;

	/**
	 * @struct MeshPose
	 * @brief 한 메시의 기록 시점 자세를 정의합니다.
	 */
	struct MeshPose
	{
		/**
		 * @brief 잔상을 그릴 때 원본 모델과 공유하는 메시 에셋.
		 */
		const TUK::MeshAsset* mesh;

		/**
		 * @brief 기록한 모델 부품의 베이스 컬러 텍스처.
		 */
		const TUK::TextureAsset* baseTexture;

		/**
		 * @brief 원본 머티리얼과 메시 렌더러의 기본 색상.
		 */
		TUK::ColorRGBA<TUK::F32> baseColor;

		/**
		 * @brief 해당 메시를 기록한 시점의 월드 변환.
		 */
		TUK::Matrix4x4<TUK::F32> world;
	};

	/**
	 * @struct Snapshot
	 * @brief 한 시점의 모델 자세와 잔여 표시 시간을 정의합니다.
	 */
	struct Snapshot
	{
		/**
		 * @brief 모델을 구성하는 가시 메시의 기록된 자세.
		 */
		std::vector<MeshPose> poses;

		/**
		 * @brief 잔상이 사라지기까지 남은 시간.
		 */
		TUK::F32 remainingTime = 0.0f;
	};

	/**
	 * @brief 반투명 잔상을 그릴 때 사용하는 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> pipeline;

	/**
	 * @brief 최신 모델 자세를 순환하며 덮어쓰는 잔상 배열.
	 */
	std::array<Snapshot, MAX_SNAPSHOT_COUNT> snapshots;

	/**
	 * @brief 다음 모델 자세를 기록할 잔상 배열 인덱스.
	 */
	TUK::USize nextSnapshot = 0;

	/**
	 * @brief 다음 자세 기록까지 남은 시간.
	 */
	TUK::F32 captureCooldown = 0.0f;

	/**
	 * @brief 새 모델 자세를 기록할지 여부.
	 */
	bool emitting = false;
};
