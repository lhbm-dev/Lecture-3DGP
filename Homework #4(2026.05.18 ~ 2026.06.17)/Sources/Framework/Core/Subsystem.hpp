/**
 * @file
 * @brief 서브시스템의 기본 계약을 정의하는 `Subsystem` 추상 클래스를 선언합니다.
 */

#pragma once

#include "Common.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	/**
	 * @class Subsystem
	 * @brief 서브시스템의 시작·종료 계약과 실행 우선순위를 제공합니다.
	 */
	class Subsystem
	{
	public:
		/**
		 * @brief 실행 우선순위를 지정해 서브시스템 인스턴스를 초기화합니다.
		 * @param[in] priority 낮을수록 먼저 실행되는 서브시스템 우선순위
		 */
		explicit Subsystem(U8 priority) noexcept;
		virtual ~Subsystem() noexcept = default;

		Subsystem(const Subsystem&) = delete;
		Subsystem& operator=(const Subsystem&) = delete;

		Subsystem(Subsystem&&) = delete;
		Subsystem& operator=(Subsystem&&) = delete;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 시스템의 시작을 계속할 수 있는지 나타내는 상태
		 */
		virtual SystemStatus OnStartup() = 0;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 */
		virtual void OnShutdown() = 0;

		/**
		 * @brief 서브시스템의 실행 우선순위를 반환합니다.
		 * @return 낮을수록 먼저 실행되는 서브시스템 우선순위
		 */
		[[nodiscard]] U8 GetPriority() const noexcept;

	private:
		/**
		 * @brief 낮을수록 먼저 실행되는 서브시스템 실행 우선순위.
		 */
		U8 priority;
	};

	inline Subsystem::Subsystem(U8 priority) noexcept
		: priority(priority)
	{
	}

	inline U8 Subsystem::GetPriority() const noexcept
	{
		return priority;
	}
}
