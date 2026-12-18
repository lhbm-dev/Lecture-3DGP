/**
 * @file
 * @brief 발사체 이동, 명중 판정과 피격 대상 처리 인터페이스를 선언합니다.
 */

#pragma once

#include <array>
#include <memory>
#include <string>
#include <string_view>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

#ifdef _DEBUG
namespace TUK
{
	class MaterialAsset;
}
#endif

/**
 * @class ProjectileController
 * @brief 발사체 이동, 명중 판정과 피격 대상 처리 기능을 제공합니다.
 */
class ProjectileController final : public TUK::ComponentBase
{
public:
	/**
	 * @struct BezierPattern
	 * @brief 표적으로 향하는 두 제어점의 좌우·상하 오프셋을 정의합니다.
	 */
	struct BezierPattern
	{
		/**
		 * @brief 첫 제어점의 조준 방향 기준 좌우·상하 오프셋 비율.
		 */
		TUK::Vector2D<TUK::F32> departureOffset{};

		/**
		 * @brief 둘째 제어점의 조준 방향 기준 좌우·상하 오프셋 비율.
		 */
		TUK::Vector2D<TUK::F32> arrivalOffset{};
	};

	using ComponentBase::ComponentBase;

	/**
	 * @brief 해당 컴포넌트의 첫 갱신 직전에 호출됩니다.
	 */
	void OnStart(TUK::SystemContext&) override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate(TUK::SystemContext&) override;

	/**
	 * @brief 월드에 남아 있는 활성 적 기체를 확인합니다.
	 * @param[in] world 표적을 확인할 월드
	 * @param[in] target 선택할 때 기록한 표적 주소
	 * @return 확인된 표적, 유효하지 않으면 널 포인터
	 */
	[[nodiscard]] static const TUK::Actor* FindActiveTarget(
		const TUK::WorldBase* world,
		const TUK::Actor*     target) noexcept;

	/**
	 * @brief 지정한 기체를 향해 휘어지는 비행을 시작합니다.
	 * @param[in] target 발사 시 유효한 표적 기체
	 * @param[in] pattern 궤적의 두 제어점에 적용할 오프셋 패턴
	 */
	void SetBezierFlight(const TUK::Actor* target, const BezierPattern& pattern);

#ifdef _DEBUG
	/**
	 * @brief 발사체의 포구 기준점과 비행·예측 궤적 기즈모를 그리는 단계에서 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnDrawGizmos(TUK::SystemContext& context) override;

	/**
	 * @brief 발사체 궤적 및 포구 디버그 기즈모 표시가 활성화되어 있는지 반환합니다.
	 * @return 발사체 디버그 기즈모가 켜져 있으면 참
	 */
	[[nodiscard]] static bool IsDebugGizmoEnabled() noexcept;

	/**
	 * @brief 발사체 궤적 및 포구 디버그 기즈모 표시 여부를 설정합니다.
	 * @param[in] enabled 발사체 디버그 기즈모를 표시하려면 참
	 */
	static void SetDebugGizmoEnabled(bool enabled) noexcept;
#endif

	/**
	 * @brief 지정한 방향으로 발사체를 조준할 회전을 계산합니다.
	 * @param[in] direction 발사 방향
	 * @return 발사 방향의 회전
	 */
	[[nodiscard]] static TUK::Quaternion<TUK::F32> ComputeAimRotation(
		const TUK::Vector3D<TUK::F32>& direction) noexcept;

	/**
	 * @brief 새 발사체의 외형에 적용할 균일 배율을 무작위로 정합니다.
	 * @return 발사체 메시의 크기 배율
	 */
	[[nodiscard]] static TUK::Vector3D<TUK::F32> SampleVisualScale();

	/**
	 * @brief 전투 스테이지의 포구 위치에서 연기를 방출합니다.
	 * @param[in,out] world 발사체가 생성된 월드
	 * @param[in] position 포구의 월드 위치
	 * @param[in] direction 발사체의 월드 공간 진행 방향
	 */
	static void SpawnMuzzleSmoke(
		TUK::WorldBase* world,
		const TUK::Vector3D<TUK::F32>& position,
		const TUK::Vector3D<TUK::F32>& direction);

