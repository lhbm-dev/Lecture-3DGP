/**
 * @file
 * @brief 플레이어와 적 전차가 공유하는 모델 연결, 조준 및 궤도 애니메이션을 선언합니다.
 */

#pragma once

#include <array>
#include <string_view>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

namespace TUK
{
	class AssetSubsystem;
}

/**
 * @class TankControllerBase
 * @brief 플레이어와 적 전차가 공유하는 모델 연결, 조준 및 궤도 애니메이션을 제공합니다.
 */
class TankControllerBase : public TUK::ComponentBase
{
public:
	/**
	 * @struct TreadFootprint
	 * @brief 차체 중심에서 궤도 접지면까지의 거리와 폭을 정의합니다.
	 */
	struct TreadFootprint
	{
		/**
		 * @brief 차체 중심에서 궤도 중심까지의 부호 있는 좌우 거리.
		 */
		TUK::F32 lateralOffset = 0.0f;

		/**
		 * @brief 월드 단위로 환산한 궤도 폭. 모델에 해당 궤도가 없으면 0.
		 */
		TUK::F32 width = 0.0f;
	};

	/**
	 * @brief 전차 모델 계층의 각 부품 렌더러에 하위 LOD 메시와 원거리 컬링을 연결합니다.
	 * @param[in,out] assets LOD 메시를 불러올 에셋 서브시스템
	 * @param[in] meshFolder 해당 전차 부품 메시가 위치한 디렉터리 경로
	 */
	void AttachPartLODs(TUK::AssetSubsystem* assets, std::string_view meshFolder);

	/**
	 * @brief 지정한 쪽에 연결된 궤도의 접지 폭과 위치를 반환합니다.
	 * @param[in] side 왼쪽은 0, 오른쪽은 1
	 * @return 지정한 쪽의 접지 정보
	 */
	[[nodiscard]] TreadFootprint GetTreadFootprint(TUK::USize side) const noexcept;

#ifdef _DEBUG
	/**
	 * @brief 디버그 시각화용 포구 월드 위치와 포신 조준 방향을 구합니다.
	 * @param[in] muzzleOffset 중립 자세 차체 로컬 기준 포구 오프셋
	 * @param[out] outOrigin 계산된 포구 월드 위치
	 * @param[out] outDirection 정규화된 포신 전방 벡터
	 */
	void GetDebugAimRay(
		const TUK::Vector3D<TUK::F32>& muzzleOffset,
		TUK::Vector3D<TUK::F32>&       outOrigin,
		TUK::Vector3D<TUK::F32>&       outDirection) const noexcept;
#endif

protected:
	/**
	 * @brief 지정한 계층 이하의 전차 부품 렌더러에 하위 LOD 메시와 원거리 컬링을 재귀 연결합니다.
	 * @param[in,out] assets LOD 메시를 불러올 에셋 서브시스템
	 * @param[in,out] root 탐색할 루트 변환
	 * @param[in] meshFolder 해당 전차 부품 메시가 위치한 디렉터리 경로
	 */
	void AttachPartLODsRecursive(
		TUK::AssetSubsystem* assets,
		TUK::Transform*      root,
		std::string_view     meshFolder) const;

	using ComponentBase::ComponentBase;

	/**
	 * @brief 차체 모델의 좌우 궤도와 조준 부품을 연결합니다.
	 * @param[in,out] hull 전차 차체의 변환
	 */
	void BindTankModel(TUK::Transform& hull);

	/**
	 * @brief 차체 이동과 선회에 맞춰 궤도 UV 트랙과 전차 주행 상태 머신 파라미터를 갱신합니다.
	 * @param[in] displacement 차체가 이동한 변위
	 * @param[in] previousRotation 이동 전 차체 회전
	 * @param[in] currentRotation 이동 후 차체 회전
	 * @param[in] deltaTime 프레임 경과 시간(초)
	 */
	void AdvanceTreads(
		const TUK::Vector3D<TUK::F32>&   displacement,
		const TUK::Quaternion<TUK::F32>& previousRotation,
		const TUK::Quaternion<TUK::F32>& currentRotation,
		TUK::F32                         deltaTime);

	/**
	 * @brief 전차 애니메이터의 발사 반동 트리거를 활성화합니다.
	 */
	void TriggerFireAnimation() noexcept;

	/**
	 * @brief 연결된 포신 변환을 반환합니다.
	 * @return 포신 변환 포인터
	 * @retval nullptr 조준 부품이 연결되지 않은 경우
	 */
	[[nodiscard]] const TUK::Transform* GetBarrel() const noexcept;

