/**
 * @file
 * @brief 폭발 스프라이트와 점광원을 재생하는 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

/**
 * @brief 폭발 위치에 짧게 빛나는 점광원을 연결합니다.
 * @param[in,out] explosion 광원을 연결할 폭발 액터
 * @param[in] range 점광원의 유효 범위
 */
void AttachExplosionLight(TUK::Actor* explosion, TUK::F32 range);

/**
 * @brief 지정한 위치에서 폭발 그림과 점광원을 재생하고 완료 후 제거합니다.
 * @param[in,out] context 폭발 리소스에 접근할 시스템 컨텍스트
 * @param[in,out] world 폭발을 배치할 월드
 * @param[in] position 폭발 중심의 월드 위치
 * @param[in] size 폭발 그림의 월드 공간 너비와 높이
 * @return 폭발의 재생을 시작했는지 여부
 */
[[nodiscard]] bool SpawnExplosionBillboard(
	TUK::SystemContext& context,
	TUK::WorldBase* world,
	const TUK::Vector3D<TUK::F32>& position,
	TUK::F32 size);
