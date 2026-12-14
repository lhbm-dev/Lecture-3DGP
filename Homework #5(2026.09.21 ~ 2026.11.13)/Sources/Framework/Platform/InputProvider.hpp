/**
 * @file
 * @brief 키보드와 마우스 입력 상태를 조회하는 추상 제공자 인터페이스를 선언합니다.
 */

#pragma once

#include <bitset>

#include "../Core/Common.hpp"

#include "../Math/Vector2D.hpp"

#include "InputStates.hpp"

namespace TUK
{
	/**
	 * @class InputProvider
	 * @brief 키와 마우스의 현재 프레임 상태 및 이전 상태를 제공합니다.
	 */
	class InputProvider
	{
	public:
		InputProvider() noexcept = default;
		virtual ~InputProvider() noexcept = default;

		InputProvider(const InputProvider&) = delete;
		InputProvider& operator=(const InputProvider&) = delete;

		InputProvider(InputProvider&&) noexcept = default;
		InputProvider& operator=(InputProvider&&) noexcept = default;

		/**
		 * @brief 모든 키·마우스 상태와 누적 변화량을 초기 상태로 되돌립니다.
		 */
		void Reset() noexcept;

		/**
		 * @brief 이번 입력을 이전 상태로 옮기고 다음 갱신에 쓸 마우스 상태와 변화량을 초기화합니다.
		 */
		void Update() noexcept;

		/**
		 * @brief 현재 키와 버튼 상태를 이전 상태로 맞춰 누름·뗌 에지 판정을 초기화합니다.
		 */
		void SynchronizeHistory() noexcept;

		/**
		 * @brief 지정한 키의 현재 눌림 상태를 기록합니다.
		 * @param[in] key 상태를 갱신할 키
		 * @param[in] isDown 눌림 상태이면 참, 떼어진 상태이면 거짓
		 */
		void SetKey(KeyCode key, bool isDown) noexcept;

		/**
		 * @brief 지정한 마우스 버튼의 현재 눌림 상태를 기록합니다.
		 * @param[in] button 상태를 갱신할 마우스 버튼
		 * @param[in] isDown 눌림 상태이면 참, 떼어진 상태이면 거짓
		 */
		void SetMouseButton(ButtonCode button, bool isDown) noexcept;

		/**
		 * @brief 지정한 비트값으로 현재 눌린 마우스 버튼을 기록합니다.
		 * @param[in] buttons 현재 눌린 마우스 버튼을 나타내는 비트값
		 */
		void SetMouseButtons(U32 buttons) noexcept;

		/**
		 * @brief 지정한 좌표를 현재 마우스 위치로 기록합니다.
		 * @param[in] position 기록할 마우스의 현재 위치
		 */
		void SetMousePosition(const Vector2D<I32>& position) noexcept;

		/**
		 * @brief 지정한 이동량을 이번 갱신에서 집계한 마우스 이동량에 더합니다.
		 * @param[in] positionDelta 기존 마우스 이동량에 더할 위치 변화량
		 */
		void AddMousePositionDelta(const Vector2D<I32>& positionDelta) noexcept;

		/**
		 * @brief 지정한 변화량을 이번 갱신에서 집계한 마우스 휠 변화량에 더합니다.
		 * @param[in] wheelDelta 기존 마우스 휠 변화량에 더할 값
		 */
		void AddMouseWheelDelta(const Vector2D<I32>& wheelDelta) noexcept;

		/**
		 * @brief 이번 갱신에서 해당 키를 처음 눌렀는지 확인합니다.
		 * @param[in] key 눌림 시작을 확인할 키
		 * @return 이번 갱신에서 해당 입력이 눌렸는지 여부
		 */
		[[nodiscard]] bool IsKeyPressed(KeyCode key) const noexcept;

		/**
		 * @brief 해당 키를 누르고 있는지 확인합니다.
		 * @param[in] key 현재 눌림을 확인할 키
		 * @return 지정한 키의 현재 눌림 여부
		 */
		[[nodiscard]] bool IsKeyHeld(KeyCode key) const noexcept;

