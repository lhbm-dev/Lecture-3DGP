/**
 * @file
 * @brief 월드 등록·전환 관리와 현재 월드의 프레임 진행 인터페이스를 선언합니다.
 */

#pragma once

#include <optional>

#include "../Core/AppSubsystem.hpp"
#include "../Core/Delegate.hpp"

#include "World.hpp"

namespace TUK
{
	/**
	 * @class WorldSubsystem
	 * @brief 월드 등록·전환 관리와 현재 월드의 프레임 진행 기능을 제공합니다.
	 */
	class WorldSubsystem : public AppSubsystem
	{
	public:
		WorldSubsystem() noexcept;

		/**
		 * @brief 퇴장한 월드의 엔티티를 다음 월드로 넘기는 중인지 확인합니다.
		 * @return 엔티티를 넘기는 중이면 참
		 */
		[[nodiscard]] bool IsTransferringPersistentEntities() const noexcept;

		/**
		 * @brief 지정한 월드를 해당 서브시스템에 등록합니다.
		 * @param[in] world 해당 서브시스템에 등록할 월드
		 * @return 등록한 월드
		 */
		World* AddWorld(std::unique_ptr<World> world);

		/**
		 * @brief 지정한 타입으로 등록된 월드를 찾습니다.
		 * @tparam TWorld 찾을 월드 타입
		 * @return 해당 타입으로 등록된 첫 번째 월드, 없으면 널 값
		 */
		template <std::derived_from<World> TWorld>
		[[nodiscard]] TWorld* FindWorldByType() noexcept;

		/**
		 * @brief 다음 프레임 시작에 현재 월드에서 퇴장하도록 예약합니다.
		 */
		void ExitWorld();

		/**
		 * @brief 다음 프레임 시작에 처리할 월드 교체를 요청합니다.
		 * @param[in] targetWorld 전환할 등록 월드의 비소유 포인터
		 * @return 전환 요청을 수락했는지 여부
		 */
		[[nodiscard]] virtual bool RequestWorldChange(World* targetWorld);

		/**
		 * @brief 월드 진입 시작 이벤트를 반환합니다.
		 * @return 월드 초기화 직전에 발행하는 이벤트
		 */
		[[nodiscard]] Delegate<const World*>& OnWorldEntered() noexcept;

		/**
		 * @brief 월드 진입 완료 이벤트를 반환합니다.
		 * @return 월드 초기화를 마쳤을 때 발행하는 이벤트
		 */
		[[nodiscard]] Delegate<const World*>& OnWorldEnterCompleted() noexcept;

		/**
		 * @brief 월드 퇴장 시작 이벤트를 반환합니다.
		 * @return 월드 퇴장 처리를 시작할 때 발행하는 이벤트
		 * @note 예약된 월드 교체에서는 기존 월드를 정리하기 한 프레임 전에 발행합니다.
		 */
		[[nodiscard]] Delegate<const World*>& OnWorldExited() noexcept;

		/**
		 * @brief 월드 퇴장 완료 이벤트를 반환합니다.
		 * @return 퇴장한 월드의 처리를 마쳤을 때 발행하는 이벤트
		 */
		[[nodiscard]] Delegate<const World*>& OnWorldExitCompleted() noexcept;

		/**
		 * @brief 현재 실행 중인 월드를 반환합니다.
		 * @return 현재 실행 중인 월드, 활성 월드가 없으면 널 값
		 */
		[[nodiscard]] World* GetCurrentWorld() noexcept;

		/**
		 * @brief 현재 실행 중인 월드를 반환합니다.
		 * @return 현재 실행 중인 월드, 활성 월드가 없으면 널 값
		 */
		[[nodiscard]] const World* GetCurrentWorld() const noexcept;

