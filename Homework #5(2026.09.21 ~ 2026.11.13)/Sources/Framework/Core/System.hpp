#pragma once

#include "Common.hpp"
#include "Subsystem.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	/**
	 * @class System
	 * @brief 서브시스템을 타입별로 소유하고 우선순위에 따라 생명주기를 처리합니다.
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
		 * @brief 등록된 서브시스템을 초기화합니다.
		 * @return 서브시스템 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		virtual SystemStatus Startup();

		/**
		 * @brief `Routine`를 처리합니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus Routine();

		/**
		 * @brief 등록된 서브시스템을 종료합니다.
		 */
		virtual void Shutdown();

	protected:
		/**
		 * @brief 서브시스템을 추가합니다.
		 * @tparam TResult 반환할 결과 타입
		 * @return 처리 결과가 가리키는 대상의 포인터
		 */
		template <std::derived_from<TSubsystem> TResult>
		TResult* AddSubsystem();

		/**
		 * @brief 서브시스템을 제거합니다.
		 * @tparam TResult 반환할 결과 타입
		 */
		template <std::derived_from<TSubsystem> TResult>
		void RemoveSubsystem();

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 시스템에서 조회합니다.
		 * @tparam TResult 반환할 결과 타입
		 * @return 지정한 형식으로 등록된 시스템 서브시스템의 포인터
		 */
		template <std::derived_from<TSubsystem> TResult>
		[[nodiscard]] TResult* GetSubsystem() noexcept;

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 시스템에서 조회합니다.
		 * @tparam TResult 반환할 결과 타입
		 * @return 지정한 형식으로 등록된 시스템 서브시스템의 포인터
		 */
		template <std::derived_from<TSubsystem> TResult>
		[[nodiscard]] const TResult* GetSubsystem() const noexcept;

		/**
		 * @brief `Subsystems`를 반환합니다.
		 * @return `Subsystems`
		 */
		[[nodiscard]] auto GetSubsystems() noexcept;

		/**
		 * @brief `Subsystems`를 반환합니다.
		 * @return `Subsystems`
		 */
		[[nodiscard]] auto GetSubsystems() const noexcept;

		/**
		 * @brief 서브시스템 추가를 알리는 이벤트에 대응합니다.
		 * @tparam TResult 반환할 결과 타입
		 * @param callback 콜백
		 * @return 서브시스템 추가 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<TSubsystem> TResult>
		Delegate<TSubsystem*>::ListenerId OnSubsystemAdded(Action<TResult*> callback);

		/**
		 * @brief 서브시스템 추가를 알리는 이벤트에 대응합니다.
		 * @tparam TResult 반환할 결과 타입
		 * @tparam TObject 객체에 사용할 타입
		 * @param object 객체
		 * @param method `method`
		 * @return 서브시스템 추가 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<TSubsystem> TResult, class TObject>
		Delegate<TSubsystem*>::ListenerId OnSubsystemAdded(TObject* object, void (TObject::*method)(TResult*));

		/**
		 * @brief 서브시스템 제거를 알리는 이벤트에 대응합니다.
		 * @tparam TResult 반환할 결과 타입
		 * @param callback 콜백
		 * @return 서브시스템 제거 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<TSubsystem> TResult>
		Delegate<TSubsystem*>::ListenerId OnSubsystemRemoved(Action<TResult*> callback);

		/**
		 * @brief 서브시스템 제거를 알리는 이벤트에 대응합니다.
		 * @tparam TResult 반환할 결과 타입
		 * @tparam TObject 객체에 사용할 타입
		 * @param object 객체
		 * @param method `method`
		 * @return 서브시스템 제거 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<TSubsystem> TResult, class TObject>
		Delegate<TSubsystem*>::ListenerId OnSubsystemRemoved(TObject* object, void (TObject::*method)(TResult*));

	private:
		/**
		 * @brief 이 객체가 소유하는 `subsystems`.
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
