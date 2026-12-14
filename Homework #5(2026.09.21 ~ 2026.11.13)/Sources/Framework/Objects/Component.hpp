/**
 * @file
 * @brief 게임 객체에 부착되는 컴포넌트의 생명주기와 렌더링 콜백 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	class GameObject;
	class GPUCommandBuffer;

	/**
	 * @class Component
	 * @brief 게임 객체에 부착되는 동작의 생명주기와 렌더링 콜백을 제공합니다.
	 */
	class Component
	{
	public:
		/**
		 * @brief 지정한 소유자를 연결해 컴포넌트를 생성합니다.
		 * @param[in,out] owner 해당 컴포넌트를 소유할 게임 객체
		 */
		explicit Component(GameObject* owner) noexcept;
		virtual ~Component() noexcept = default;

		Component(const Component&) = delete;
		Component& operator=(const Component&) = delete;

		Component(Component&&) noexcept = default;
		Component& operator=(Component&&) noexcept = default;

		/**
		 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
		 */
		virtual void OnAwake();

		/**
		 * @brief 해당 컴포넌트의 첫 갱신 직전에 호출됩니다.
		 */
		virtual void OnStart();

		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		virtual void OnEnable();

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		virtual void OnDisable();

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 */
		virtual void OnFixedUpdate();

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate();

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 */
		virtual void OnLateUpdate();

		/**
		 * @brief 해당 렌더링 단계가 시작되기 직전에 호출됩니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		virtual void OnPreRender(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		virtual void OnRender(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		virtual void OnPostRender(GPUCommandBuffer& commandBuffer);
#ifdef _DEBUG
		/**
		 * @brief 디버그 구성에서 시각적 점검용 표시를 그릴 때 호출됩니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		virtual void OnDrawGizmos(GPUCommandBuffer& commandBuffer);
#endif

		/**
		 * @brief 해당 컴포넌트를 제거할 때 호출됩니다.
		 */
		virtual void OnDestroy();

		/**
		 * @brief 해당 컴포넌트를 소유하는 게임 객체를 반환합니다.
		 * @return 소유 게임 객체 포인터
		 */
		[[nodiscard]] const GameObject* GetOwner() const noexcept;

		/**
		 * @brief 해당 컴포넌트를 소유하는 게임 객체를 반환합니다.
		 * @return 소유 게임 객체 포인터
		 */
		[[nodiscard]] GameObject* GetOwner() noexcept;

		/**
		 * @brief 해당 컴포넌트의 시작 처리가 실행되었는지 확인합니다.
		 * @return 시작 처리 실행 여부
		 */
		[[nodiscard]] bool IsStarted() const noexcept;

		/**
		 * @brief 해당 컴포넌트의 시작 처리 실행 여부를 설정합니다.
		 * @param[in] value 설정할 시작 처리 실행 여부
		 */
		void SetStarted(bool value) noexcept;

		/**
		 * @brief 해당 컴포넌트가 활성화되어 있는지 확인합니다.
		 * @return 해당 컴포넌트의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const noexcept;

		/**
		 * @brief 해당 컴포넌트의 활성화 여부를 설정합니다.
		 * @param[in] value 설정할 활성화 여부
		 */
		void SetEnabled(bool value) noexcept;

		/**
		 * @brief 해당 컴포넌트에 제거가 요청되었는지 확인합니다.
		 * @return 해당 컴포넌트의 제거 요청 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief 해당 컴포넌트의 제거를 요청합니다.
		 */
		void Destroy() noexcept;

	private:
		/**
		 * @brief 해당 컴포넌트를 소유하는 객체를 가리키는 포인터.
		 */
		GameObject* owner = nullptr;

		/**
		 * @brief 시작 처리가 실행되었는지 여부.
		 */
		bool isStarted = false;

		/**
		 * @brief 활성화 여부.
		 */
		bool isEnabled = true;

		/**
		 * @brief 객체에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed = false;
	};

	inline Component::Component(GameObject* owner) noexcept
		: owner(owner)
	{
		ASSERT_FMT(owner, "컴포넌트 소유자가 nullptr입니다.");
	}

	inline void Component::OnAwake()
	{
	}

	inline void Component::OnStart()
	{
	}

	inline void Component::OnEnable()
	{
	}

	inline void Component::OnDisable()
	{
	}

	inline void Component::OnFixedUpdate()
	{
	}

	inline void Component::OnUpdate()
	{
	}

	inline void Component::OnLateUpdate()
	{
	}

	inline void Component::OnPreRender(GPUCommandBuffer&)
	{
	}

	inline void Component::OnRender(GPUCommandBuffer&)
	{
	}

	inline void Component::OnPostRender(GPUCommandBuffer&)
	{
	}

#ifdef _DEBUG
	inline void Component::OnDrawGizmos(GPUCommandBuffer&)
	{
	}
#endif

	inline void Component::OnDestroy()
	{
	}

	inline const GameObject* Component::GetOwner() const noexcept
	{
		return owner;
	}

	inline GameObject* Component::GetOwner() noexcept
	{
		return owner;
	}

	inline bool Component::IsStarted() const noexcept
	{
		return isStarted;
	}

	inline void Component::SetStarted(bool value) noexcept
	{
		isStarted = value;
	}

	inline bool Component::IsEnabled() const noexcept
	{
		return isEnabled;
	}

	inline void Component::SetEnabled(bool value) noexcept
	{
		if (isDestroyed || isEnabled == value)
		{
			return;
		}

		isEnabled = value;
		if (isEnabled)
		{
			OnEnable();
		}
		else
		{
			OnDisable();
		}
	}

	inline bool Component::IsDestroyed() const noexcept
	{
		return isDestroyed;
	}

	inline void Component::Destroy() noexcept
	{
		isDestroyed = true;
	}
}
