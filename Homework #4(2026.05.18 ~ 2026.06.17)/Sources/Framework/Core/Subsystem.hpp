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
		 * @brief `Subsystem` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param priority `priority`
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
		 * @brief `Priority`를 반환합니다.
		 * @return `Priority`
		 */
		[[nodiscard]] U8 GetPriority() const noexcept;

	private:
		/**
		 * @brief `priority`.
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