	/**
	 * @brief 중립 차체 좌표를 포신의 로컬 좌표로 변환합니다.
	 * @param[in] hullOffset 중립 차체의 로컬 좌표
	 * @return 포신의 로컬 좌표
	 * @pre 포신이 연결되어 있어야 합니다.
	 */
	[[nodiscard]] TUK::Vector3D<TUK::F32> ToBarrelLocal(const TUK::Vector3D<TUK::F32>& hullOffset) const noexcept;

	/**
	 * @brief 포탑과 포방패에 입력 각도만큼의 회전을 적용합니다.
	 * @param[in] yawDelta 포탑에 더할 수평 각도
	 * @param[in] pitchDelta 포방패에 더할 상하 각도
	 * @param[in] maxYawDegrees 차체 정면 기준 포탑 좌우 최대 회전 각도(도), 0 이하이면 360도 자유 회전
	 */
	void RotateAimBy(TUK::F32 yawDelta, TUK::F32 pitchDelta, TUK::F32 maxYawDegrees = 0.0f) noexcept;

	/**
	 * @brief 제한된 각도 변화로 조준점을 향하거나 중립 자세로 돌아갑니다.
	 * @param[in] point 조준점의 월드 좌표, 널 값이면 중립 자세
	 * @param[in] yawStep 한 프레임에 적용할 최대 수평 각도
	 * @param[in] pitchStep 한 프레임에 적용할 최대 상하 각도
	 * @param[in] maxDepression 포신을 아래로 내릴 수 있는 최대 각도
	 */
	void AimTowards(
		const TUK::Vector3D<TUK::F32>* point,
		TUK::F32                       yawStep,
		TUK::F32                       pitchStep,
		TUK::F32                       maxDepression) noexcept;

	/**
	 * @brief 제한된 각도 변화로 지정한 월드 방향을 향해 포탑과 포신을 회전시킵니다.
	 * @param[in] direction 조준할 월드 방향 벡터
	 * @param[in] yawStep 한 프레임에 적용할 최대 수평 각도
	 * @param[in] pitchStep 한 프레임에 적용할 최대 상하 각도
	 * @param[in] maxDepression 포신을 아래로 내릴 수 있는 최대 각도
	 */
	void AimTowardsDirection(
		const TUK::Vector3D<TUK::F32>& direction,
		TUK::F32                       yawStep,
		TUK::F32                       pitchStep,
		TUK::F32                       maxDepression) noexcept;

	/**
	 * @brief 발사 위치에서 목표 위치를 명중시키기 위한 저각 탄도 발사 방향을 계산합니다.
	 * @param[in] launchPosition 포탄 발사 월드 위치
	 * @param[in] targetPosition 목표 조준 월드 위치
	 * @param[in] projectileSpeed 포탄의 초기 비행 속도
	 * @param[in] projectileGravity 포탄에 적용되는 Y축 중력 가속도
	 * @return 정규화된 탄도 발사 방향 벡터
	 */
	[[nodiscard]] TUK::Vector3D<TUK::F32> ComputeBallisticDirection(
		const TUK::Vector3D<TUK::F32>& launchPosition,
		const TUK::Vector3D<TUK::F32>& targetPosition,
		TUK::F32                       projectileSpeed,
		TUK::F32                       projectileGravity) const noexcept;

	/**
	 * @brief 차체 회전에서 수평 진행 방향만 추출합니다.
	 * @param[in] rotation 현재 차체 회전
	 * @return 기울기를 제외한 수평 회전
	 */
	[[nodiscard]] TUK::Quaternion<TUK::F32> ExtractHorizontalYawRotation(
		const TUK::Quaternion<TUK::F32>& rotation) const noexcept;

	/**
	 * @brief 지형 법선을 보간할 가중치를 계산합니다.
	 * @param[in] alignSpeed 차체 기울기 반응 속도
	 * @param[in] deltaTime 프레임 경과 시간
	 * @return 0부터 1까지의 보간 가중치
	 */
	[[nodiscard]] TUK::F32 ComputeTiltBlendFactor(TUK::F32 alignSpeed, TUK::F32 deltaTime) const noexcept;

	/**
	 * @brief 차체 높이를 지표면에 맞추고 지형을 따라 기울어진 회전을 구합니다.
	 * @param[in,out] worldPosition 높이를 조정할 차체 월드 위치
	 * @param[in] forwardDirection 차체가 진행할 방향
	 * @param[in] blendFactor 지형 법선 보간 가중치
	 * @return 지형에 맞춘 차체 회전
	 */
	[[nodiscard]] TUK::Quaternion<TUK::F32> AlignToTerrain(
		TUK::Vector3D<TUK::F32>& worldPosition,
		const TUK::Vector3D<TUK::F32>& forwardDirection,
		TUK::F32 blendFactor) noexcept;

