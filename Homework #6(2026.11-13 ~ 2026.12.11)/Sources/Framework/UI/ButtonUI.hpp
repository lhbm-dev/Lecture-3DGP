/**
 * @file
 * @brief 화면 위치를 검사해 버튼의 진입·이탈·클릭 상태와 이벤트를 선언합니다.
 */

#pragma once

#include "../Actors/ComponentBase.hpp"

#include "../Core/Delegate.hpp"

namespace TUK
{
#ifdef _DEBUG
	class MaterialAsset;
#endif

	/**
	 * @class ButtonUI
	 * @brief 화면 위치를 검사해 버튼의 진입·이탈·클릭 상태와 이벤트를 제공합니다.
	 */
	class ButtonUI final : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		void OnUpdate(SystemContext&) override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable(SystemContext&) override;
#ifdef _DEBUG
		/**
		 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
		 */
		void OnPostRender(SystemContext&) override;

		/**
		 * @brief 버튼 영역 디버그 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 디버그 렌더링용 머티리얼 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const MaterialAsset* GetDebugMaterial() const noexcept;

		/**
		 * @brief 버튼 영역 디버그 렌더링에 사용할 머티리얼을 설정합니다.
		 * @param[in] value 새로 설정할 디버그 렌더링용 머티리얼
		 */
		void SetDebugMaterial(const MaterialAsset* value) noexcept;
#endif

		/**
		 * @brief 마우스 포인터가 해당 버튼을 가리키고 있는지 확인합니다.
		 * @return 마우스가 해당 버튼 위에 있는지 여부
		 */
		[[nodiscard]] bool IsHovered() const noexcept;

		/**
		 * @brief 해당 버튼의 누름 상태를 확인합니다.
		 * @return 해당 버튼의 눌림 여부
		 */
		[[nodiscard]] bool IsPressed() const noexcept;

		/**
		 * @brief 마우스 포인터가 버튼 영역에 들어올 때의 이벤트를 반환합니다.
		 * @return 버튼 영역에 포인터가 들어오는 동작을 구독할 이벤트
		 */
		[[nodiscard]] Delegate<>& OnEnter() noexcept;

		/**
		 * @brief 마우스 포인터가 버튼 영역을 벗어날 때의 이벤트를 반환합니다.
		 * @return 포인터가 버튼 영역을 벗어나는 동작을 구독할 이벤트
		 */
		[[nodiscard]] Delegate<>& OnExit() noexcept;

		/**
		 * @brief 해당 버튼을 누르기 시작할 때의 이벤트를 반환합니다.
		 * @return 해당 버튼을 누르는 동작을 구독할 이벤트
		 */
		[[nodiscard]] Delegate<>& OnDown() noexcept;

		/**
		 * @brief 해당 버튼의 누름이 해제될 때의 이벤트를 반환합니다.
		 * @return 해당 버튼의 누름 해제를 구독할 이벤트
		 */
		[[nodiscard]] Delegate<>& OnUp() noexcept;

		/**
		 * @brief 해당 버튼의 클릭이 성립할 때의 이벤트를 반환합니다.
		 * @return 해당 버튼의 클릭을 구독할 이벤트
		 */
		[[nodiscard]] Delegate<>& OnClick() noexcept;

	private:
		/**
		 * @brief 마우스 포인터가 버튼 영역에 들어올 때 발행하는 이벤트.
		 */
		Delegate<> onEnter{};

		/**
		 * @brief 포인터가 영역을 벗어나거나 버튼이 비활성화되는 등 호버가 끝날 때 발행하는 이벤트.
		 */
		Delegate<> onExit{};

		/**
		 * @brief 해당 버튼을 누르기 시작할 때 알리는 이벤트.
		 */
		Delegate<> onDown{};

		/**
		 * @brief 해당 버튼의 누름이 해제될 때 알리는 이벤트.
		 */
		Delegate<> onUp{};

		/**
		 * @brief 버튼 안에서 누른 마우스 왼쪽 버튼을 영역 안에서 뗄 때 발행하는 이벤트.
		 */
		Delegate<> onClick{};

		/**
		 * @brief 마우스 포인터가 해당 버튼을 가리키는 상태인지 여부.
		 */
		bool isHovered = false;

		/**
		 * @brief 해당 버튼에서 시작한 누름이 유지되고 있는지 여부.
		 */
		bool isPressed = false;
#ifdef _DEBUG
		/**
		 * @brief 버튼 영역 디버그 렌더링에 사용하는 머티리얼.
		 */
		const MaterialAsset* debugMaterial = nullptr;
#endif
	};

#ifdef _DEBUG
	inline const MaterialAsset* ButtonUI::GetDebugMaterial() const noexcept
	{
		return debugMaterial;
	}

	inline void ButtonUI::SetDebugMaterial(const MaterialAsset* value) noexcept
	{
		debugMaterial = value;
	}
#endif

	inline bool ButtonUI::IsHovered() const noexcept
	{
		return isHovered;
	}

	inline bool ButtonUI::IsPressed() const noexcept
	{
		return isPressed;
	}

	inline Delegate<>& ButtonUI::OnEnter() noexcept
	{
		return onEnter;
	}

	inline Delegate<>& ButtonUI::OnExit() noexcept
	{
		return onExit;
	}

	inline Delegate<>& ButtonUI::OnDown() noexcept
	{
		return onDown;
	}

	inline Delegate<>& ButtonUI::OnUp() noexcept
	{
		return onUp;
	}

	inline Delegate<>& ButtonUI::OnClick() noexcept
	{
		return onClick;
	}
}
