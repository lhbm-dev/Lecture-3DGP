/**
 * @file
 * @brief 입력 액션과 키·마우스 바인딩, 실행 단계 및 콜백 컨텍스트를 선언합니다.
 */

#pragma once

#include "../Core/Delegate.hpp"
#include "../Core/Types.hpp"

#include "../Math/Vector2D.hpp"

#include "InputProvider.hpp"
#include "InputStates.hpp"

namespace TUK
{
	/**
	 * @enum InputPhase
	 * @brief 입력 액션의 시작, 수행 및 해제 단계를 정의합니다.
	 */
	enum class InputPhase : U8
	{
		/**
		 * @brief 입력 동작이 시작된 단계를 의미합니다.
		 */
		STARTED,

		/**
		 * @brief 입력 동작이 수행된 단계를 의미합니다.
		 */
		PERFORMED,

		/**
		 * @brief 입력 동작이 해제되거나 취소된 단계를 의미합니다.
		 */
		CANCELED
	};

	/**
	 * @struct InputActionContext
	 * @brief 입력 액션 평가 결과를 리스너에 전달하는 데이터를 정의합니다.
	 */
	struct InputActionContext final
	{
		/**
		 * @brief 현재 입력 동작의 진행 단계.
		 */
		InputPhase phase = InputPhase::STARTED;

		/**
		 * @brief 버튼 또는 방향 입력에서 계산된 2차원 입력 값.
		 */
		Vector2D<F32> value{};
	};

	/**
	 * @class InputAction
	 * @brief 키와 버튼 바인딩을 평가해 게임이 소비하는 입력 상태와 콜백을 제공합니다.
	 */
	class InputAction final
	{
	public:
		/**
		 * @brief 입력 액션 발동 시 통지하는 델리게이트 타입을 정의합니다.
		 */
		using ActionCallback = Delegate<const InputActionContext&>;

		/**
		 * @brief 지정한 이름으로 입력 동작 인스턴스를 초기화합니다.
		 * @param[in] name 해당 입력 동작을 구분할 고유 이름
		 */
		explicit InputAction(std::string_view name) noexcept;
		~InputAction() noexcept = default;

		InputAction(const InputAction&) = delete;
		InputAction& operator=(const InputAction&) = delete;

		InputAction(InputAction&&) noexcept = default;
		InputAction& operator=(InputAction&&) noexcept = default;

		/**
		 * @brief 지정한 키를 해당 입력 동작의 버튼으로 연결합니다.
		 * @param[in] key 입력 동작을 활성화할 키
		 */
		void AddButtonBinding(KeyCode key);

		/**
		 * @brief 지정한 마우스 버튼을 해당 입력 동작에 연결합니다.
		 * @param[in] button 입력 동작을 활성화할 마우스 버튼
		 */
		void AddMouseButtonBinding(ButtonCode button);

		/**
		 * @brief 지정한 두 키를 입력 축의 음의 방향과 양의 방향에 연결합니다.
		 * @param[in] negative 축에서 음의 방향을 입력할 키
		 * @param[in] positive 축에서 양의 방향을 입력할 키
		 */
		void AddAxis1DBinding(KeyCode negative, KeyCode positive);

		/**
		 * @brief 지정한 네 키를 입력 벡터의 상하좌우 방향에 연결합니다.
		 * @param[in] up 위쪽 방향을 입력할 키
		 * @param[in] down 아래쪽 방향을 입력할 키
		 * @param[in] left 왼쪽 방향을 입력할 키
		 * @param[in] right 오른쪽 방향을 입력할 키
		 */
		void AddVector2DBinding(KeyCode up, KeyCode down, KeyCode left, KeyCode right);

		/**
		 * @brief 해당 입력 동작에 등록된 키와 버튼 연결을 모두 지웁니다.
		 */
		void ClearBindings() noexcept;

		/**
		 * @brief 지정한 입력 상태로 동작의 값과 활성 상태를 갱신합니다.
		 * @param[in] provider 현재 키와 마우스 버튼 상태를 읽을 입력 공급자
		 * @param[in] notifyListeners 입력 단계 변경을 리스너에 알릴지 여부
		 */
		void Evaluate(const InputProvider& provider, bool notifyListeners = true);

		/**
		 * @brief 입력 동작의 값과 단계를 초기 상태로 되돌립니다.
		 */
		void Reset() noexcept;

		/**
		 * @brief 해당 입력 액션의 이름을 반환합니다.
		 * @return 해당 입력 액션의 이름에 대한 참조
		 */
		[[nodiscard]] const std::string& GetName() const noexcept;

