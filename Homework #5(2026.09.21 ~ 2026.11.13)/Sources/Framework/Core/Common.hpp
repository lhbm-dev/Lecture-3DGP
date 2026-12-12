#pragma once

#include <source_location>

namespace TUK
{
	/**
	 * @brief 부호 있는 8비트 정수 타입을 정의합니다.
	 */
	using I8 = std::int8_t;

	/**
	 * @brief 부호 있는 16비트 정수 타입을 정의합니다.
	 */
	using I16 = std::int16_t;

	/**
	 * @brief 부호 있는 32비트 정수 타입을 정의합니다.
	 */
	using I32 = std::int32_t;

	/**
	 * @brief 부호 있는 64비트 정수 타입을 정의합니다.
	 */
	using I64 = std::int64_t;

	/**
	 * @brief 부호 없는 8비트 정수 타입을 정의합니다.
	 */
	using U8 = std::uint8_t;

	/**
	 * @brief 부호 없는 16비트 정수 타입을 정의합니다.
	 */
	using U16 = std::uint16_t;

	/**
	 * @brief 부호 없는 32비트 정수 타입을 정의합니다.
	 */
	using U32 = std::uint32_t;

	/**
	 * @brief 부호 없는 64비트 정수 타입을 정의합니다.
	 */
	using U64 = std::uint64_t;

	/**
	 * @brief 32비트 단정밀도 부동소수점 타입을 정의합니다.
	 */
	using F32 = float;

	/**
	 * @brief 64비트 배정밀도 부동소수점 타입을 정의합니다.
	 */
	using F64 = double;

	/**
	 * @brief 부호 없는 메모리 크기 및 인덱스 타입을 정의합니다.
	 */
	using USize = std::size_t;

	/**
	 * @brief 부호 있는 메모리 오프셋 및 차이 타입을 정의합니다.
	 */
	using ISize = std::ptrdiff_t;

	/**
	 * @brief 원시 메모리 바이트 타입을 정의합니다.
	 */
	using Byte = std::byte;

	template <class TValue>
	concept Scalarable = std::same_as<TValue, I32> || std::same_as<TValue, F32>;

	/**
	 * @brief 결과를 반환하는 범용 콜백 함수 타입을 정의합니다.
	 * @tparam TResult 콜백 반환값 타입
	 * @tparam TArgs 콜백 매개변수 타입 목록
	 */
	template <class TResult, class... TArgs>
	using Func = std::function<TResult(TArgs...)>;

	/**
	 * @brief 반환값이 없는 범용 콜백 함수 타입을 정의합니다.
	 * @tparam TArgs 콜백 매개변수 타입 목록
	 */
	template <class... TArgs>
	using Action = std::function<void(TArgs...)>;

	/**
	 * @brief 참·거짓 조건을 판정하는 콜백 함수 타입을 정의합니다.
	 * @tparam TArgs 조건 판정에 전달할 매개변수 타입 목록
	 */
	template <class... TArgs>
	using Predicate = std::function<bool(TArgs...)>;

	/**
	 * @class Delegate
	 * @brief 리스너 식별자를 이용해 콜백을 등록하고 호출 도중의 해제를 안전하게 반영합니다.
	 */
	template <class... TArgs>
	class Delegate
	{
	public:
		/**
		 * @brief 델리게이트에 등록할 리스너 콜백 타입을 정의합니다.
		 */
		using Listener = Action<TArgs...>;

		/**
		 * @brief 등록된 리스너를 구분하는 식별자 타입을 정의합니다.
		 */
		using ListenerId = I32;

		Delegate() noexcept = default;
		virtual ~Delegate() noexcept = default;

		Delegate(const Delegate&) noexcept = delete;
		Delegate& operator=(const Delegate&) noexcept = delete;

		Delegate(Delegate&&) noexcept = default;
		Delegate& operator=(Delegate&&) noexcept = default;

