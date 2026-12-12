#pragma once

#include "AppSubsystem.hpp"
#include "Common.hpp"
#include "System.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	/**
	 * @class App
	 * @brief 게임 측 서브시스템과 프레임 갱신 순서를 관리합니다.
	 */
	class App : public System<AppSubsystem>
	{
	public:
		/**
		 * @brief 해당 앱을 초기화합니다.
		 * @return 앱 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus Startup() override;

		/**
		 * @brief `Routine`를 처리합니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus Routine() override;

		/**
		 * @brief 해당 앱을 종료합니다.
		 */
		void Shutdown() override;

		/**
		 * @brief 서브시스템을 추가합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 처리 결과가 가리키는 대상의 포인터
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		TSubsystem* AddSubsystem();

		/**
		 * @brief 서브시스템을 제거합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		void RemoveSubsystem();

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 앱에서 조회합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 앱 서브시스템의 포인터
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetSubsystem() noexcept;

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 앱에서 조회합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 앱 서브시스템의 포인터
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* GetSubsystem() const noexcept;

		/**
		 * @brief 서브시스템 추가를 알리는 이벤트에 대응합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @param callback 콜백
		 * @return 서브시스템 추가 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		Delegate<AppSubsystem*>::ListenerId OnSubsystemAdded(Action<TSubsystem*> callback);

		/**
		 * @brief 서브시스템 추가를 알리는 이벤트에 대응합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @tparam TObject 객체에 사용할 타입
		 * @param object 객체
		 * @param method `method`
		 * @return 서브시스템 추가 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<AppSubsystem> TSubsystem, class TObject>
		Delegate<AppSubsystem*>::ListenerId OnSubsystemAdded(TObject* object, void (TObject::*method)(TSubsystem*));

		/**
		 * @brief 서브시스템 제거를 알리는 이벤트에 대응합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @param callback 콜백
		 * @return 서브시스템 제거 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		Delegate<AppSubsystem*>::ListenerId OnSubsystemRemoved(Action<TSubsystem*> callback);

		/**
		 * @brief 서브시스템 제거를 알리는 이벤트에 대응합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @tparam TObject 객체에 사용할 타입
		 * @param object 객체
		 * @param method `method`
		 * @return 서브시스템 제거 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<AppSubsystem> TSubsystem, class TObject>
		Delegate<AppSubsystem*>::ListenerId OnSubsystemRemoved(TObject* object, void (TObject::*method)(TSubsystem*));

		/**
		 * @brief 인스턴스를 반환합니다.
		 * @return 인스턴스 참조
		 */
		[[nodiscard]] static App& GetInstance() noexcept;

	private:
		/**
		 * @brief 고정 주기 및 일반 갱신에 앞서 앱 서브시스템의 사전 갱신을 실행합니다.
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus EarlyUpdate();

		/**
		 * @brief 앱 서브시스템에 한 번의 고정 주기 갱신을 실행합니다.
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus FixedUpdate();

		/**
		 * @brief 고정 주기 처리가 끝난 뒤 앱 서브시스템의 일반 프레임 갱신을 실행합니다.
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus Update();

		/**
		 * @brief 일반 갱신이 끝난 뒤 앱 서브시스템의 후처리를 실행합니다.
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus LateUpdate();

		/**
		 * @brief 공유 인스턴스.
		 */
		inline static App* instance = nullptr;
	};

	template <std::derived_from<AppSubsystem> TSubsystem>
	TSubsystem* App::AddSubsystem()
	{
		return System::AddSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	void App::RemoveSubsystem()
	{
		System::RemoveSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	TSubsystem* App::GetSubsystem() noexcept
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	const TSubsystem* App::GetSubsystem() const noexcept
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	Delegate<AppSubsystem*>::ListenerId App::OnSubsystemAdded(Action<TSubsystem*> callback)
	{
		return System::OnSubsystemAdded<TSubsystem>(std::move(callback));
	}

	template <std::derived_from<AppSubsystem> TSubsystem, class TObject>
	Delegate<AppSubsystem*>::ListenerId App::OnSubsystemAdded(TObject* object, void (TObject::*method)(TSubsystem*))
	{
		return System::OnSubsystemAdded<TSubsystem>(object, method);
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	Delegate<AppSubsystem*>::ListenerId App::OnSubsystemRemoved(Action<TSubsystem*> callback)
	{
		return System::OnSubsystemRemoved<TSubsystem>(std::move(callback));
	}

	template <std::derived_from<AppSubsystem> TSubsystem, class TObject>
	Delegate<AppSubsystem*>::ListenerId App::OnSubsystemRemoved(TObject* object, void (TObject::*method)(TSubsystem*))
	{
		return System::OnSubsystemRemoved<TSubsystem>(object, method);
	}

	inline App& App::GetInstance() noexcept
	{
		ASSERT_FMT(instance, "App 인스턴스가 초기화되지 않았습니다.");

		return *instance;
	}
}
