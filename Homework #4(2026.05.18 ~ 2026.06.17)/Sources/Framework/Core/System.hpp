/**
 * @file
 * @brief 서브시스템을 소유하고 생명주기를 실행하는 `System` 기반 클래스를 선언합니다.
 */

#pragma once

#include <concepts>
#include <functional>
#include <memory>
#include <ranges>
#include <typeindex>
#include <unordered_map>
#include <vector>

#include "Subsystem.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	/**
	 * @class System
	 * @brief 서브시스템을 타입별로 소유하고 우선순위에 따라 생명주기를 처리합니다.
	 */
	class System
	{
	public:
		System() noexcept = default;
		virtual ~System() noexcept = default;

		System(const System&) = delete;
		System& operator=(const System&) = delete;

		System(System&&) = delete;
		System& operator=(System&&) = delete;

		/**
		 * @brief 등록된 서브시스템을 초기화합니다.
		 * @return 서브시스템 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		virtual SystemStatus Startup();

		/**
		 * @brief 한 프레임의 기본 루틴을 처리합니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus Routine();

		/**
		 * @brief 등록된 서브시스템을 종료합니다.
		 */
		virtual void Shutdown();

	protected:
		/**
		 * @brief 지정한 형식의 서브시스템을 생성하여 등록합니다.
		 * @tparam TSubsystem 등록할 서브시스템 형식
		 * @return 이미 등록되었거나 새로 생성된 서브시스템의 포인터
		 */
		template <std::derived_from<Subsystem> TSubsystem>
		TSubsystem* AddSubsystem();

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 시스템에서 조회합니다.
		 * @tparam TSubsystem 조회할 서브시스템 형식
		 * @return 지정한 형식으로 등록된 시스템 서브시스템의 포인터
		 * @retval nullptr 지정한 형식의 서브시스템이 등록되어 있지 않은 경우
		 */
		template <std::derived_from<Subsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetSubsystem();

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 시스템에서 조회합니다.
		 * @tparam TSubsystem 조회할 서브시스템 형식
		 * @return 지정한 형식으로 등록된 시스템 서브시스템의 상수 포인터
		 * @retval nullptr 지정한 형식의 서브시스템이 등록되어 있지 않은 경우
		 */
		template <std::derived_from<Subsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* GetSubsystem() const;

		/**
		 * @brief 지정한 형식의 모든 등록된 서브시스템 뷰를 반환합니다.
		 * @tparam TSubsystem 조회할 서브시스템 기본 형식
		 * @return 지정한 형식과 호환되는 서브시스템 참조들을 순회하는 뷰
		 */
		template <std::derived_from<Subsystem> TSubsystem>
		[[nodiscard]] auto GetSubsystems();

		/**
		 * @brief 지정한 형식의 모든 등록된 서브시스템 읽기 전용 뷰를 반환합니다.
		 * @tparam TSubsystem 조회할 서브시스템 기본 형식
		 * @return 지정한 형식과 호환되는 서브시스템 상수 참조들을 순회하는 뷰
		 */
		template <std::derived_from<Subsystem> TSubsystem>
		[[nodiscard]] const auto GetSubsystems() const;

	private:
		/**
		 * @brief 해당 시스템이 소유하는 서브시스템 목록.
		 */
		std::vector<std::unique_ptr<Subsystem>> subsystems;

		/**
		 * @brief 형식 정보로 빠르게 조회하기 위한 서브시스템 색인 테이블.
		 */
		std::unordered_map<std::type_index, Subsystem*> subsystemsByType;
	};

	template <std::derived_from<Subsystem> TSubsystem>
	TSubsystem* System::AddSubsystem()
	{
		const auto result = subsystemsByType.find(std::type_index(typeid(TSubsystem)));
		if (result != subsystemsByType.end())
		{
			return dynamic_cast<TSubsystem*>(result->second);
		}

		auto  subsystem = std::unique_ptr<TSubsystem>(new TSubsystem());
		auto* pointer = subsystem.get();
		subsystems.push_back(std::move(subsystem));
		subsystemsByType.emplace(std::type_index(typeid(TSubsystem)), pointer);
		return pointer;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	TSubsystem* System::GetSubsystem()
	{
		const auto result = subsystemsByType.find(std::type_index(typeid(TSubsystem)));
		if (result != subsystemsByType.end())
		{
			return static_cast<TSubsystem*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	const TSubsystem* System::GetSubsystem() const
	{
		const auto result = subsystemsByType.find(std::type_index(typeid(TSubsystem)));
		if (result != subsystemsByType.end())
		{
			return static_cast<const TSubsystem*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	auto System::GetSubsystems()
	{
		return subsystems |
			   std::views::filter(
				   [](const auto& subsystem)
				   {
					   return dynamic_cast<TSubsystem*>(subsystem.get()) != nullptr;
				   }) |
			   std::views::transform(
				   [](const auto& subsystem) -> TSubsystem&
				   {
					   return static_cast<TSubsystem&>(*subsystem);
				   });
	}

	template <std::derived_from<Subsystem> TSubsystem>
	const auto System::GetSubsystems() const
	{
		return subsystems |
			   std::views::filter(
				   [](const auto& subsystem)
				   {
					   return dynamic_cast<TSubsystem*>(subsystem.get()) != nullptr;
				   }) |
			   std::views::transform(
				   [](const auto& subsystem) -> const TSubsystem&
				   {
					   return static_cast<const TSubsystem&>(*subsystem);
				   });
	}
}