		/**
		 * @brief 해당 입력 동작에 유효한 방향 또는 버튼 입력이 있는지 확인합니다.
		 * @return 해당 입력 동작의 이번 갱신 활성화 여부
		 */
		[[nodiscard]] bool IsActive() const noexcept;

		/**
		 * @brief 현재 키와 마우스 상태에서 계산한 입력값을 반환합니다.
		 * @return 버튼 및 방향 입력을 반영한 현재 입력 벡터
		 */
		[[nodiscard]] const Vector2D<F32>& GetValue() const noexcept;

		/**
		 * @brief 입력이 비활성에서 활성으로 바뀔 때 호출할 리스너의 등록 지점을 반환합니다.
		 * @return 입력 시작을 구독할 수 있는 이벤트
		 */
		[[nodiscard]] ActionCallback& OnStarted() noexcept;

		/**
		 * @brief 활성 상태의 입력값을 전달받을 리스너의 등록 지점을 반환합니다.
		 * @return 활성 입력값을 구독할 수 있는 이벤트
		 */
		[[nodiscard]] ActionCallback& OnPerformed() noexcept;

		/**
		 * @brief 입력이 활성에서 비활성으로 바뀔 때 호출할 리스너의 등록 지점을 반환합니다.
		 * @return 입력 해제를 구독할 수 있는 이벤트
		 */
		[[nodiscard]] ActionCallback& OnCanceled() noexcept;

	private:
		/**
		 * @enum BindingKind
		 * @brief 입력 바인딩의 버튼·축·벡터 입력 유형을 정의합니다.
		 */
		enum class BindingKind : U8
		{
			/**
			 * @brief 키보드 키를 버튼으로 사용하는 입력 연결 방식을 의미합니다.
			 */
			KEY_BUTTON,

			/**
			 * @brief 마우스 버튼을 사용하는 입력 연결 방식을 의미합니다.
			 */
			MOUSE_BUTTON,

			/**
			 * @brief 하나의 축 값을 만드는 입력 연결 방식을 의미합니다.
			 */
			AXIS_1D,

			/**
			 * @brief 두 축으로 이루어진 벡터 값을 만드는 입력 연결 방식을 의미합니다.
			 */
			VECTOR_2D
		};

		/**
		 * @struct Binding
		 * @brief 입력 값을 조합하는 데 쓰는 키 및 버튼 바인딩을 정의합니다.
		 */
		struct Binding final
		{
			/**
			 * @brief 입력 바인딩의 종류.
			 */
			BindingKind kind = BindingKind::KEY_BUTTON;

			/**
			 * @brief 버튼 키, 1차원 축의 음수 키 또는 2차원 벡터의 위쪽 키.
			 */
			KeyCode primaryKey = KeyCode::NONE;

			/**
			 * @brief 1차원 축의 양수 키 또는 2차원 벡터의 아래쪽 키.
			 */
			KeyCode secondaryKey = KeyCode::NONE;

			/**
			 * @brief 2차원 벡터 바인딩에서 왼쪽 방향에 대응하는 키.
			 */
			KeyCode leftKey = KeyCode::NONE;

			/**
			 * @brief 2차원 벡터 바인딩에서 오른쪽 방향에 대응하는 키.
			 */
			KeyCode rightKey = KeyCode::NONE;

			/**
			 * @brief 마우스 버튼 바인딩에 연결된 마우스 버튼 코드.
			 */
			ButtonCode mouseButton = ButtonCode::NONE;
		};

		/**
		 * @brief 입력 동작을 등록하고 조회할 때 사용하는 해당 동작의 이름.
		 */
		std::string name;

		/**
		 * @brief 키 및 마우스 버튼을 입력 동작에 연결하는 규칙 목록.
		 */
		std::vector<Binding> bindings;

		/**
		 * @brief 현재 키와 마우스 상태에서 계산한 입력 벡터.
		 */
		Vector2D<F32> currentValue{};

		/**
		 * @brief 현재 입력 동작의 활성화 여부.
		 */
		bool isActive = false;

		/**
		 * @brief 입력이 비활성에서 활성으로 바뀔 때 알리는 이벤트.
		 */
		ActionCallback onStarted;

		/**
		 * @brief 입력이 활성인 동안 현재 값을 알리는 이벤트.
		 */
		ActionCallback onPerformed;

		/**
		 * @brief 입력이 활성에서 비활성으로 바뀔 때 알리는 이벤트.
		 */
		ActionCallback onCanceled;
	};