		/**
		 * @brief 렌더링에 앞서 필요한 상태를 준비합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void PreRender(SystemContext& context);

		/**
		 * @brief 현재 월드의 렌더링을 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void Render(SystemContext& context);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void PostRender(SystemContext& context);

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 시작 월드를 선택했으면 계속 진행, 등록된 월드가 없으면 실패
		 */
		SystemStatus OnStartup([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 앱의 프레임 갱신이 시작될 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnUpdate([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnShutdown([[maybe_unused]] SystemContext& context) override;

	protected:
		/**
		 * @brief 대상이 등록된 월드이며 현재 월드와 다른지 확인합니다.
		 * @param[in] targetWorld 교체할 대상 월드
		 * @return 대상으로 지정할 수 있으면 참, 그렇지 않으면 거짓
		 */
		[[nodiscard]] bool CanRequestWorldChange(const World* targetWorld) const noexcept;

	private:
		/**
		 * @brief 프레임 시작에 예약된 월드 교체 또는 퇴장을 처리합니다.
		 * @param[out] persistentEntities 새 월드로 넘길 지속 엔티티
		 * @return 해당 프레임에 현재 월드의 사전 갱신을 진행할 수 있으면 참
		 */
		[[nodiscard]] bool ApplyPendingWorldChange(std::vector<std::unique_ptr<Entity>>& persistentEntities);

		/**
		 * @brief 지정한 월드의 퇴장을 시작하고 리스너에 알립니다.
		 * @param[in] world 퇴장할 월드
		 * @return 해당 월드가 퇴장을 시작했으면 참
		 */
		[[nodiscard]] bool BeginWorldExit(World* world);

		/**
		 * @brief 현재 실행 중인 월드의 퇴장 처리를 수행합니다.
		 * @param[in] hasPersistentEntities 다음 월드로 넘길 엔티티가 있으면 참
		 */
		void ExitCurrentWorld(bool hasPersistentEntities = false);

		/**
		 * @brief 해당 서브시스템에 등록한 월드 목록.
		 */
		std::vector<std::unique_ptr<World>> worlds;

		/**
		 * @brief 현재 실행 중인 월드.
		 */
		World* currentWorld = nullptr;

		/**
		 * @brief 퇴장 이벤트 시 다음 월드로 넘길 지속 엔티티의 존재 여부.
		 */
		bool isTransferringPersistentEntities = false;

		/**
		 * @brief 다음 프레임 시작에 처리할 월드 교체 요청.
		 * @note 값이 없으면 요청이 없으며, 값이 널이면 현재 월드에서 퇴장합니다.
		 */
		std::optional<World*> pendingWorldChange;

		/**
		 * @brief 월드 진입 시작 이벤트.
		 */
		Delegate<const World*> onWorldEntered;

		/**
		 * @brief 월드 진입 완료 이벤트.
		 */
		Delegate<const World*> onWorldEnterCompleted;

		/**
		 * @brief 월드 퇴장 시작 이벤트.
		 */
		Delegate<const World*> onWorldExited;

		/**
		 * @brief 월드 퇴장 완료 이벤트.
		 */
		Delegate<const World*> onWorldExitCompleted;
	};

	inline WorldSubsystem::WorldSubsystem() noexcept
		: AppSubsystem(20)
		, worlds()
	{
	}

	inline bool WorldSubsystem::IsTransferringPersistentEntities() const noexcept
	{
		return isTransferringPersistentEntities;
	}

	template <std::derived_from<World> TWorld>
	TWorld* WorldSubsystem::FindWorldByType() noexcept
	{
		for (const std::unique_ptr<World>& world : worlds)
		{
			if (TWorld* match = dynamic_cast<TWorld*>(world.get()))
			{
				return match;
			}
		}

		return nullptr;
	}

	inline Delegate<const World*>& WorldSubsystem::OnWorldEntered() noexcept
	{
		return onWorldEntered;
	}

	inline Delegate<const World*>& WorldSubsystem::OnWorldEnterCompleted() noexcept
	{
		return onWorldEnterCompleted;
	}

	inline Delegate<const World*>& WorldSubsystem::OnWorldExited() noexcept
	{
		return onWorldExited;
	}

	inline Delegate<const World*>& WorldSubsystem::OnWorldExitCompleted() noexcept
	{
		return onWorldExitCompleted;
	}

	inline World* WorldSubsystem::GetCurrentWorld() noexcept
	{
		return currentWorld;
	}

	inline const World* WorldSubsystem::GetCurrentWorld() const noexcept
	{
		return currentWorld;
	}
}
