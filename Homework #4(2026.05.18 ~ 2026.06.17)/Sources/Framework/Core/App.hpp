#pragma once

#include <concepts>

#include "AppSubsystem.hpp"
#include "System.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	/**
	 * @class App
	 * @brief 게임 측 서브시스템과 프레임 갱신 순서를 관리합니다.
	 */
	class App : public System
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
		 * @brief 지정한 형식의 서브시스템을 해당 앱에서 조회합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 앱 서브시스템의 포인터
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetSubsystem();

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 앱에서 조회합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 앱 서브시스템의 포인터
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* GetSubsystem() const;

		/**
		 * @brief `Subsystems`를 반환합니다.
		 * @return `Subsystems`
		 */
		[[nodiscard]] auto GetSubsystems();

		/**
		 * @brief `Subsystems`를 반환합니다.
		 * @return `Subsystems`
		 */
		[[nodiscard]] const auto GetSubsystems() const;

		/**
		 * @brief 인스턴스를 반환합니다.
		 * @return 인스턴스 참조
		 */
		[[nodiscard]] static App& GetInstance();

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
	TSubsystem* App::GetSubsystem()
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	const TSubsystem* App::GetSubsystem() const
	{
		return System::GetSubsystem<TSubsystem>();
	}

	inline auto App::GetSubsystems()
	{
		return System::GetSubsystems<AppSubsystem>();
	}

	inline const auto App::GetSubsystems() const
	{
		return System::GetSubsystems<AppSubsystem>();
	}

	inline App& App::GetInstance()
	{
		return *instance;
	}
}