		/**
		 * @brief 이번 갱신에서 해당 키를 뗐는지 확인합니다.
		 * @param[in] key 떼어진 시점을 확인할 키
		 * @return 이번 갱신에서 해당 입력이 해제되었는지 여부
		 */
		[[nodiscard]] bool IsKeyReleased(KeyCode key) const noexcept;

		/**
		 * @brief 이번 갱신에서 마우스 버튼 상태가 기록됐는지 확인합니다.
		 * @return 이번 갱신의 마우스 버튼 상태 기록 여부
		 */
		[[nodiscard]] bool HasMouseButtonState() const noexcept;

		/**
		 * @brief 지정한 마우스 버튼을 이번 갱신에서 처음 눌렀는지 확인합니다.
		 * @param[in] button 눌림 시작을 확인할 마우스 버튼
		 * @return 이번 갱신에서 해당 입력이 눌렸는지 여부
		 */
		[[nodiscard]] bool IsMouseButtonPressed(ButtonCode button) const noexcept;

		/**
		 * @brief 지정한 마우스 버튼을 누르고 있는지 확인합니다.
		 * @param[in] button 현재 눌림을 확인할 마우스 버튼
		 * @return 지정한 마우스 버튼의 현재 눌림 여부
		 */
		[[nodiscard]] bool IsMouseButtonHeld(ButtonCode button) const noexcept;

		/**
		 * @brief 지정한 마우스 버튼을 이번 갱신에서 뗐는지 확인합니다.
		 * @param[in] button 떼어진 시점을 확인할 마우스 버튼
		 * @return 이번 갱신에서 해당 입력이 해제되었는지 여부
		 */
		[[nodiscard]] bool IsMouseButtonReleased(ButtonCode button) const noexcept;

		/**
		 * @brief 이번 갱신에서 마우스 위치가 기록됐는지 확인합니다.
		 * @return 이번 갱신의 마우스 위치 기록 여부
		 */
		[[nodiscard]] bool HasMousePosition() const noexcept;

		/**
		 * @brief 현재 프레임에 기록된 마우스 좌표를 반환합니다.
		 * @return 디스플레이 기준 마우스 좌표(픽셀)
		 */
		[[nodiscard]] Vector2D<I32> GetMousePosition() const noexcept;

		/**
		 * @brief 이번 갱신에서 누적한 마우스 이동량을 반환합니다.
		 * @return 이번 갱신에서 누적한 가로·세로 마우스 이동량
		 */
		[[nodiscard]] Vector2D<I32> GetMousePositionDelta() const noexcept;

		/**
		 * @brief 이번 갱신에서 누적한 마우스 휠 변화량을 반환합니다.
		 * @return 이번 갱신에서 누적한 가로·세로 휠 변화량
		 */
		[[nodiscard]] Vector2D<I32> GetMouseWheelDelta() const noexcept;

	private:
		/**
		 * @brief 현재 프레임의 키 눌림 상태를 저장하는 비트 집합.
		 */
		std::bitset<256> currentkeys{};

		/**
		 * @brief 직전 프레임의 키 눌림 상태를 저장하는 비트 집합.
		 */
		std::bitset<256> previousKeys{};

		/**
		 * @brief 현재 프레임의 마우스 버튼 눌림 상태를 나타내는 비트 마스크.
		 */
		U32 currentButtons = 0;

		/**
		 * @brief 직전 프레임의 마우스 버튼 눌림 상태를 나타내는 비트 마스크.
		 */
		U32 previousButtons = 0;

		/**
		 * @brief 이번 프레임에 마우스 버튼 상태가 갱신됐는지 여부.
		 */
		bool hasMouseButtonState = false;

		/**
		 * @brief 이번 프레임에 마우스 커서 위치가 갱신됐는지 여부.
		 */
		bool hasMousePosition = false;

		/**
		 * @brief 현재 프레임의 마우스 커서 좌표(픽셀).
		 */
		Vector2D<I32> mousePosition{};

		/**
		 * @brief 이번 프레임 동안 누적된 마우스 이동량.
		 */
		Vector2D<I32> mousePositionDelta{};

		/**
		 * @brief 이번 프레임 동안 누적된 마우스 휠 스크롤 변화량.
		 */
		Vector2D<I32> mouseWheelDelta{};
	};

