/**
 * @file
 * @brief 액터 컴포넌트의 생명주기와 렌더링·충돌 콜백 인터페이스를 선언합니다.
 */

#pragma once

#include <concepts>
#include <string_view>
#include <vector>

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	class Collider;
	struct Collision;
	class SystemContext;

	class Actor;
	class Transform;
	class WorldBase;

	/**
	 * @class ComponentBase
	 * @brief 액터에 부착되는 동작의 생명주기와 렌더링·충돌 콜백 인터페이스를 제공합니다.
	 */
	class ComponentBase
	{
	public:
		explicit ComponentBase(Actor* actor) noexcept;
		virtual ~ComponentBase() noexcept = default;

		ComponentBase(const ComponentBase&) = delete;
		ComponentBase& operator=(const ComponentBase&) = delete;

		ComponentBase(ComponentBase&&) noexcept = default;
		ComponentBase& operator=(ComponentBase&&) noexcept = default;

		/**
		 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
		 */
		virtual void OnAwake(SystemContext&);

		/**
		 * @brief 해당 컴포넌트의 첫 갱신 직전에 호출됩니다.
		 */
		virtual void OnStart(SystemContext&);

		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		virtual void OnEnable(SystemContext&);

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		virtual void OnDisable(SystemContext&);

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 */
		virtual void OnFixedUpdate(SystemContext&);

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate(SystemContext&);

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 */
		virtual void OnLateUpdate(SystemContext&);

		/**
		 * @brief 해당 렌더링 단계가 시작되기 직전에 호출됩니다.
		 */
		virtual void OnPreRender(SystemContext&);

		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 */
		virtual void OnRender(SystemContext&);

		/**
		 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
		 */
		virtual void OnPostRender(SystemContext&);
#ifdef _DEBUG
		/**
		 * @brief 디버그 구성에서 시각적 점검용 표시를 그릴 때 호출됩니다.
		 */
		virtual void OnDrawGizmos(SystemContext&);
#endif

		/**
		 * @brief 해당 컴포넌트를 제거할 때 호출됩니다.
		 */
		virtual void OnDestroy(SystemContext&);

		/**
		 * @brief 트리거 콜라이더와의 겹침이 시작될 때 호출됩니다.
		 * @param[in] other 접촉한 상대 콜라이더
		 */
		virtual void OnTriggerEnter(Collider* other);

		/**
		 * @brief 트리거 콜라이더와의 겹침이 유지되는 고정 스텝마다 호출됩니다.
		 * @param[in] other 접촉 중인 상대 콜라이더
		 */
		virtual void OnTriggerStay(Collider* other);

		/**
		 * @brief 트리거 콜라이더와의 겹침이 끝날 때 호출됩니다.
		 * @param[in] other 접촉이 끝난 상대 콜라이더
		 */
		virtual void OnTriggerExit(Collider* other);

		/**
		 * @brief 비트리거 콜라이더와의 충돌이 시작될 때 호출됩니다.
		 * @param[in] collision 충돌 대상 정보
		 */
		virtual void OnCollisionEnter(const Collision& collision);

		/**
		 * @brief 비트리거 콜라이더와의 충돌이 유지되는 고정 스텝마다 호출됩니다.
		 * @param[in] collision 충돌 대상 정보
		 */
		virtual void OnCollisionStay(const Collision& collision);

		/**
		 * @brief 비트리거 콜라이더와의 충돌이 끝날 때 호출됩니다.
		 * @param[in] collision 충돌이 끝난 대상 정보
		 */
		virtual void OnCollisionExit(const Collision& collision);

		/**
		 * @brief 해당 컴포넌트를 소유하는 액터를 반환합니다.
		 * @return 해당 컴포넌트를 소유하는 액터 포인터
		 */
		[[nodiscard]] const Actor* GetOwner() const noexcept;

		/**
		 * @brief 해당 컴포넌트를 소유하는 액터를 반환합니다.
		 * @return 해당 컴포넌트를 소유하는 액터 포인터
		 */
		[[nodiscard]] Actor* GetOwner() noexcept;

		/**
		 * @brief 소유 액터의 변환 컴포넌트를 반환합니다.
		 * @return 소유 액터의 Transform 포인터
		 */
		[[nodiscard]] const Transform* GetTransform() const noexcept;

		/**
		 * @brief 소유 액터의 변환 컴포넌트를 반환합니다.
		 * @return 소유 액터의 Transform 포인터
		 */
		[[nodiscard]] Transform* GetTransform() noexcept;

		/**
		 * @brief 소유 액터가 소속된 월드를 반환합니다.
		 * @return 소유 액터가 속한 월드 포인터
		 */
		[[nodiscard]] const WorldBase* GetWorld() const noexcept;

		/**
		 * @brief 소유 액터가 소속된 월드를 반환합니다.
		 * @return 소유 액터가 속한 월드 포인터
		 */
		[[nodiscard]] WorldBase* GetWorld() noexcept;

		/**
		 * @brief 소유 액터의 태그가 지정한 문자열과 일치하는지 확인합니다.
		 * @param[in] value 비교할 태그 문자열
		 * @return 태그 일치 여부
		 */
		[[nodiscard]] bool CompareTag(std::string_view value) const noexcept;

		/**
		 * @brief 소유 액터의 물리 레이어 번호를 반환합니다.
		 * @return 물리 레이어 번호(0~31)
		 */
		[[nodiscard]] U8 GetLayer() const noexcept;

		/**
		 * @brief 소유 액터에 지정한 타입의 컴포넌트를 추가합니다.
		 * @tparam TComponent 추가할 컴포넌트 타입
		 * @return 추가된 컴포넌트 포인터
		 */
		template <std::derived_from<ComponentBase> TComponent>
		TComponent* AddComponent();

		/**
		 * @brief 소유 액터에서 지정한 타입의 컴포넌트를 조회합니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @return 찾은 컴포넌트 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] TComponent* GetComponent() noexcept;

		/**
		 * @brief 소유 액터에서 지정한 타입의 컴포넌트를 조회합니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @return 찾은 컴포넌트 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] const TComponent* GetComponent() const noexcept;

		/**
		 * @brief 소유 액터에서 지정한 타입의 컴포넌트를 조회해 출력 포인터에 저장합니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[out] outComponent 찾은 컴포넌트 포인터 (없으면 `nullptr`)
		 * @return 컴포넌트를 찾았는지 여부
		 */
		template <std::derived_from<ComponentBase> TComponent>
		bool TryGetComponent(TComponent*& outComponent) noexcept;

		/**
		 * @brief 소유 액터에서 지정한 타입의 컴포넌트를 조회해 출력 포인터에 저장합니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[out] outComponent 찾은 컴포넌트 포인터 (없으면 `nullptr`)
		 * @return 컴포넌트를 찾았는지 여부
		 */
		template <std::derived_from<ComponentBase> TComponent>
		bool TryGetComponent(const TComponent*& outComponent) const noexcept;

		/**
		 * @brief 소유 액터에 지정한 타입의 컴포넌트가 있는지 확인합니다.
		 * @tparam TComponent 확인할 컴포넌트 타입
		 * @return 컴포넌트 보유 여부
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] bool HasComponent() const noexcept;

		/**
		 * @brief 소유 액터와 자식 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터
		 * @retval nullptr 지정한 범위에서 일치하는 컴포넌트를 찾지 못한 경우
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] TComponent* GetComponentInChildren(bool includeInactive = false) noexcept;

		/**
		 * @brief 소유 액터와 자식 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터
		 * @retval nullptr 지정한 범위에서 일치하는 컴포넌트를 찾지 못한 경우
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] const TComponent* GetComponentInChildren(bool includeInactive = false) const noexcept;

		/**
		 * @brief 소유 액터와 자식 계층에서 지정한 타입의 모든 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터 목록
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] std::vector<TComponent*> GetComponentsInChildren(bool includeInactive = false);

		/**
		 * @brief 소유 액터와 자식 계층에서 지정한 타입의 모든 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터 목록
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] std::vector<const TComponent*> GetComponentsInChildren(bool includeInactive = false) const;

		/**
		 * @brief 소유 액터와 부모 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터
		 * @retval nullptr 지정한 범위에서 일치하는 컴포넌트를 찾지 못한 경우
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] TComponent* GetComponentInParent(bool includeInactive = false) noexcept;

		/**
		 * @brief 소유 액터와 부모 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터
		 * @retval nullptr 지정한 범위에서 일치하는 컴포넌트를 찾지 못한 경우
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] const TComponent* GetComponentInParent(bool includeInactive = false) const noexcept;

		/**
		 * @brief 해당 컴포넌트의 시작 콜백이 이미 호출되었는지 확인합니다.
		 * @return 시작 처리 호출 완료 여부
		 */
		[[nodiscard]] bool IsStarted() const noexcept;

		/**
		 * @brief 해당 컴포넌트의 시작 콜백 호출 완료 상태를 설정합니다.
		 * @param[in] value 시작 처리 완료로 표시하려면 참, 미완료로 표시하려면 거짓
		 */
		void SetStarted(bool value) noexcept;

		/**
		 * @brief 해당 컴포넌트의 활성화 상태를 확인합니다.
		 * @return 해당 컴포넌트의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 컴포넌트의 활성 상태를 변경하고 대응 콜백을 호출합니다.
		 * @param[in] value 컴포넌트를 활성화하려면 참, 비활성화하려면 거짓
		 */
		void SetEnabled(bool value) noexcept;

		/**
		 * @brief 해당 컴포넌트에 제거가 요청되었는지 확인합니다.
		 * @return 해당 컴포넌트의 파괴 요청 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief 해당 컴포넌트에 제거 요청을 표시합니다.
		 * @note 기본 변환은 소유 액터의 수명과 함께 관리합니다.
		 */
		void Destroy() noexcept;

	protected:
		/**
		 * @brief 소속 월드의 시스템 실행 컨텍스트를 반환합니다.
		 * @return 소속 월드의 시스템 실행 컨텍스트 참조
		 */
		[[nodiscard]] SystemContext& GetSystemContext() const noexcept;

	private:
		/**
		 * @brief 해당 컴포넌트를 소유하는 액터.
		 */
		Actor* owner = nullptr;

		/**
		 * @brief 시작 처리가 실행되었는지 여부.
		 */
		bool isStarted = false;

		/**
		 * @brief 해당 컴포넌트의 활성화 여부.
		 */
		bool isEnabled = true;

		/**
		 * @brief 해당 컴포넌트에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed = false;
	};

	inline ComponentBase::ComponentBase(Actor* actor) noexcept
		: owner(actor)
	{
		ASSERT_FMT(actor, "컴포넌트 소유자가 nullptr입니다.");
	}

	inline void ComponentBase::OnAwake(SystemContext&)
	{
	}

	inline void ComponentBase::OnStart(SystemContext&)
	{
	}

	inline void ComponentBase::OnEnable(SystemContext&)
	{
	}

	inline void ComponentBase::OnDisable(SystemContext&)
	{
	}

	inline void ComponentBase::OnFixedUpdate(SystemContext&)
	{
	}

	inline void ComponentBase::OnUpdate(SystemContext&)
	{
	}

	inline void ComponentBase::OnLateUpdate(SystemContext&)
	{
	}

	inline void ComponentBase::OnPreRender(SystemContext&)
	{
	}

	inline void ComponentBase::OnRender(SystemContext&)
	{
	}

	inline void ComponentBase::OnPostRender(SystemContext&)
	{
	}

#ifdef _DEBUG
	inline void ComponentBase::OnDrawGizmos(SystemContext&)
	{
	}
#endif

	inline void ComponentBase::OnDestroy(SystemContext&)
	{
	}

	inline void ComponentBase::OnTriggerEnter(Collider*)
	{
	}

	inline void ComponentBase::OnTriggerStay(Collider*)
	{
	}

	inline void ComponentBase::OnTriggerExit(Collider*)
	{
	}

	inline void ComponentBase::OnCollisionEnter(const Collision&)
	{
	}

	inline void ComponentBase::OnCollisionStay(const Collision&)
	{
	}

	inline void ComponentBase::OnCollisionExit(const Collision&)
	{
	}

	inline const Actor* ComponentBase::GetOwner() const noexcept
	{
		ASSERT_FMT(owner, "컴포넌트 소유자가 nullptr입니다.");

		return owner;
	}

	inline Actor* ComponentBase::GetOwner() noexcept
	{
		ASSERT_FMT(owner, "컴포넌트 소유자가 nullptr입니다.");

		return owner;
	}

	inline bool ComponentBase::IsStarted() const noexcept
	{
		return isStarted;
	}

	inline void ComponentBase::SetStarted(bool value) noexcept
	{
		isStarted = value;
	}

	inline bool ComponentBase::IsEnabled() const noexcept
	{
		return isEnabled;
	}

	inline void ComponentBase::SetEnabled(bool value) noexcept
	{
		if (isDestroyed || isEnabled == value)
		{
			return;
		}

		isEnabled = value;
		if (isEnabled)
		{
			OnEnable(GetSystemContext());
		}
		else
		{
			OnDisable(GetSystemContext());
		}
	}

	inline bool ComponentBase::IsDestroyed() const noexcept
	{
		return isDestroyed;
	}
}
