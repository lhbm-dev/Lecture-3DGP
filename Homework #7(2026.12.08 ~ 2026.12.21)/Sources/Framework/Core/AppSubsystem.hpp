/**
 * @file
 * @brief 게임 프레임에 참여하는 앱 서브시스템의 갱신 인터페이스를 선언합니다.
 */

#pragma once

#include "Subsystem.hpp"
#include "Types.hpp"

namespace TUK
{
	/**
	 * @class AppSubsystem
	 * @brief 게임 프레임에 참여하는 앱 서브시스템의 갱신 인터페이스를 제공합니다.
	 */
	class AppSubsystem : public Subsystem
	{
	public:
		using Subsystem::Subsystem;

		/**
		 * @brief 앱의 프레임 갱신이 시작될 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& context) = 0;

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& context) = 0;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus OnUpdate([[maybe_unused]] SystemContext& context) = 0;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& context) = 0;
	};
}