		Delegate& operator+=(Listener callback) noexcept;

		/**
		 * @brief 리스너를 추가합니다.
		 * @param callback 콜백
		 * @return 추가한 리스너를 해제할 때 사용할 식별자
		 */
		ListenerId AddListener(Listener callback);

		/**
		 * @brief 리스너를 제거합니다.
		 * @param id 식별자
		 */
		void RemoveListener(ListenerId id) noexcept;

		/**
		 * @brief `Broadcast`를 처리합니다.
		 * @param args 호출 대상에 전달할 인자 목록
		 */
		void Broadcast(TArgs... args) const;

		/**
		 * @brief `Delegate`를 초기화합니다.
		 */
		void Clear() noexcept;

	private:
		/**
		 * @struct Subscription
		 * @brief 리스너 식별자, 콜백과 연결 상태를 함께 보관합니다.
		 */
		struct Subscription final
		{
			/**
			 * @brief 식별자.
			 */
			ListenerId id;

			/**
			 * @brief 콜백.
			 */
			Listener callback;

			/**
			 * @brief `Connected` 여부.
			 */
			bool isConnected = true;
		};

		/**
		 * @brief 공유 소유하는 `subscriptions`.
		 */
		std::vector<std::shared_ptr<Subscription>> subscriptions;

		/**
		 * @brief 다음 리스너 식별자.
		 */
		ListenerId nextListenerId = 1;
	};

	template <class... TArgs>
	Delegate<TArgs...>& Delegate<TArgs...>::operator+=(Listener callback) noexcept
	{
		AddListener(std::move(callback));
		return *this;
	}

	template <class... TArgs>
	typename Delegate<TArgs...>::ListenerId Delegate<TArgs...>::AddListener(Listener callback)
	{
		const ListenerId id = nextListenerId++;
		subscriptions.push_back(std::make_shared<Subscription>(Subscription{ id, std::move(callback) }));
		return id;
	}

	template <class... TArgs>
	void Delegate<TArgs...>::RemoveListener(ListenerId id) noexcept
	{
		const auto subscription = std::ranges::find(subscriptions, id, &Subscription::id);
		if (subscription != subscriptions.end())
		{
			(*subscription)->isConnected = false;
			subscriptions.erase(subscription);
		}
	}

	template <class... TArgs>
	void Delegate<TArgs...>::Clear() noexcept
	{
		for (const auto& subscription : subscriptions)
		{
			subscription->isConnected = false;
		}
		subscriptions.clear();
	}

	template <class... TArgs>
	void Delegate<TArgs...>::Broadcast(TArgs... args) const
	{
		const auto snapshot = subscriptions;
		for (const auto& subscription : snapshot)
		{
			if (subscription->isConnected && subscription->callback)
			{
				subscription->callback(args...);
			}
		}
	}

	namespace Random
	{
		[[nodiscard]] I32 RandInt(I32 min, I32 max);
		[[nodiscard]] F32 RandFloat(F32 min, F32 max);
	}

	namespace Logger
	{
		/**
		 * @enum Category
		 * @brief 로그 메시지의 심각도 구분을 정의합니다.
		 */
		enum class Category
		{
			/**
			 * @brief 상세한 실행 흐름을 추적하는 기록 등급을 의미합니다.
			 */
			TRACE,

			/**
			 * @brief 일반적인 동작 정보를 남기는 기록 등급을 의미합니다.
			 */
			INFO,

			/**
			 * @brief 잠재적인 문제를 알리는 경고 기록 등급을 의미합니다.
			 */
			WARNING,

			/**
			 * @brief 작업 실패를 나타내는 오류 기록 등급을 의미합니다.
			 */
			ERROR_LEVEL,

			/**
			 * @brief 시스템이 정상적으로 계속 실행되기 어려운 치명적 사건의 기록 등급을 의미합니다.
			 */
			CRITICAL
		};

