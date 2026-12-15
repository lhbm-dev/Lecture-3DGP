/**
 * @file
 * @brief 서브시스템 타입별 소유와 우선순위 기반 생명주기 관리 템플릿을 선언합니다.
 */

#pragma once

#include "Common.hpp"
#include "Subsystem.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	/**
	 * @class System
	 * @brief 서브시스템 타입별 소유와 우선순위 기반 생명주기 관리 기능을 제공합니다.
	 * @tparam TSubsystem 관리할 서브시스템 기본 타입
	 */
	template <std::derived_from<Subsystem> TSubsystem>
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
		 * @brief 등록된 서브시스템을 우선순위 순으로 초기화합니다.
		 * @return 서브시스템 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		virtual SystemStatus Startup();

		/**
		 * @brief 한 프레임 동안 시스템의 주 처리 루틴을 실행합니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus Routine();

		/**
		 * @brief 등록된 서브시스템을 역순으로 종료하고 목록을 정리합니다.
		 */
		virtual void Shutdown();

	protected:
		/**
		 * @brief 지정한 타입의 서브시스템을 해당 시스템에 추가합니다.
		 * @tparam TResult 추가할 서브시스템 타입
		 * @return 새로 추가한 서브시스템, 이미 등록되어 있으면 기존 서브시스템 포인터
		 */
		template <std::derived_from<TSubsystem> TResult>
		TResult* AddSubsystem();

		/**
		 * @brief 지정한 타입의 서브시스템을 해당 시스템에서 제거합니다.
		 * @tparam TResult 제거할 서브시스템 타입
		 */
		template <std::derived_from<TSubsystem> TResult>
		void RemoveSubsystem();

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 시스템에서 조회합니다.
		 * @tparam TResult 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 서브시스템 포인터
		 * @retval nullptr 해당 타입의 서브시스템이 등록되지 않은 경우
		 */
		template <std::derived_from<TSubsystem> TResult>
		[[nodiscard]] TResult* GetSubsystem() noexcept;

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 시스템에서 조회합니다.
		 * @tparam TResult 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 서브시스템 포인터
		 * @retval nullptr 해당 타입의 서브시스템이 등록되지 않은 경우
		 */
		template <std::derived_from<TSubsystem> TResult>
		[[nodiscard]] const TResult* GetSubsystem() const noexcept;

		/**
		 * @brief 등록된 모든 서브시스템을 순회할 수 있는 뷰를 반환합니다.
		 * @return 등록된 서브시스템 포인터를 열거하는 range 뷰
		 */
		[[nodiscard]] auto GetSubsystems() noexcept;

		/**
		 * @brief 등록된 모든 서브시스템을 읽기 전용으로 순회할 수 있는 뷰를 반환합니다.
		 * @return 등록된 읽기 전용 서브시스템 포인터를 열거하는 range 뷰
		 */
		[[nodiscard]] auto GetSubsystems() const noexcept;

		/**
		 * @brief 지정한 타입의 서브시스템이 추가될 때 호출할 콜백을 등록합니다.
		 * @tparam TResult 감시할 서브시스템 타입
		 * @param[in] callback 서브시스템이 추가될 때 호출할 콜백
		 * @return 등록 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<TSubsystem> TResult>
		Delegate<TSubsystem*>::ListenerId OnSubsystemAdded(Action<TResult*> callback);

		/**
		 * @brief 지정한 타입의 서브시스템이 추가될 때 호출할 멤버 함수를 등록합니다.
		 * @tparam TResult 감시할 서브시스템 타입
		 * @tparam TObject 멤버 함수를 호출할 대상 객체 타입
		 * @param[in] object 멤버 함수를 호출할 대상 객체
		 * @param[in] method 서브시스템이 추가될 때 호출할 멤버 함수 포인터
		 * @return 등록 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<TSubsystem> TResult, class TObject>
		Delegate<TSubsystem*>::ListenerId OnSubsystemAdded(TObject* object, void (TObject::*method)(TResult*));

		/**
		 * @brief 지정한 타입의 서브시스템이 제거될 때 호출할 콜백을 등록합니다.
		 * @tparam TResult 감시할 서브시스템 타입
		 * @param[in] callback 서브시스템이 제거될 때 호출할 콜백
		 * @return 등록 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<TSubsystem> TResult>
		Delegate<TSubsystem*>::ListenerId OnSubsystemRemoved(Action<TResult*> callback);

		/**
		 * @brief 지정한 타입의 서브시스템이 제거될 때 호출할 멤버 함수를 등록합니다.
		 * @tparam TResult 감시할 서브시스템 타입
		 * @tparam TObject 멤버 함수를 호출할 대상 객체 타입
		 * @param[in] object 멤버 함수를 호출할 대상 객체
		 * @param[in] method 서브시스템이 제거될 때 호출할 멤버 함수 포인터
		 * @return 등록 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<TSubsystem> TResult, class TObject>
		Delegate<TSubsystem*>::ListenerId OnSubsystemRemoved(TObject* object, void (TObject::*method)(TResult*));

	private:
		/**
		 * @brief 해당 시스템이 소유하는 서브시스템 목록.
		 */
		std::vector<std::unique_ptr<TSubsystem>> subsystems;

		/**
		 * @brief 형식별로 서브시스템을 조회하기 위한 연관 자료구조.
		 */
		std::unordered_map<std::type_index, TSubsystem*> subsystemsByType;

		/**
		 * @brief 서브시스템 추가 리스너의 연결 정보를 찾기 위한 자료구조.
		 */
		std::unordered_map<std::type_index, Delegate<TSubsystem*>> onSubsystemAdded;

		/**
		 * @brief 서브시스템 제거 리스너의 연결 정보를 찾기 위한 자료구조.
		 */
		std::unordered_map<std::type_index, Delegate<TSubsystem*>> onSubsystemRemoved;
	};

	template <std::derived_from<Subsystem> TSubsystem>
	SystemStatus System<TSubsystem>::Startup()
	{
		std::ranges::sort(subsystems, std::ranges::less{}, &Subsystem::GetPriority);

		for (const std::unique_ptr<TSubsystem>& subsystem : subsystems)
		{
			if (subsystem->OnStartup() == SystemStatus::FAILURE)
			{
				return SystemStatus::FAILURE;
			}
		}

		return SystemStatus::CONTINUE;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	SystemStatus System<TSubsystem>::Routine()
	{
		return SystemStatus::CONTINUE;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	void System<TSubsystem>::Shutdown()
	{
		for (const std::unique_ptr<TSubsystem>& subsystem : subsystems | std::views::reverse)
		{
			TSubsystem*           pointer = subsystem.get();
			const std::type_index type(typeid(*pointer));
			if (const auto result = onSubsystemRemoved.find(type); result != onSubsystemRemoved.end())
			{
				result->second.Broadcast(pointer);
			}

			pointer->OnShutdown();
		}

		for (auto& [type, delegate] : onSubsystemAdded)
		{
			delegate.Clear();
		}

		for (auto& [type, delegate] : onSubsystemRemoved)
		{
			delegate.Clear();
		}

		onSubsystemAdded.clear();
		onSubsystemRemoved.clear();
		subsystems.clear();
		subsystemsByType.clear();
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<TSubsystem> TResult>
	TResult* System<TSubsystem>::AddSubsystem()
	{
		const std::type_index type(typeid(TResult));
		const auto            result = subsystemsByType.find(type);
		if (result != subsystemsByType.end())
		{
			return static_cast<TResult*>(result->second);
		}

		auto  subsystem = std::make_unique<TResult>();
		auto* pointer = subsystem.get();
		subsystems.push_back(std::move(subsystem));
		subsystemsByType.emplace(type, pointer);

		if (const auto found = onSubsystemAdded.find(type); found != onSubsystemAdded.end())
		{
			found->second.Broadcast(pointer);
		}

		return pointer;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<TSubsystem> TResult>
	void System<TSubsystem>::RemoveSubsystem()
	{
		const std::type_index type(typeid(TResult));
		const auto            result = subsystemsByType.find(type);
		if (result == subsystemsByType.end())
		{
			return;
		}

		TSubsystem* pointer = result->second;
		if (const auto found = onSubsystemRemoved.find(type); found != onSubsystemRemoved.end())
		{
			found->second.Broadcast(pointer);
		}

		pointer->OnShutdown();

		subsystemsByType.erase(result);
		std::erase_if(
			subsystems,
			[pointer](const std::unique_ptr<TSubsystem>& subsystem)
			{
				return subsystem.get() == pointer;
			});
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<TSubsystem> TResult>
	TResult* System<TSubsystem>::GetSubsystem() noexcept
	{
		const auto result = subsystemsByType.find(std::type_index(typeid(TResult)));
		if (result != subsystemsByType.end())
		{
			return static_cast<TResult*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<TSubsystem> TResult>
	const TResult* System<TSubsystem>::GetSubsystem() const noexcept
	{
		const auto result = subsystemsByType.find(std::type_index(typeid(TResult)));
		if (result != subsystemsByType.end())
		{
			return static_cast<const TResult*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	auto System<TSubsystem>::GetSubsystems() noexcept
	{
		return subsystems | std::views::transform(
								[](const auto& subsystem) -> TSubsystem*
								{
									return subsystem.get();
								});
	}

	template <std::derived_from<Subsystem> TSubsystem>
	auto System<TSubsystem>::GetSubsystems() const noexcept
	{
		return subsystems | std::views::transform(
								[](const auto& subsystem) -> const TSubsystem*
								{
									return subsystem.get();
								});
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<TSubsystem> TResult>
	Delegate<TSubsystem*>::ListenerId System<TSubsystem>::OnSubsystemAdded(Action<TResult*> callback)
	{
		return onSubsystemAdded[std::type_index(typeid(TResult))].AddListener(
			[callback = std::move(callback)](TSubsystem* subsystem)
			{
				if (callback)
				{
					callback(static_cast<TResult*>(subsystem));
				}
			});
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<TSubsystem> TResult, class TObject>
	Delegate<TSubsystem*>::ListenerId System<TSubsystem>::OnSubsystemAdded(
		TObject* object,
		void (TObject::*method)(TResult*))
	{
		return OnSubsystemAdded<TResult>(std::bind_front(method, object));
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<TSubsystem> TResult>
	Delegate<TSubsystem*>::ListenerId System<TSubsystem>::OnSubsystemRemoved(Action<TResult*> callback)
	{
		return onSubsystemRemoved[std::type_index(typeid(TResult))].AddListener(
			[callback = std::move(callback)](TSubsystem* subsystem)
			{
				if (callback)
				{
					callback(static_cast<TResult*>(subsystem));
				}
			});
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<TSubsystem> TResult, class TObject>
	Delegate<TSubsystem*>::ListenerId System<TSubsystem>::OnSubsystemRemoved(
		TObject* object,
		void (TObject::*method)(TResult*))
	{
		return OnSubsystemRemoved<TResult>(std::bind_front(method, object));
	}
}
