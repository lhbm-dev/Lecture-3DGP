/**
 * @file
 * @brief 폭발 스프라이트를 한 번 재생하는 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

/**
 * @brief 지정한 위치에서 폭발 그림을 재생하고 완료 후 제거합니다.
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
