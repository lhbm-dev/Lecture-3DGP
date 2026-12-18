/**
 * @file
 * @brief 서브시스템과 플러그인의 소유, 조회 및 생명주기 관리 인터페이스를 선언합니다.
 */

#pragma once

#include <concepts>
#include <ranges>
#include <typeindex>
#include <unordered_map>

#include "Delegate.hpp"
#include "PluginBase.hpp"
#include "Subsystem.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	/**
	 * @class System
	 * @brief 서브시스템과 플러그인의 소유, 조회 및 생명주기 관리 기능을 제공합니다.
	 * @tparam TSubsystem 해당 시스템이 소유하고 관리할 서브시스템 기반 타입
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
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		virtual SystemStatus Startup(SystemContext& context);

		/**
		 * @brief 한 프레임의 시스템 실행 단계를 수행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		virtual SystemStatus Routine(SystemContext& context);

		/**
		 * @brief 등록된 서브시스템을 종료합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void Shutdown(SystemContext& context);

		/**
		 * @brief 지정한 타입의 플러그인을 설치하고 해당 시스템에 등록합니다.
		 * @tparam TPlugin 설치할 플러그인 타입
		 * @tparam TArgs 플러그인 생성자에 전달할 인자 타입 목록
		 * @param[in,out] context 플러그인 설치에 전달할 실행 컨텍스트
		 * @param[in] args 플러그인 생성자에 전달할 인자 목록
		 * @return 새로 설치한 플러그인, 같은 타입이 이미 등록되어 있으면 기존 플러그인, 설치에 실패하면 널 값
		 */
		template <std::derived_from<PluginBase> TPlugin, class... TArgs>
		TPlugin* AddPlugin(SystemContext& context, TArgs&&... args);

		/**
		 * @brief 지정한 타입의 플러그인을 해제하고 해당 시스템에서 제거합니다.
		 * @tparam TPlugin 제거할 플러그인 타입
		 * @param[in,out] context 플러그인 해제에 전달할 실행 컨텍스트
		 */
		template <std::derived_from<PluginBase> TPlugin>
		void RemovePlugin(SystemContext& context);

		/**
		 * @brief 지정한 타입으로 등록된 플러그인을 조회합니다.
		 * @tparam TPlugin 조회할 플러그인 타입
		 * @return 해당 타입으로 등록된 플러그인, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<PluginBase> TPlugin>
		[[nodiscard]] TPlugin* GetPlugin() noexcept;

		/**
		 * @brief 지정한 타입으로 등록된 플러그인을 조회합니다.
		 * @tparam TPlugin 조회할 플러그인 타입
		 * @return 해당 타입으로 등록된 플러그인, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<PluginBase> TPlugin>
		[[nodiscard]] const TPlugin* GetPlugin() const noexcept;

		/**
		 * @brief 지정한 타입의 서브시스템을 해당 시스템에 추가합니다.
		 * @tparam TResult 추가할 서브시스템 타입
		 * @return 새로 추가한 서브시스템, 같은 타입이 이미 등록되어 있으면 기존 서브시스템
		 */
		template <std::derived_from<TSubsystem> TResult>
		TResult* AddSubsystem();

		/**
		 * @brief 지정한 타입의 서브시스템을 종료하고 해당 시스템에서 제거합니다.
		 * @tparam TResult 제거할 서브시스템 타입
		 * @param[in,out] context 서브시스템의 종료 콜백에 전달할 실행 컨텍스트
		 */
		template <std::derived_from<TSubsystem> TResult>
		void RemoveSubsystem(SystemContext& context);

		/**
		 * @brief 지정한 타입의 서브시스템을 해당 시스템에서 조회합니다.
		 * @tparam TResult 조회할 서브시스템 타입
		 * @return 해당 타입으로 등록된 서브시스템, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<TSubsystem> TResult>
		[[nodiscard]] TResult* GetSubsystem() noexcept;

		/**
		 * @brief 지정한 타입의 서브시스템을 해당 시스템에서 조회합니다.
		 * @tparam TResult 조회할 서브시스템 타입
		 * @return 해당 타입으로 등록된 서브시스템, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<TSubsystem> TResult>
		[[nodiscard]] const TResult* GetSubsystem() const noexcept;

		/**
		 * @brief 지정한 타입 또는 그 파생 타입으로 등록된 서브시스템을 찾습니다.
		 * @tparam TResult 찾을 서브시스템의 기반 또는 파생 타입
		 * @return 일치하거나 파생된 첫 번째 서브시스템, 없으면 널 값
		 */
		template <std::derived_from<TSubsystem> TResult>
		[[nodiscard]] TResult* FindSubsystemByType() noexcept;

		/**
		 * @brief 지정한 타입 또는 그 파생 타입으로 등록된 서브시스템을 찾습니다.
		 * @tparam TResult 찾을 서브시스템의 기반 또는 파생 타입
		 * @return 일치하거나 파생된 첫 번째 서브시스템, 없으면 널 값
		 */
		template <std::derived_from<TSubsystem> TResult>
		[[nodiscard]] const TResult* FindSubsystemByType() const noexcept;

		/**
		 * @brief 지정한 타입의 서브시스템이 추가될 때 호출할 콜백을 등록합니다.
		 * @tparam TResult 추가 통지를 구독할 서브시스템 타입
		 * @param[in] callback 서브시스템이 추가될 때 호출할 콜백
		 * @return 등록한 추가 통지 리스너의 식별자
		 */
		template <std::derived_from<TSubsystem> TResult>
		Delegate<TSubsystem*>::ListenerId OnSubsystemAdded(Action<TResult*> callback);

		/**
		 * @brief 지정한 타입의 서브시스템이 추가될 때 호출할 멤버 함수 콜백을 등록합니다.
		 * @tparam TResult 추가 통지를 구독할 서브시스템 타입
		 * @tparam TObject 콜백 멤버 함수를 소유한 객체 타입
		 * @param[in] object 콜백을 호출할 대상 객체
		 * @param[in] method 대상 객체에서 호출할 멤버 함수 포인터
		 * @return 등록한 추가 통지 리스너의 식별자
		 */
		template <std::derived_from<TSubsystem> TResult, class TObject>
		Delegate<TSubsystem*>::ListenerId OnSubsystemAdded(TObject* object, void (TObject::*method)(TResult*));

		/**
		 * @brief 지정한 타입의 서브시스템이 제거될 때 호출할 콜백을 등록합니다.
		 * @tparam TResult 제거 통지를 구독할 서브시스템 타입
		 * @param[in] callback 서브시스템이 제거될 때 호출할 콜백
		 * @return 등록한 제거 통지 리스너의 식별자
		 */
		template <std::derived_from<TSubsystem> TResult>
		Delegate<TSubsystem*>::ListenerId OnSubsystemRemoved(Action<TResult*> callback);

		/**
		 * @brief 지정한 타입의 서브시스템이 제거될 때 호출할 멤버 함수 콜백을 등록합니다.
		 * @tparam TResult 제거 통지를 구독할 서브시스템 타입
		 * @tparam TObject 콜백 멤버 함수를 소유한 객체 타입
		 * @param[in] object 콜백을 호출할 대상 객체
		 * @param[in] method 대상 객체에서 호출할 멤버 함수 포인터
		 * @return 등록한 제거 통지 리스너의 식별자
		 */
		template <std::derived_from<TSubsystem> TResult, class TObject>
		Delegate<TSubsystem*>::ListenerId OnSubsystemRemoved(TObject* object, void (TObject::*method)(TResult*));

	protected:
		/**
		 * @brief 등록된 서브시스템을 순회할 수 있는 범위를 반환합니다.
		 * @return 등록된 서브시스템의 순회 범위
		 */
		[[nodiscard]] auto GetSubsystems() noexcept;

		/**
		 * @brief 등록된 서브시스템을 순회할 수 있는 범위를 반환합니다.
		 * @return 등록된 서브시스템의 순회 범위
		 */
		[[nodiscard]] auto GetSubsystems() const noexcept;

		/**
		 * @brief 등록된 각 서브시스템에 지정한 단계 메서드를 순서대로 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @param[in] step 각 서브시스템에서 호출할 단계 메서드 포인터
		 * @return 각 단계에서 처음 반환된 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus RunSubsystemStep(SystemContext& context, SystemStatus (TSubsystem::*step)(SystemContext&));

	private:
		/**
		 * @brief 해당 시스템에 설치된 플러그인 목록.
		 */
		std::vector<std::unique_ptr<PluginBase>> plugins;

		/**
		 * @brief 형식별로 플러그인을 조회하기 위한 연관 자료구조.
		 */
		std::unordered_map<std::type_index, PluginBase*> pluginsByType;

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
	SystemStatus System<TSubsystem>::Startup(SystemContext& context)
	{
		std::ranges::stable_sort(subsystems, std::ranges::less{}, &Subsystem::GetPriority);

		for (const std::unique_ptr<TSubsystem>& subsystem : subsystems)
		{
			const SystemStatus status = subsystem->OnStartup(context);
			if (status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	SystemStatus System<TSubsystem>::Routine(SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	void System<TSubsystem>::Shutdown(SystemContext& context)
	{
		for (const std::unique_ptr<PluginBase>& plugin : plugins | std::views::reverse)
		{
			plugin->OnUninstall(context);
		}

		plugins.clear();
		pluginsByType.clear();

		for (const std::unique_ptr<TSubsystem>& subsystem : subsystems | std::views::reverse)
		{
			TSubsystem*           pointer = subsystem.get();
			const std::type_index type(typeid(*pointer));
			if (const auto result = onSubsystemRemoved.find(type); result != onSubsystemRemoved.end())
			{
				result->second.Broadcast(pointer);
			}

			pointer->OnShutdown(context);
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
	template <std::derived_from<PluginBase> TPlugin, class... TArgs>
	TPlugin* System<TSubsystem>::AddPlugin(SystemContext& context, TArgs&&... args)
	{
		const std::type_index type(typeid(TPlugin));
		const auto            result = pluginsByType.find(type);
		if (result != pluginsByType.end())
		{
			return static_cast<TPlugin*>(result->second);
		}

		auto     plugin = std::make_unique<TPlugin>(std::forward<TArgs>(args)...);
		TPlugin* pointer = plugin.get();
		if (pointer->OnInstall(context) != SystemStatus::CONTINUE)
		{
			pointer->OnUninstall(context);
			return nullptr;
		}

		plugins.push_back(std::move(plugin));
		pluginsByType.emplace(type, pointer);
		return pointer;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<PluginBase> TPlugin>
	void System<TSubsystem>::RemovePlugin(SystemContext& context)
	{
		const std::type_index type(typeid(TPlugin));
		const auto            result = pluginsByType.find(type);
		if (result == pluginsByType.end())
		{
			return;
		}

		PluginBase* pointer = result->second;
		pointer->OnUninstall(context);

		pluginsByType.erase(result);
		std::erase_if(
			plugins,
			[pointer](const std::unique_ptr<PluginBase>& plugin)
			{
				return plugin.get() == pointer;
			});
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<PluginBase> TPlugin>
	TPlugin* System<TSubsystem>::GetPlugin() noexcept
	{
		const auto result = pluginsByType.find(std::type_index(typeid(TPlugin)));
		if (result != pluginsByType.end())
		{
			return static_cast<TPlugin*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<PluginBase> TPlugin>
	const TPlugin* System<TSubsystem>::GetPlugin() const noexcept
	{
		const auto result = pluginsByType.find(std::type_index(typeid(TPlugin)));
		if (result != pluginsByType.end())
		{
			return static_cast<const TPlugin*>(result->second);
		}

		return nullptr;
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
	void System<TSubsystem>::RemoveSubsystem(SystemContext& context)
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

		pointer->OnShutdown(context);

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
	template <std::derived_from<TSubsystem> TResult>
	TResult* System<TSubsystem>::FindSubsystemByType() noexcept
	{
		if (TResult* exact = GetSubsystem<TResult>())
		{
			return exact;
		}

		for (const std::unique_ptr<TSubsystem>& subsystem : subsystems)
		{
			if (TResult* match = dynamic_cast<TResult*>(subsystem.get()))
			{
				return match;
			}
		}

		return nullptr;
	}

	template <std::derived_from<Subsystem> TSubsystem>
	template <std::derived_from<TSubsystem> TResult>
	const TResult* System<TSubsystem>::FindSubsystemByType() const noexcept
	{
		if (const TResult* exact = GetSubsystem<TResult>())
		{
			return exact;
		}

		for (const std::unique_ptr<TSubsystem>& subsystem : subsystems)
		{
			if (const TResult* match = dynamic_cast<const TResult*>(subsystem.get()))
			{
				return match;
			}
		}

		return nullptr;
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
	SystemStatus System<TSubsystem>::RunSubsystemStep(
		SystemContext& context,
		SystemStatus (TSubsystem::*step)(SystemContext&))
	{
		for (TSubsystem* subsystem : GetSubsystems())
		{
			const SystemStatus status = (subsystem->*step)(context);
			if (status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}
}
