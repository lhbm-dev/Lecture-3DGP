/**
 * @file
 * @brief 게임 프레임 전후에 실행되는 엔진 서브시스템의 갱신 인터페이스를 선언합니다.
 */

#pragma once

#include "Subsystem.hpp"
#include "Types.hpp"

namespace TUK
{
	/**
	 * @class EngineSubsystem
	 * @brief 게임 프레임 전후에 실행되는 엔진 서브시스템의 갱신 인터페이스를 제공합니다.
	 */
	class EngineSubsystem : public Subsystem
	{
	public:
		using Subsystem::Subsystem;

		/**
		 * @brief 프레임의 엔진 처리 시작 시 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus OnPreTick([[maybe_unused]] SystemContext& context) = 0;

		/**
		 * @brief 앱의 프레임 갱신에 앞서 엔진의 일반 처리 단계에서 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus OnTick([[maybe_unused]] SystemContext& context) = 0;

		/**
		 * @brief 앱의 프레임 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus OnPostTick([[maybe_unused]] SystemContext& context) = 0;
	};
}