	/**
	 * @brief 등반할 수 없는 가파른 경사면이나 지형 경계 바깥으로의 이동을 막고 경사선을 따라 미끄러지게 보정합니다.
	 * @param[in] previousPosition 이동 전 차체의 월드 위치
	 * @param[in,out] targetPosition 이동하려는 차체의 월드 위치
	 * @return 급경사 또는 지형 경계로 인해 이동이 보정되었는지 여부
	 */
	[[nodiscard]] bool ResolveTerrainSlope(
		const TUK::Vector3D<TUK::F32>& previousPosition,
		TUK::Vector3D<TUK::F32>& targetPosition) const noexcept;

private:
	/**
	 * @brief 포신을 위로 올리는 각도 한계.
	 */
	static constexpr TUK::F32 MIN_PITCH = -20.0f;

	/**
	 * @brief 수동 조작 시 포신을 아래로 내리는 각도 한계.
	 */
	static constexpr TUK::F32 MANUAL_MAX_PITCH = 8.0f;

	/**
	 * @brief 모델의 각 궤도 메시를 궤도 애니메이터의 UV 스크롤 커브에 연결합니다.
	 * @param[in,out] hull 궤도 메시가 붙어 있는 차체 변환
	 */
	void BindTreads(TUK::Transform& hull);

	/**
	 * @brief 중립 자세를 기준으로 포탑의 수평 각도를 적용합니다.
	 * @param[in] angle 적용할 수평 각도
	 */
	void SetTurretYaw(TUK::F32 angle) noexcept;

	/**
	 * @brief 중립 자세를 기준으로 포방패의 상하 각도를 적용합니다.
	 * @param[in] angle 적용할 상하 각도
	 */
	void SetGunPitch(TUK::F32 angle) noexcept;

	/**
	 * @brief 포탑의 로컬 회전을 적용할 변환.
	 */
	TUK::Transform* turret = nullptr;

	/**
	 * @brief 포방패의 로컬 회전을 적용할 변환.
	 */
	TUK::Transform* mantlet = nullptr;

	/**
	 * @brief 포신의 위치와 방향을 조회할 변환.
	 */
	TUK::Transform* barrel = nullptr;

	/**
	 * @brief 에셋에 저장된 포탑의 중립 회전.
	 */
	TUK::Quaternion<TUK::F32> turretRest = TUK::Quaternion<TUK::F32>::GetIdentity();

	/**
	 * @brief 에셋에 저장된 포방패의 중립 회전.
	 */
	TUK::Quaternion<TUK::F32> mantletRest = TUK::Quaternion<TUK::F32>::GetIdentity();

	/**
	 * @brief 중립 차체 좌표를 포신의 로컬 좌표로 변환하는 행렬.
	 */
	TUK::Matrix4x4<TUK::F32> hullToBarrelAtRest{};

	/**
	 * @brief 현재 포탑의 수평 각도.
	 */
	TUK::F32 yaw = 0.0f;

	/**
	 * @brief 현재 포방패의 상하 각도.
	 */
	TUK::F32 pitch = 0.0f;

	/**
	 * @struct TankTreadBinding
	 * @brief 궤도 애니메이터와 차체 이동을 재생 위치로 환산할 값을 정의합니다.
	 */
	struct TankTreadBinding
	{
		/**
		 * @brief 해당 궤도 액터의 UV 스크롤을 구동하는 애니메이터. 해당 궤도가 없으면 널 값.
		 */
		TUK::Animator* animator = nullptr;

		/**
		 * @brief 차체 기준의 접지면 위치와 폭.
		 */
		TreadFootprint footprint;

		/**
		 * @brief 궤도 한 바퀴의 경로 길이와 UV 스크롤 방향.
		 */
		TUK::F32 signedLoopLength = 1.0f;
	};

	/**
	 * @brief 좌우 궤도의 트랙 번호와 거리 환산 설정.
	 */
	std::array<TankTreadBinding, 2> treadBindings{};

	/**
	 * @brief 차체 기울기에 적용할 보간된 지형 위쪽 방향.
	 */
	TUK::Vector3D<TUK::F32> smoothedUp = TUK::Vector3D<TUK::F32>::GetUp();
};