		/**
		 * @struct Format
		 * @brief 검사된 로그 형식 문자열과 호출 위치를 함께 전달합니다.
		 */
		template <class TChar, class... TArgs>
		struct Format final
		{
			/**
			 * @brief 서식 문자열과 호출 위치를 보관하도록 초기화합니다.
			 * @tparam T 문자열 뷰로 변환 가능한 입력 타입
			 * @param[in] text 검사할 로그 서식 문자열
			 * @param loc 호출 위치 정보
			 */
			template <std::convertible_to<std::basic_string_view<TChar>> T>
			consteval Format(const T& text, std::source_location loc = std::source_location::current()) noexcept;

			/**
			 * @brief 텍스트.
			 */
			std::basic_format_string<TChar, TArgs...> text;

			/**
			 * @brief 위치.
			 */
			std::source_location location;
		};

		template <class TChar, class... TArgs>
		template <std::convertible_to<std::basic_string_view<TChar>> T>
		consteval Format<TChar, TArgs...>::Format(const T& text, std::source_location loc) noexcept
			: text(text)
			, location(loc)
		{
		}

		/**
	 * @brief 좁은 문자열 로그 서식과 호출 위치를 함께 전달하는 타입을 정의합니다.
	 * @tparam TArgs 서식 문자열에 대응하는 인자 타입 목록
	 */
		template <class... TArgs>
		using FormatAscii = Format<char, std::type_identity_t<TArgs>...>;

		/**
	 * @brief 넓은 문자열 로그 서식과 호출 위치를 함께 전달하는 타입을 정의합니다.
	 * @tparam TArgs 서식 문자열에 대응하는 인자 타입 목록
	 */
		template <class... TArgs>
		using FormatWide = Format<wchar_t, std::type_identity_t<TArgs>...>;

		void Log(
			Category                    level,
			std::string_view            message,
			const std::source_location& location = std::source_location::current());
		void Log(
			Category                    level,
			std::wstring_view           message,
			const std::source_location& location = std::source_location::current());

		template <class... TArgs>
		void LogTrace(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::TRACE, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogTrace(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::TRACE, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogInfo(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::INFO, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogInfo(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::INFO, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogWarning(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::WARNING, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogWarning(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::WARNING, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogError(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::ERROR_LEVEL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogError(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::ERROR_LEVEL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogCritical(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::CRITICAL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		template <class... TArgs>
		void LogCritical(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::CRITICAL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}
	}
}

#ifdef _DEBUG
	#define LOG_TRACE(...) TUK::Logger::LogTrace(__VA_ARGS__)
	#define LOG_INFO(...) TUK::Logger::LogInfo(__VA_ARGS__)
	#define LOG_WARNING(...) TUK::Logger::LogWarning(__VA_ARGS__)
	#define LOG_ERROR(...) TUK::Logger::LogError(__VA_ARGS__)
	#define LOG_CRITICAL(...) TUK::Logger::LogCritical(__VA_ARGS__)
#else
	#define LOG_TRACE(...) ((void)0)
	#define LOG_INFO(...) ((void)0)
	#define LOG_WARNING(...) ((void)0)
	#define LOG_ERROR(...) ((void)0)
	#define LOG_CRITICAL(...) ((void)0)
#endif

#ifndef ABORT
	#define ABORT() \
		do \
		{ \
			__debugbreak(); \
			::exit(1); \
		} while (0)
#endif

#ifndef ASSERT
	#define ASSERT(condition) \
		do \
		{ \
			if (!(condition)) \
			{ \
				ABORT(); \
			} \
		} while (0)
#endif

#ifndef ASSERT_FMT
	#define ASSERT_FMT(condition, msg, ...) \
		do \
		{ \
			if (!(condition)) \
			{ \
				LOG_CRITICAL(msg __VA_OPT__(, ) __VA_ARGS__); \
				ABORT(); \
			} \
		} while (0)
#endif
