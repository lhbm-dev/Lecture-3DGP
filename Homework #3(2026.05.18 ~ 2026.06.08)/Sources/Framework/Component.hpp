/**
 * @file
 * @brief 게임 오브젝트에 부착되는 `Component` 기반 클래스를 선언합니다.
 */

#pragma once

namespace TUK
{
	class Collider;
	class GameObject;

	/**
	 * @class Component
	 * @brief 객체에 부착할 동작과 생명주기 인터페이스를 제공합니다.
	 */
	class Component
	{
		friend class GameObject;

	public:
		Component() noexcept = default;
		virtual ~Component() noexcept = default;

		/**
		 * @brief 소유 게임 오브젝트 포인터를 반환합니다.
		 * @return 소유 게임 오브젝트 포인터
		 * @retval nullptr 소유 게임 오브젝트가 연결되어 있지 않은 경우
		 */
		[[nodiscard]] GameObject* GetOwner() const noexcept;

		/**
		 * @brief 소유 게임 오브젝트를 설정합니다.
		 * @param[in,out] newOwner 해당 컴포넌트를 소유할 게임 오브젝트 포인터
		 */
		void SetOwner(GameObject* newOwner) noexcept;

		/**
		 * @brief 시작 콜백이 이미 실행되었는지 확인합니다.
		 * @return 해당 컴포넌트의 시작 처리 호출 여부
		 */
		[[nodiscard]] bool IsStarted() const noexcept;

		/**
		 * @brief 소유 객체와 자신 모두 활성 상태인지 확인합니다.
		 * @return 컴포넌트와 소유 게임 오브젝트의 모두 활성화 여부
		 */
		[[nodiscard]] bool IsActive() const noexcept;

		/**
		 * @brief 해당 컴포넌트 자체의 활성화 여부를 확인합니다.
		 * @return 해당 컴포넌트의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const noexcept;

		/**
		 * @brief 해당 컴포넌트의 활성화 상태를 설정합니다.
		 * @param[in] newIsEnabled 활성화하려면 참, 비활성화하려면 거짓
		 */
		void SetEnabled(bool newIsEnabled);

		/**
		 * @brief 제거 요청되지 않은 상태에서 초기 준비 콜백(`OnAwake`)을 호출합니다.
		 */
		void Awake();

		/**
		 * @brief 제거 요청되지 않은 상태에서 활성화 콜백(`OnEnable`)을 호출합니다.
		 */
		void Enable();

		/**
		 * @brief 소유 객체가 있고 제거되지 않은 컴포넌트에만 시작 콜백(`OnStart`)을 실행합니다.
		 */
		void Start();

		/**
		 * @brief 활성 상태일 때 일반 프레임 갱신 콜백(`OnUpdate`)을 호출합니다.
		 */
		void Update();

		/**
		 * @brief 활성 상태일 때 고정 시간 간격 갱신 콜백(`OnFixedUpdate`)을 호출합니다.
		 */
		void FixedUpdate();

		/**
		 * @brief 활성 상태일 때 후속 프레임 갱신 콜백(`OnLateUpdate`)을 호출합니다.
		 */
		void LateUpdate();

		/**
		 * @brief 활성 상태일 때 렌더링 전·본·후처리 콜백을 순서대로 호출합니다.
		 */
		void Render();

		/**
		 * @brief 제거 요청되지 않은 상태에서 비활성화 콜백(`OnDisable`)을 호출합니다.
		 */
		void Disable();

		/**
		 * @brief 해당 컴포넌트에 제거를 요청하고 제거 콜백(`OnDestroy`)을 호출합니다.
		 */
		void Destroy();

		/**
		 * @brief 다른 충돌체와 처음 겹치기 시작할 때 충돌 진입 콜백을 전달합니다.
		 * @param[in,out] other 충돌한 상대 충돌체 포인터
		 */
		void CollisionEnter(Collider* other);

		/**
		 * @brief 다른 충돌체와 겹친 상태가 유지되는 동안 충돌 유지 콜백을 전달합니다.
		 * @param[in,out] other 충돌 중인 상대 충돌체 포인터
		 */
		void CollisionStay(Collider* other);

		/**
		 * @brief 다른 충돌체와의 겹침이 끝났을 때 충돌 이탈 콜백을 전달합니다.
		 * @param[in,out] other 분리가 일어난 상대 충돌체 포인터
		 */
		void CollisionExit(Collider* other);

	protected:
		/**
		 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
		 */
		virtual void OnAwake();

		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		virtual void OnEnable();

		/**
		 * @brief 해당 컴포넌트의 첫 일반 갱신 직전에 호출됩니다.
		 */
		virtual void OnStart();

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate();

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 */
		virtual void OnFixedUpdate();

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 */
		virtual void OnLateUpdate();

		/**
		 * @brief 해당 렌더링 단계가 시작되기 직전에 호출됩니다.
		 */
		virtual void OnPreRender();

		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 */
		virtual void OnRender();

		/**
		 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
		 */
		virtual void OnPostRender();

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		virtual void OnDisable();

		/**
		 * @brief 해당 컴포넌트를 제거할 때 호출됩니다.
		 */
		virtual void OnDestroy();

		/**
		 * @brief 다른 충돌체와 처음 충돌하기 시작할 때 호출됩니다.
		 * @param[in,out] other 충돌한 상대 충돌체 포인터
		 */
		virtual void OnCollisionEnter(Collider* other);

		/**
		 * @brief 다른 충돌체와 충돌 상태가 유지되는 동안 매 물리 단계마다 호출됩니다.
		 * @param[in,out] other 충돌 중인 상대 충돌체 포인터
		 */
		virtual void OnCollisionStay(Collider* other);

		/**
		 * @brief 다른 충돌체와의 충돌이 종료될 때 호출됩니다.
		 * @param[in,out] other 분리가 일어난 상대 충돌체 포인터
		 */
		virtual void OnCollisionExit(Collider* other);

	private:
		Component(const Component&) = delete;
		Component& operator=(const Component&) = delete;

		Component(Component&&) = delete;
		Component& operator=(Component&&) = delete;

		/**
		 * @brief 해당 컴포넌트를 소유하는 객체를 가리키는 포인터.
		 */
		GameObject* owner{ nullptr };

		/**
		 * @brief 시작 처리가 실행되었는지 여부.
		 */
		bool isStarted{ false };

		/**
		 * @brief 활성화 여부.
		 */
		bool isEnabled{ true };

		/**
		 * @brief 객체에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed{ false };
	};

	inline void Component::OnAwake()
	{
	}

	inline void Component::OnEnable()
	{
	}

	inline void Component::OnStart()
	{
	}

	inline void Component::OnUpdate()
	{
	}

	inline void Component::OnFixedUpdate()
	{
	}

	inline void Component::OnLateUpdate()
	{
	}

	inline void Component::OnPreRender()
	{
	}

	inline void Component::OnRender()
	{
	}

	inline void Component::OnPostRender()
	{
	}

	inline void Component::OnDisable()
	{
	}

	inline void Component::OnDestroy()
	{
	}

	inline void Component::OnCollisionEnter(Collider* other)
	{
	}

	inline void Component::OnCollisionStay(Collider* other)
	{
	}

	inline void Component::OnCollisionExit(Collider* other)
	{
	}
}
