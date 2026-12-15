/**
 * @file
 * @brief 객체에 부착되는 컴포넌트 기반 클래스와 생명주기 인터페이스를 선언합니다.
 */

#pragma once

namespace TUK
{
	class Object;
	class Transform;

	/**
	 * @class Component
	 * @brief 객체에 부착할 동작과 생명주기 인터페이스를 제공합니다.
	 */
	class Component
	{
	public:
		virtual ~Component() = default;

		/**
		 * @brief 소유 객체에 연결되어 있는지 확인합니다.
		 * @return 해당 컴포넌트에 소유 객체가 연결되어 있는지 여부
		 */
		[[nodiscard]] bool IsAttached() const;

		/**
		 * @brief 활성 상태에 해당하는지 확인합니다.
		 * @return 해당 컴포넌트의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const;

		/**
		 * @brief 이 객체 또는 구성 요소를 활성화할지 지정합니다.
		 * @param enabled 활성화하려면 true, 비활성화하려면 false
		 */
		void SetEnabled(bool enabled);

		/**
		 * @brief 이 객체에 제거가 요청되었는지 확인합니다.
		 * @return 해당 컴포넌트의 파괴 여부
		 */
		[[nodiscard]] bool IsDestroyed() const;

		/**
		 * @brief 해당 컴포넌트를 제거 대기 상태로 표시합니다.
		 */
		void Destroy();

		/**
		 * @brief 소유자를 반환합니다.
		 * @return 소유자 포인터
		 */
		[[nodiscard]] Object* GetOwner() const;

		/**
		 * @brief 변환을 반환합니다.
		 * @return 변환 포인터
		 */
		[[nodiscard]] Transform* GetTransform() const;

		/**
		 * @brief 지정한 소유 객체에 해당 컴포넌트를 연결하고 부착 콜백을 호출합니다.
		 * @param[in] newOwner 컴포넌트를 소유할 객체
		 */
		void Attach(Object* newOwner);

		/**
		 * @brief 활성화된 컴포넌트의 일반 갱신 단계를 실행합니다.
		 */
		void Update();

		/**
		 * @brief 활성화된 컴포넌트의 렌더링 단계를 실행합니다.
		 */
		void Render();

		/**
		 * @brief 소유 객체와의 연결을 해제하고 분리 콜백을 호출합니다.
		 */
		void Detach();

	protected:
		/**
		 * @brief 소유 객체에 해당 컴포넌트가 연결된 직후 호출됩니다.
		 */
		virtual void OnAttach();

		/**
		 * @brief 소유 객체에서 해당 컴포넌트의 연결을 해제하기 직전에 호출됩니다.
		 */
		virtual void OnDetach();

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate();

		/**
		 * @brief 해당 컴포넌트의 일반 갱신 직후 호출됩니다.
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

	private:
		/**
		 * @brief 활성화 여부.
		 */
		bool isEnabled{ true };

		/**
		 * @brief 객체에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed{ false };

		/**
		 * @brief 해당 컴포넌트를 소유하는 객체를 가리키는 포인터.
		 */
		Object* owner{ nullptr };
	};

	inline void Component::OnAttach()
	{
	}

	inline void Component::OnDetach()
	{
	}

	inline void Component::OnUpdate()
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
}
