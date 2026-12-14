/**
 * @file
 * @brief 서브시스템의 시작·종료 계약과 실행 우선순위를 선언합니다.
 */

#pragma once

#include "SystemStatus.hpp"
#include "Types.hpp"

namespace TUK
{
	class SystemContext;

	/**
	 * @class Subsystem
	 * @brief 서브시스템의 시작·종료 계약과 실행 우선순위를 제공합니다.
	 */
	class Subsystem
	{
	public:
		/**
		 * @brief 지정한 갱신 우선순위로 해당 서브시스템을 초기화합니다.
		 * @param[in] updatePriority 값이 작을수록 먼저 갱신되는 우선순위
		 */
		explicit Subsystem(U8 updatePriority) noexcept;
		virtual ~Subsystem() noexcept = default;

		Subsystem(const Subsystem&) = delete;
		Subsystem& operator=(const Subsystem&) = delete;

		Subsystem(Subsystem&&) = delete;
		Subsystem& operator=(Subsystem&&) = delete;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 시스템의 시작을 계속할 수 있는지 나타내는 상태
		 */
		virtual SystemStatus OnStartup([[maybe_unused]] SystemContext& context) = 0;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void OnShutdown([[maybe_unused]] SystemContext& context) = 0;

		/**
		 * @brief 서브시스템의 갱신 순서를 결정하는 우선순위를 반환합니다.
		 * @return 값이 작을수록 먼저 갱신되는 우선순위
		 */
		[[nodiscard]] U8 GetPriority() const noexcept;

	private:
		/**
		 * @brief 서브시스템 갱신 순서를 정할 때 오름차순으로 비교하는 우선순위.
		 */
		U8 priority;
	};

	inline Subsystem::Subsystem(U8 updatePriority) noexcept
		: priority(updatePriority)
	{
	}

	inline U8 Subsystem::GetPriority() const noexcept
	{
		return priority;
	}
}
