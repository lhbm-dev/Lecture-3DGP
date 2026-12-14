/**
 * @file
 * @brief 지형 높이와 법선을 캐릭터의 위치와 회전에 반영하는 함수를 선언합니다.
 */

#pragma once

#include "Framework/Math.hpp"
#include "Framework/Objects.hpp"

/**
 * @brief 장면에서 유효한 지형 컴포넌트를 찾아 반환합니다.
 * @param[in] scene 지형 객체를 탐색할 장면
 * @return 유효한 지형 컴포넌트 포인터
 * @retval nullptr 지형 객체나 유효한 지형 컴포넌트가 없는 경우
 */
[[nodiscard]] inline const TUK::Terrain* FindValidTerrain(const TUK::Scene* scene) noexcept
{
	if (!scene)
	{
		return nullptr;
	}

	const TUK::GameObject* terrainObject = scene->FindGameObjectByTag("Terrain");
	if (!terrainObject)
	{
		return nullptr;
	}

	const TUK::Terrain* terrain = terrainObject->GetComponent<TUK::Terrain>();
	return (terrain && terrain->IsValid()) ? terrain : nullptr;
}

/**
 * @brief 회전에서 수직 성분을 제거해 수평면 기준의 요 회전을 추출합니다.
 * @param[in] rotation 기준 방향을 추출할 회전 쿼터니언
 * @return 수평 전방 방향에 맞춘 요 회전 쿼터니언
 */
[[nodiscard]] inline TUK::Quaternion<TUK::F32> ExtractHorizontalYawRotation(
	const TUK::Quaternion<TUK::F32>& rotation) noexcept
{
	TUK::Vector3D<TUK::F32> horizontalForward = rotation * TUK::Vector3D<TUK::F32>::GetForward();
	horizontalForward.SetY(0.0f);
	if (horizontalForward.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		return TUK::Quaternion<TUK::F32>::GetIdentity();
	}

	horizontalForward.Normalize();
	return TUK::Quaternion<TUK::F32>::LookRotation(horizontalForward, TUK::Vector3D<TUK::F32>::GetUp());
}

/**
 * @brief 정렬 속도와 프레임 경과 시간으로 경사 보간 가중치를 계산합니다.
 * @param[in] alignSpeed 지형 법선에 맞춰 회전하는 정렬 속도
 * @param[in] deltaTime 현재 프레임 경과 시간
 * @return 0에서 1 사이로 제한된 보간 계수
 */
[[nodiscard]] inline TUK::F32 ComputeTiltBlendFactor(TUK::F32 alignSpeed, TUK::F32 deltaTime) noexcept
{
	if (alignSpeed <= 0.0f)
	{
		return 1.0f;
	}

	return TUK::Mathf::Clamp(alignSpeed * deltaTime, 0.0f, 1.0f);
}

/**
 * @brief 지면 법선과 진행 방향을 직교화해 경사에 맞춘 회전을 계산합니다.
 * @param[in] forwardDirection 기준 전방 방향 벡터
 * @param[in] surfaceNormal 지형 표면의 상향 법선 벡터
 * @return 지면 경사에 맞춰 정렬된 회전 쿼터니언
 */
[[nodiscard]] inline TUK::Quaternion<TUK::F32> ComputeSlopeAlignedRotation(
	const TUK::Vector3D<TUK::F32>& forwardDirection,
	const TUK::Vector3D<TUK::F32>& surfaceNormal) noexcept
{
	TUK::Vector3D<TUK::F32> up = surfaceNormal;
	if (up.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		up = TUK::Vector3D<TUK::F32>::GetUp();
	}
	else
	{
		up.Normalize();
	}

	TUK::Vector3D<TUK::F32> alignedForward = TUK::Vector3D<TUK::F32>::ProjectOnPlane(forwardDirection, up);
	if (alignedForward.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		alignedForward = forwardDirection;
	}

	if (alignedForward.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		alignedForward = TUK::Vector3D<TUK::F32>::GetForward();
	}
	else
	{
		alignedForward.Normalize();
	}

	return TUK::Quaternion<TUK::F32>::LookRotation(alignedForward, up);
}

/**
 * @brief 전차 위치를 지형 높이에 맞추고 보간된 표면 법선으로 경사 회전을 계산합니다.
 * @param[in] scene 지형을 조회할 장면
 * @param[in,out] worldPosition 지형 높이로 수직 좌표를 갱신할 월드 위치
 * @param[in,out] smoothedUp 프레임 간 부드럽게 보간할 상향 법선 벡터
 * @param[in] forwardDirection 전차가 바라보는 수평 전방 방향
 * @param[in] blendFactor 상향 법선 보간 가중치
 * @return 지형 경사에 정렬된 최종 월드 회전
 */
[[nodiscard]] inline TUK::Quaternion<TUK::F32> AlignTankToTerrain(
	const TUK::Scene*              scene,
	TUK::Vector3D<TUK::F32>&       worldPosition,
	TUK::Vector3D<TUK::F32>&       smoothedUp,
	const TUK::Vector3D<TUK::F32>& forwardDirection,
	TUK::F32                       blendFactor) noexcept
{
	TUK::Vector3D<TUK::F32> targetUp = TUK::Vector3D<TUK::F32>::GetUp();
	if (const TUK::Terrain* terrain = FindValidTerrain(scene))
	{
		worldPosition.SetY(terrain->SampleHeightAtWorldPosition(worldPosition));
		targetUp = terrain->SampleNormalAtWorldPosition(worldPosition);
	}

	const TUK::F32 clampedBlend = TUK::Mathf::Clamp(blendFactor, 0.0f, 1.0f);
	if (smoothedUp.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		smoothedUp = targetUp;
	}
	else
	{
		smoothedUp = TUK::Vector3D<TUK::F32>::Slerp(smoothedUp, targetUp, clampedBlend);
	}

	if (smoothedUp.GetSqrMagnitude() <= TUK::Mathf::Epsilon)
	{
		smoothedUp = TUK::Vector3D<TUK::F32>::GetUp();
	}
	else
	{
		smoothedUp.Normalize();
	}

	return ComputeSlopeAlignedRotation(forwardDirection, smoothedUp);
}