	/**
	 * @brief 발사체가 출발하는 월드 위치를 반환합니다.
	 * @return 발사 출발 위치 참조
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetLaunchPosition() const noexcept;

	/**
	 * @brief 지정한 좌표를 발사체가 출발할 위치로 설정합니다.
	 * @param[in] value 발사체의 출발 위치
	 */
	void SetLaunchPosition(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 발사체가 진행하는 단위 방향 벡터를 반환합니다.
	 * @return 발사 진행 방향 참조
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetLaunchDirection() const noexcept;

	/**
	 * @brief 지정한 벡터로 발사체가 움직일 방향을 설정합니다.
	 * @param[in] value 발사체의 진행 방향
	 */
	void SetLaunchDirection(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 발사체의 초당 비행 속도를 반환합니다.
	 * @return 발사체 비행 속도
	 */
	[[nodiscard]] TUK::F32 GetMoveSpeed() const noexcept;

	/**
	 * @brief 발사체의 초당 비행 속도를 설정합니다.
	 * @param[in] value 새로 설정할 발사체 비행 속도
	 */
	void SetMoveSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 발사체에 적용되는 Y축 중력 가속도를 반환합니다.
	 * @return 발사체 중력 가속도
	 */
	[[nodiscard]] TUK::F32 GetGravity() const noexcept;

	/**
	 * @brief 발사체에 적용할 Y축 중력 가속도를 설정합니다.
	 * @param[in] value 새로 설정할 발사체 중력 가속도
	 */
	void SetGravity(TUK::F32 value) noexcept;

	/**
	 * @brief 지형 명중 시 생성되는 폭발 빌보드의 크기를 반환합니다.
	 * @return 지형 명중 폭발 크기
	 */
	[[nodiscard]] TUK::F32 GetTerrainExplosionSize() const noexcept;

	/**
	 * @brief 지형 명중 시 생성할 폭발 빌보드의 크기를 설정합니다.
	 * @param[in] value 새로 설정할 지형 명중 폭발 크기
	 */
	void SetTerrainExplosionSize(TUK::F32 value) noexcept;

	/**
	 * @brief 대상 명중 시 생성되는 폭발 빌보드의 크기를 반환합니다.
	 * @return 대상 명중 폭발 크기
	 */
	[[nodiscard]] TUK::F32 GetTargetExplosionSize() const noexcept;

	/**
	 * @brief 대상 명중 시 생성할 폭발 빌보드의 크기를 설정합니다.
	 * @param[in] value 새로 설정할 대상 명중 폭발 크기
	 */
	void SetTargetExplosionSize(TUK::F32 value) noexcept;

	/**
	 * @brief 지형 명중 시 투영되는 그을음 데칼의 크기를 반환합니다.
	 * @return 지형 그을음 데칼 크기
	 */
	[[nodiscard]] TUK::F32 GetTerrainScorchSize() const noexcept;

	/**
	 * @brief 지형 명중 시 투영할 그을음 데칼의 크기를 설정합니다.
	 * @param[in] value 새로 설정할 지형 그을음 데칼 크기
	 */
	void SetTerrainScorchSize(TUK::F32 value) noexcept;

	/**
	 * @brief 대상·건물 메시 명중 시 투영되는 그을음 자국의 크기를 반환합니다.
	 * @return 메시 표면 그을음 크기
	 */
	[[nodiscard]] TUK::F32 GetImpactScorchSize() const noexcept;

	/**
	 * @brief 대상·건물 메시 명중 시 투영할 그을음 자국의 크기를 설정합니다.
	 * @param[in] value 새로 설정할 메시 표면 그을음 크기
	 */
	void SetImpactScorchSize(TUK::F32 value) noexcept;

	/**
	 * @brief 발사체가 생성된 뒤 유지되는 최대 수명을 반환합니다.
	 * @return 발사체 최대 수명(초)
	 */
	[[nodiscard]] TUK::F32 GetLifetime() const noexcept;

	/**
	 * @brief 지정한 시간으로 발사체가 유지될 최대 시간을 설정합니다.
	 * @param[in] value 발사체가 생성된 뒤 유지될 최대 시간(초)
	 */
	void SetLifetime(TUK::F32 value) noexcept;

	/**
	 * @brief 충돌 처리 대상 판정에 사용하는 태그를 반환합니다.
	 * @return 발사체가 충돌 대상으로 확인할 태그
	 */
	[[nodiscard]] std::string_view GetTargetTag() const noexcept;

	/**
	 * @brief 지정한 태그로 충돌 시 처리할 대상을 제한합니다.
	 * @param[in] value 충돌 처리 대상으로 인정할 태그
	 */
	void SetTargetTag(std::string_view value) noexcept;

	/**
	 * @brief 발사체가 명중할 때 대상에게 입히는 피해량을 반환합니다.
	 * @return 대상에게 입힐 피해량
	 */
	[[nodiscard]] TUK::I32 GetDamage() const noexcept;

	/**
	 * @brief 발사체가 명중할 때 대상에게 입힐 피해량을 설정합니다.
	 * @param[in] value 새로 설정할 피해량
	 */
	void SetDamage(TUK::I32 value) noexcept;

	/**
	 * @brief 대상의 최대 체력을 기준으로 적용할 피해 비율을 설정합니다.
	 * @param[in] value 0부터 1까지의 비율, 0이면 고정 피해량 사용
	 * @note 지형과 건물에 대한 충돌 처리에는 적용되지 않습니다.
	 */
	void SetTargetHealthDamageRatio(TUK::F32 value) noexcept;

	/**
	 * @brief 발사체가 생성된 뒤 경과한 시간을 반환합니다.
	 * @return 발사체 생성 후 누적된 경과 시간(초)
	 */
	[[nodiscard]] TUK::F32 GetElapsedTime() const noexcept;

	/**
	 * @brief 발사체 생성 후 누적된 경과 시간을 설정합니다.
	 * @param[in] value 새로 설정할 경과 시간(초)
	 */
	void SetElapsedTime(TUK::F32 value) noexcept;

private:
	/**
	 * @struct BezierFlight
	 * @brief 유도 발사체의 남은 곡선과 표적을 정의합니다.
	 */
	struct BezierFlight
	{
		/**
		 * @brief 추적 중인 적 기체. 표적을 잃으면 널 포인터.
		 */
		const TUK::Actor* target = nullptr;

		/**
		 * @brief 아직 지나지 않은 3차 베지어 곡선의 제어점.
		 */
		std::array<TUK::Vector3D<TUK::F32>, 4> controlPoints{};

		/**
		 * @brief 비행이 끝나 리본만 남았는지 여부.
		 */
		bool finished = false;
	};

	/**
	 * @brief 기본 명중 피해량.
	 */
	static constexpr TUK::I32 DEFAULT_DAMAGE = 1;

	/**
	 * @brief 기본 Y축 중력 가속도.
	 */
	static constexpr TUK::F32 DEFAULT_GRAVITY = -9.81f;

	/**
	 * @brief 기본 지형 명중 폭발 크기.
	 */
	static constexpr TUK::F32 DEFAULT_TERRAIN_EXPLOSION_SIZE = 5.0f;

	/**
	 * @brief 기본 대상 명중 폭발 크기.
	 */
	static constexpr TUK::F32 DEFAULT_TARGET_EXPLOSION_SIZE = 8.0f;

	/**
	 * @brief 기본 지형 그을음 데칼 크기.
	 */
	static constexpr TUK::F32 DEFAULT_TERRAIN_SCORCH_SIZE = 2.1f;

	/**
	 * @brief 기본 메시 표면 그을음 크기.
	 */
	static constexpr TUK::F32 DEFAULT_IMPACT_SCORCH_SIZE = 1.45f;

	/**
	 * @brief 지정한 경과 시간에서의 발사체 월드 위치를 계산합니다.
	 * @param[in] time 발사 후 경과 시간(초)
	 * @return 계산된 발사체 월드 위치
	 */
	[[nodiscard]] TUK::Vector3D<TUK::F32> ComputePositionAt(TUK::F32 time) const noexcept;

	/**
	 * @brief 지정한 경과 시간에서의 발사체 순간 속도 벡터를 계산합니다.
	 * @param[in] time 발사 후 경과 시간(초)
	 * @return 계산된 발사체 속도 벡터
	 */
	[[nodiscard]] TUK::Vector3D<TUK::F32> ComputeVelocityAt(TUK::F32 time) const noexcept;

	/**
	 * @brief 지정한 시간만큼 이동하고 해당 구간의 충돌을 처리합니다.
	 * @param[in,out] context 충돌과 효과에 접근할 실행 컨텍스트
	 * @param[in] deltaTime 이번 이동 단계의 시간(초)
	 */
	void UpdateFlight(TUK::SystemContext& context, TUK::F32 deltaTime);

	/**
	 * @brief 남은 곡선을 나눠 다음 위치로 이동합니다.
	 * @param[in] progress 이번 단계에서 이동할 남은 곡선의 비율
	 * @return 이동한 위치
	 */
	[[nodiscard]] TUK::Vector3D<TUK::F32> AdvanceBezier(TUK::F32 progress) noexcept;

	/**
	 * @brief 일반 탄을 제거하거나 유도 탄의 리본 페이드아웃을 시작합니다.
	 */
	void FinishFlight() noexcept;

	/**
	 * @brief 유도 발사체에서만 할당하는 곡선과 리본 상태.
	 */
	std::unique_ptr<BezierFlight> bezierFlight;

	/**
	 * @brief 발사체가 이동을 시작할 위치.
	 */
	TUK::Vector3D<TUK::F32> launchPosition = TUK::Vector3D<TUK::F32>::GetZero();

	/**
	 * @brief 발사체가 이동할 방향.
	 */
	TUK::Vector3D<TUK::F32> launchDirection = TUK::Vector3D<TUK::F32>::GetForward();

	/**
	 * @brief 이동 속도.
	 */
	TUK::F32 moveSpeed = 0.0f;

	/**
	 * @brief 발사체에 적용되는 Y축 중력 가속도.
	 */
	TUK::F32 gravity = DEFAULT_GRAVITY;

	/**
	 * @brief 지형 명중 시 생성할 폭발 빌보드 크기.
	 */
	TUK::F32 terrainExplosionSize = DEFAULT_TERRAIN_EXPLOSION_SIZE;

	/**
	 * @brief 대상 명중 시 생성할 폭발 빌보드 크기.
	 */
	TUK::F32 targetExplosionSize = DEFAULT_TARGET_EXPLOSION_SIZE;

	/**
	 * @brief 지형 명중 시 투영할 그을음 데칼 크기.
	 */
	TUK::F32 terrainScorchSize = DEFAULT_TERRAIN_SCORCH_SIZE;

	/**
	 * @brief 대상·건물 메시 명중 시 투영할 그을음 크기.
	 */
	TUK::F32 impactScorchSize = DEFAULT_IMPACT_SCORCH_SIZE;

	/**
	 * @brief 발사체가 생성된 뒤 유지될 최대 시간.
	 */
	TUK::F32 lifetime = 0.0f;

	/**
	 * @brief 발사체의 충돌 대상으로 인정할 태그.
	 */
	std::string targetTag;

	/**
	 * @brief 명중 시 대상에게 입힐 피해량.
	 */
	TUK::I32 damage = DEFAULT_DAMAGE;

	/**
	 * @brief 명중한 대상의 최대 체력에 곱할 피해 비율. 0이면 고정 피해량을 사용합니다.
	 */
	TUK::F32 targetHealthDamageRatio = 0.0f;

	/**
	 * @brief 발사체가 생성된 뒤 누적된 경과 시간.
	 */
	TUK::F32 elapsedTime = 0.0f;
#ifdef _DEBUG

	/**
	 * @brief 발사체 궤적 디버그 선분 렌더링에 사용하는 머티리얼.
	 */
	const TUK::MaterialAsset* debugGizmoMaterial = nullptr;

	/**
	 * @brief 발사체 궤적 및 포구 디버그 기즈모 표시 여부.
	 */
	static inline bool debugGizmoEnabled = false;
#endif
};

inline const TUK::Vector3D<TUK::F32>& ProjectileController::GetLaunchPosition() const noexcept
{
	return launchPosition;
}

inline void ProjectileController::SetLaunchPosition(const TUK::Vector3D<TUK::F32>& value) noexcept
{
	launchPosition = value;
	if (TUK::Transform* transform = GetTransform())
	{
		transform->SetWorldPosition(value);
	}
}

inline const TUK::Vector3D<TUK::F32>& ProjectileController::GetLaunchDirection() const noexcept
{
	return launchDirection;
}

inline void ProjectileController::SetLaunchDirection(const TUK::Vector3D<TUK::F32>& value) noexcept
{
	launchDirection = value.IsZero() ? TUK::Vector3D<TUK::F32>::GetForward() : value.GetNormalized();
}

inline TUK::F32 ProjectileController::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

inline void ProjectileController::SetMoveSpeed(TUK::F32 value) noexcept
{
	moveSpeed = value;
}

inline TUK::F32 ProjectileController::GetGravity() const noexcept
{
	return gravity;
}

inline void ProjectileController::SetGravity(TUK::F32 value) noexcept
{
	gravity = value;
}

inline TUK::F32 ProjectileController::GetTerrainExplosionSize() const noexcept
{
	return terrainExplosionSize;
}

inline void ProjectileController::SetTerrainExplosionSize(TUK::F32 value) noexcept
{
	terrainExplosionSize = value;
}

inline TUK::F32 ProjectileController::GetTargetExplosionSize() const noexcept
{
	return targetExplosionSize;
}

inline void ProjectileController::SetTargetExplosionSize(TUK::F32 value) noexcept
{
	targetExplosionSize = value;
}

inline TUK::F32 ProjectileController::GetTerrainScorchSize() const noexcept
{
	return terrainScorchSize;
}

inline void ProjectileController::SetTerrainScorchSize(TUK::F32 value) noexcept
{
	terrainScorchSize = value;
}

inline TUK::F32 ProjectileController::GetImpactScorchSize() const noexcept
{
	return impactScorchSize;
}

inline void ProjectileController::SetImpactScorchSize(TUK::F32 value) noexcept
{
	impactScorchSize = value;
}

inline TUK::F32 ProjectileController::GetLifetime() const noexcept
{
	return lifetime;
}

inline void ProjectileController::SetLifetime(TUK::F32 value) noexcept
{
	lifetime = value;
}

inline std::string_view ProjectileController::GetTargetTag() const noexcept
{
	return targetTag;
}

inline void ProjectileController::SetTargetTag(std::string_view value) noexcept
{
	targetTag = value;
}

inline TUK::I32 ProjectileController::GetDamage() const noexcept
{
	return damage;
}

inline void ProjectileController::SetDamage(TUK::I32 value) noexcept
{
	damage = value > 0 ? value : DEFAULT_DAMAGE;
}

inline TUK::F32 ProjectileController::GetElapsedTime() const noexcept
{
	return elapsedTime;
}

inline void ProjectileController::SetElapsedTime(TUK::F32 value) noexcept
{
	elapsedTime = value;
}

#ifdef _DEBUG
inline bool ProjectileController::IsDebugGizmoEnabled() noexcept
{
	return debugGizmoEnabled;
}

inline void ProjectileController::SetDebugGizmoEnabled(bool enabled) noexcept
{
	debugGizmoEnabled = enabled;
}
#endif
