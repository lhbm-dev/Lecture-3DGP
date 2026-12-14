/**
 * @file
 * @brief 문자열 키 기반의 옵션 값 저장과 조회 인터페이스를 선언합니다.
 */

#pragma once

#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>

#include "../Core/Types.hpp"

#include "../Math/Matrix4x4.hpp"
#include "../Math/Quaternion.hpp"
#include "../Math/Vector2D.hpp"
#include "../Math/Vector3D.hpp"
#include "../Math/Vector4D.hpp"

namespace TUK
{
	/**
	 * @class OptionParams
	 * @brief 문자열 키 기반의 옵션 값 저장과 조회 기능을 제공합니다.
	 */
	class OptionParams final
	{
	public:
		/**
		 * @class Value
		 * @brief 지원되는 옵션 값 중 하나를 보관하고 타입 일치 시 안전하게 조회하는 기능을 제공합니다.
		 */
		class Value final
		{
		private:
			/**
			 * @brief 옵션 매개변수 값을 보관하는 내부 변형체 타입을 정의합니다.
			 */
			using Storage = std::variant<
				std::monostate,
				I32,
				F32,
				bool,

				std::string,
				std::wstring,

				Vector2D<I32>,
				Vector2D<F32>,

				Vector3D<I32>,
				Vector3D<F32>,

				Vector4D<I32>,
				Vector4D<F32>,

				Matrix4x4<I32>,
				Matrix4x4<F32>,

				Quaternion<I32>,
				Quaternion<F32>>;

			/**
			 * @brief 저장소에서 직접 보관할 수 있는 값 타입인지 여부.
			 * @tparam T 보관 가능 여부를 판정할 타입
			 */
			template <class T>
			static constexpr bool IS_STORED_TYPE = []<class... TValues>(std::variant<std::monostate, TValues...>*)
			{
				return (std::is_same_v<T, TValues> || ...);
			}(static_cast<Storage*>(nullptr));

			/**
			 * @brief 좁은 문자열 입력 타입인지 여부.
			 * @tparam T 좁은 문자열 여부를 판정할 타입
			 */
			template <class T>
			static constexpr bool IS_NARROW_TEXT =
				std::is_same_v<T, char*> || std::is_same_v<T, const char*> || std::is_same_v<T, std::string_view>;

			/**
			 * @brief 넓은 문자열 입력 타입인지 여부.
			 * @tparam T 넓은 문자열 여부를 판정할 타입
			 */
			template <class T>
			static constexpr bool IS_WIDE_TEXT = std::is_same_v<T, wchar_t*> || std::is_same_v<T, const wchar_t*> ||
												 std::is_same_v<T, std::wstring_view>;

			/**
			 * @brief 해당 옵션 값에 대입 가능한 타입인지 여부.
			 * @tparam T 대입 가능 여부를 판정할 타입
			 */
			template <class T>
			static constexpr bool CAN_STORE =
				IS_STORED_TYPE<std::decay_t<T>> || IS_NARROW_TEXT<std::decay_t<T>> || IS_WIDE_TEXT<std::decay_t<T>>;

		public:
			template <class T>
			Value& operator=(T&& input) noexcept requires CAN_STORE<T>;

			/**
			 * @brief 현재 저장된 타입과 요청 타입이 같을 때만 값의 포인터를 반환합니다.
			 * @tparam T 조회할 저장 타입
			 * @return 보관 중인 값의 읽기 전용 포인터
			 * @retval nullptr 값이 없거나 저장 타입이 다른 경우
			 */
			template <class T>
			[[nodiscard]] const T* GetIf() const noexcept requires IS_STORED_TYPE<T>;

		private:
			/**
			 * @brief 현재 옵션 항목에 저장된 값의 변형체 데이터.
			 */
			Storage data;
		};

		[[nodiscard]] Value& operator[](std::string_view key) noexcept;
		[[nodiscard]] const Value& operator[](std::string_view key) const noexcept;

		/**
		 * @brief 새 항목을 추가하지 않고 지정한 키에 등록된 옵션 값을 찾습니다.
		 * @param[in] key 조회할 옵션 키
		 * @return 등록된 옵션 값의 읽기 전용 포인터
		 * @retval nullptr 지정한 키가 등록되지 않은 경우
		 */
		[[nodiscard]] const Value* FindValueByKey(std::string_view key) const noexcept;

	private:
		/**
		 * @brief 존재하지 않는 키를 조회할 때 반환하는 빈 옵션 값.
		 */
		inline static const Value EMPTY_VALUE{};

		/**
		 * @brief 문자열 키별로 옵션 값을 보관하는 맵.
		 */
		std::map<std::string, Value, std::less<>> values;
	};

	template <class T>
	OptionParams::Value& OptionParams::Value::operator=(T&& input) noexcept requires CAN_STORE<T>
	{
		/**
		 * @brief 참조와 한정자를 제거한 입력 값 타입을 정의합니다.
		 */
		using InputType = std::decay_t<T>;

		/**
		 * @brief 참조를 제거한 원본 입력 타입을 정의합니다.
		 */
		using SourceType = std::remove_reference_t<T>;

		if constexpr (IS_NARROW_TEXT<InputType> || IS_WIDE_TEXT<InputType>)
		{
			/**
			 * @brief 문자 폭에 대응하는 표준 문자열 타입을 정의합니다.
			 */
			using String = std::conditional_t<IS_NARROW_TEXT<InputType>, std::string, std::wstring>;

			if constexpr (std::is_array_v<SourceType>)
			{
				constexpr auto SIZE = std::extent_v<SourceType>;
				data = String(input, input[SIZE - 1] == 0 ? SIZE - 1 : SIZE);
			}
			else if constexpr (std::is_pointer_v<InputType>)
			{
				data = input ? String(input) : String{};
			}
			else
			{
				data = String(input);
			}
		}
		else
		{
			data = std::forward<T>(input);
		}

		return *this;
	}

	template <class T>
	const T* OptionParams::Value::GetIf() const noexcept requires IS_STORED_TYPE<T>
	{
		return std::get_if<T>(&data);
	}

	inline OptionParams::Value& OptionParams::operator[](std::string_view key) noexcept
	{
		auto position = values.lower_bound(key);
		if (position == values.end() || position->first != key)
		{
			position = values.emplace_hint(position, std::string(key), Value{});
		}

		return position->second;
	}

	inline const OptionParams::Value& OptionParams::operator[](std::string_view key) const noexcept
	{
		const Value* value = FindValueByKey(key);
		return value ? *value : EMPTY_VALUE;
	}

	inline const OptionParams::Value* OptionParams::FindValueByKey(std::string_view key) const noexcept
	{
		const auto position = values.find(key);
		return position != values.end() ? &position->second : nullptr;
	}
}
