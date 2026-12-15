/**
 * @file
 * @brief 게임 객체에 부착되는 컴포넌트 기반 클래스와 생명주기 인터페이스를 선언합니다.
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
		Component() = default;
		virtual ~Component();

		Component(const Component&) = delete;
		Component& operator=(const Component&) = delete;

		Component(Component&&) = delete;
		Component& operator=(Component&&) = delete;

		/**
		 * @brief 소유자를 반환합니다.
		 * @return 소유자 포인터
		 */
		[[nodiscard]] GameObject* GetOwner() const noexcept;

		/**
		 * @brief 소유자를 지정합니다.
		 * @param[in] newOwner 컴포넌트를 소유할 게임 객체
		 */
		void SetOwner(GameObject* newOwner) noexcept;

		/**
		 * @brief 시작됨 상태에 해당하는지 확인합니다.
		 * @return 해당 컴포넌트의 시작 처리 호출 여부
		 */
		[[nodiscard]] bool IsStarted() const noexcept;

		/**
		 * @brief 활성 상태에 해당하는지 확인합니다.
		 * @return 컴포넌트와 소유 객체의 활성화 여부
		 */
		[[nodiscard]] bool IsActive() const noexcept;

		/**
		 * @brief 활성 상태에 해당하는지 확인합니다.
		 * @return 해당 컴포넌트의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const noexcept;

		/**
		 * @brief 이 객체 또는 구성 요소를 활성화할지 지정합니다.
		 * @param newIsEnabled 활성화 여부
		 */
		void SetEnabled(bool newIsEnabled);

		/**
		 * @brief 제거 요청되지 않은 상태에서 초기 준비 콜백(OnAwake)을 호출합니다.
		 */
		void Awake();

		/**
		 * @brief 제거 요청되지 않은 상태에서 활성화 콜백(OnEnable)을 호출합니다.
		 */
		void Enable();

		/**
		 * @brief 첫 프레임 갱신에 앞서 해당 컴포넌트의 시작 콜백을 실행합니다.
		 */
		void Start();

		/**
		 * @brief 활성 상태일 때 일반 프레임 갱신 콜백(OnUpdate)을 호출합니다.
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		void Update(float deltaTime);

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 * @param fixedDeltaTime 고정 갱신 단계의 시간 간격
		 */
		void FixedUpdate(float fixedDeltaTime);

		/**
		 * @brief 일반 갱신 뒤에 필요한 후속 처리를 수행합니다.
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		void LateUpdate(float deltaTime);

		/**
		 * @brief 활성 상태일 때 렌더링 단계 콜백을 순서대로 호출합니다.
		 */
		void Render();

		/**
		 * @brief 제거 요청되지 않은 상태에서 비활성화 콜백(OnDisable)을 호출합니다.
		 */
		void Disable();

		/**
		 * @brief 해당 컴포넌트의 제거를 표시하고 제거 콜백(OnDestroy)을 호출합니다.
		 */
		void Destroy();

		/**
		 * @brief 충돌 시작 시 대응 콜백(OnCollisionEnter)을 전달합니다.
		 * @param[in] other 충돌한 상대 충돌체
		 */
		void CollisionEnter(Collider* other);

		/**
		 * @brief 충돌 유지 중 대응 콜백(OnCollisionStay)을 전달합니다.
		 * @param[in] other 충돌 중인 상대 충돌체
		 */
		void CollisionStay(Collider* other);

		/**
		 * @brief 충돌 종료 시 대응 콜백(OnCollisionExit)을 전달합니다.
		 * @param[in] other 분리가 일어난 상대 충돌체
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
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		virtual void OnUpdate(float deltaTime);

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @param fixedDeltaTime 고정 갱신 단계의 시간 간격
		 */
		virtual void OnFixedUpdate(float fixedDeltaTime);

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		virtual void OnLateUpdate(float deltaTime);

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
		 * @brief 다른 충돌체와 처음 충돌할 때 호출됩니다.
		 * @param[in] other 충돌한 상대 충돌체
		 */
		virtual void OnCollisionEnter(Collider* other);

		/**
		 * @brief 다른 충돌체와 충돌이 유지되는 동안 호출됩니다.
		 * @param[in] other 충돌 중인 상대 충돌체
		 */
		virtual void OnCollisionStay(Collider* other);

		/**
		 * @brief 다른 충돌체와의 충돌이 끝날 때 호출됩니다.
		 * @param[in] other 분리가 일어난 상대 충돌체
		 */
		virtual void OnCollisionExit(Collider* other);

	private:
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

	inline void Component::OnUpdate(float deltaTime)
	{
	}

	inline void Component::OnFixedUpdate(float fixedDeltaTime)
	{
	}

	inline void Component::OnLateUpdate(float deltaTime)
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