	inline void InputProvider::Reset() noexcept
	{
		currentkeys.reset();
		previousKeys.reset();

		currentButtons = 0;
		previousButtons = 0;
		hasMouseButtonState = false;

		hasMousePosition = false;
		mousePosition = {};
		mousePositionDelta = {};
		mouseWheelDelta = {};
	}

	inline void InputProvider::Update() noexcept
	{
		previousKeys = currentkeys;
		previousButtons = currentButtons;

		currentkeys.reset();
		currentButtons = 0;
		hasMouseButtonState = false;
		hasMousePosition = false;

		mousePositionDelta = {};
		mouseWheelDelta = {};
	}

	inline void InputProvider::SynchronizeHistory() noexcept
	{
		previousKeys = currentkeys;
		previousButtons = currentButtons;
		mousePositionDelta = {};
		mouseWheelDelta = {};
	}

	inline void InputProvider::SetKey(KeyCode key, bool isDown) noexcept
	{
		const USize INDEX = std::to_underlying(key);
		if (INDEX < currentkeys.size())
		{
			currentkeys.set(INDEX, isDown);
		}
	}

	inline void InputProvider::SetMouseButton(ButtonCode button, bool isDown) noexcept
	{
		hasMouseButtonState = true;
		const U32 MASK = std::to_underlying(button);
		if (isDown)
		{
			currentButtons |= MASK;
		}
		else
		{
			currentButtons &= ~MASK;
		}
	}

	inline void InputProvider::SetMouseButtons(U32 buttons) noexcept
	{
		currentButtons = buttons;
		hasMouseButtonState = true;
	}

	inline void InputProvider::SetMousePosition(const Vector2D<I32>& position) noexcept
	{
		mousePosition = position;
		hasMousePosition = true;
	}

	inline void InputProvider::AddMousePositionDelta(const Vector2D<I32>& positionDelta) noexcept
	{
		mousePositionDelta += positionDelta;
	}

	inline void InputProvider::AddMouseWheelDelta(const Vector2D<I32>& wheelDelta) noexcept
	{
		mouseWheelDelta += wheelDelta;
	}

	inline bool InputProvider::IsKeyPressed(KeyCode key) const noexcept
	{
		const USize INDEX = std::to_underlying(key);
		return INDEX < currentkeys.size() && currentkeys[INDEX] && !previousKeys[INDEX];
	}

	inline bool InputProvider::IsKeyHeld(KeyCode key) const noexcept
	{
		const USize INDEX = std::to_underlying(key);
		return INDEX < currentkeys.size() && currentkeys[INDEX];
	}

	inline bool InputProvider::IsKeyReleased(KeyCode key) const noexcept
	{
		const USize INDEX = std::to_underlying(key);
		return INDEX < currentkeys.size() && !currentkeys[INDEX] && previousKeys[INDEX];
	}

	inline bool InputProvider::HasMouseButtonState() const noexcept
	{
		return hasMouseButtonState;
	}

	inline bool InputProvider::IsMouseButtonPressed(ButtonCode button) const noexcept
	{
		const U32 MASK = std::to_underlying(button);
		return (currentButtons & MASK) != 0 && (previousButtons & MASK) == 0;
	}

	inline bool InputProvider::IsMouseButtonHeld(ButtonCode button) const noexcept
	{
		const U32 MASK = std::to_underlying(button);
		return (currentButtons & MASK) != 0;
	}

	inline bool InputProvider::IsMouseButtonReleased(ButtonCode button) const noexcept
	{
		const U32 MASK = std::to_underlying(button);
		return (currentButtons & MASK) == 0 && (previousButtons & MASK) != 0;
	}

	inline bool InputProvider::HasMousePosition() const noexcept
	{
		return hasMousePosition;
	}

	inline Vector2D<I32> InputProvider::GetMousePosition() const noexcept
	{
		return mousePosition;
	}

	inline Vector2D<I32> InputProvider::GetMousePositionDelta() const noexcept
	{
		return mousePositionDelta;
	}

	inline Vector2D<I32> InputProvider::GetMouseWheelDelta() const noexcept
	{
		return mouseWheelDelta;
	}
}