	inline InputAction::InputAction(std::string_view name) noexcept
		: name(name)
	{
	}

	inline void InputAction::AddButtonBinding(KeyCode key)
	{
		bindings.push_back(Binding{ .kind = BindingKind::KEY_BUTTON, .primaryKey = key });
	}

	inline void InputAction::AddMouseButtonBinding(ButtonCode button)
	{
		bindings.push_back(Binding{ .kind = BindingKind::MOUSE_BUTTON, .mouseButton = button });
	}

	inline void InputAction::AddAxis1DBinding(KeyCode negative, KeyCode positive)
	{
		bindings.push_back(Binding{ .kind = BindingKind::AXIS_1D, .primaryKey = negative, .secondaryKey = positive });
	}

	inline void InputAction::AddVector2DBinding(KeyCode up, KeyCode down, KeyCode left, KeyCode right)
	{
		bindings.push_back(
			Binding{ .kind = BindingKind::VECTOR_2D,
					 .primaryKey = up,
					 .secondaryKey = down,
					 .leftKey = left,
					 .rightKey = right });
	}

	inline void InputAction::ClearBindings() noexcept
	{
		bindings.clear();
	}

	inline void InputAction::Evaluate(const InputProvider& provider, bool notifyListeners)
	{
		F32 x = 0.0f;
		F32 y = 0.0f;

		for (const Binding& binding : bindings)
		{
			switch (binding.kind)
			{
				case BindingKind::KEY_BUTTON:
				{
					if (provider.IsKeyHeld(binding.primaryKey))
					{
						x = 1.0f;
					}
					break;
				}
				case BindingKind::MOUSE_BUTTON:
				{
					if (provider.HasMouseButtonState() && provider.IsMouseButtonHeld(binding.mouseButton))
					{
						x = 1.0f;
					}
					break;
				}
				case BindingKind::AXIS_1D:
				{
					const F32 axis = static_cast<F32>(provider.IsKeyHeld(binding.secondaryKey)) -
									 static_cast<F32>(provider.IsKeyHeld(binding.primaryKey));
					x += axis;
					break;
				}
				case BindingKind::VECTOR_2D:
				{
					const F32 horizontal = static_cast<F32>(provider.IsKeyHeld(binding.rightKey)) -
										   static_cast<F32>(provider.IsKeyHeld(binding.leftKey));
					const F32 vertical = static_cast<F32>(provider.IsKeyHeld(binding.primaryKey)) -
										 static_cast<F32>(provider.IsKeyHeld(binding.secondaryKey));
					x += horizontal;
					y += vertical;
					break;
				}
			}
		}

		x = std::clamp(x, -1.0f, 1.0f);
		y = std::clamp(y, -1.0f, 1.0f);

		constexpr F32 EPSILON = 1.0e-5f;
		const bool    activeNow = (std::abs(x) > EPSILON) || (std::abs(y) > EPSILON);
		const bool    wasActive = isActive;

		currentValue = activeNow ? Vector2D<F32>(x, y) : Vector2D<F32>{};
		isActive = activeNow;
		if (!notifyListeners)
		{
			return;
		}

		if (!wasActive && activeNow)
		{
			onStarted.Broadcast(InputActionContext{ InputPhase::STARTED, currentValue });
			onPerformed.Broadcast(InputActionContext{ InputPhase::PERFORMED, currentValue });
		}
		else if (wasActive && activeNow)
		{
			onPerformed.Broadcast(InputActionContext{ InputPhase::PERFORMED, currentValue });
		}
		else if (wasActive && !activeNow)
		{
			onCanceled.Broadcast(InputActionContext{ InputPhase::CANCELED, Vector2D<F32>{} });
		}
	}

	inline void InputAction::Reset() noexcept
	{
		if (isActive)
		{
			isActive = false;
			currentValue = {};
			onCanceled.Broadcast(InputActionContext{ InputPhase::CANCELED, Vector2D<F32>{} });
		}
	}

	inline const std::string& InputAction::GetName() const noexcept
	{
		return name;
	}

	inline bool InputAction::IsActive() const noexcept
	{
		return isActive;
	}

	inline const Vector2D<F32>& InputAction::GetValue() const noexcept
	{
		return currentValue;
	}

	inline InputAction::ActionCallback& InputAction::OnStarted() noexcept
	{
		return onStarted;
	}

	inline InputAction::ActionCallback& InputAction::OnPerformed() noexcept
	{
		return onPerformed;
	}

	inline InputAction::ActionCallback& InputAction::OnCanceled() noexcept
	{
		return onCanceled;
	}
}
