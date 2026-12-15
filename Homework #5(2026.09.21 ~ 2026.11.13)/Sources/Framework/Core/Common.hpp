/**
 * @file
 * @brief 기본 자료형 별칭, 델리게이트, 로깅과 진단 매크로 인터페이스를 선언합니다.
 */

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

	/**
	 * @brief 32비트 정수 또는 단정밀도 부동소수점 스칼라 타입 여부를 검사합니다.
	 * @tparam TValue 검사할 타입
	 */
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
	 * @brief 리스너 식별자를 이용해 콜백을 등록·해제하고 브로드캐스트하는 기능을 제공합니다.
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
		 * @brief 새 리스너 콜백을 등록합니다.
		 * @param[in] callback 브로드캐스트 시 호출할 리스너 콜백
		 * @return 추가한 리스너를 해제할 때 사용할 식별자
		 */
		ListenerId AddListener(Listener callback);

		/**
		 * @brief 지정한 식별자에 해당하는 리스너를 제거합니다.
		 * @param[in] id 제거할 리스너의 식별자
		 */
		void RemoveListener(ListenerId id) noexcept;

		/**
		 * @brief 등록된 모든 활성 리스너에게 인자를 전달해 순차적으로 호출합니다.
		 * @param[in] args 리스너 콜백에 전달할 인자 목록
		 */
		void Broadcast(TArgs... args) const;

		/**
		 * @brief 등록된 모든 리스너를 비활성화하고 목록을 비웁니다.
		 */
		void Clear() noexcept;

	private:
		/**
		 * @struct Subscription
		 * @brief 리스너 식별자, 콜백과 연결 상태를 정의합니다.
		 */
		struct Subscription final
		{
			/**
			 * @brief 등록된 리스너를 구분하는 식별자.
			 */
			ListenerId id;

			/**
			 * @brief 호출할 리스너 콜백.
			 */
			Listener callback;

			/**
			 * @brief 리스너의 활성 연결 유지 여부.
			 */
			bool isConnected = true;
		};

		/**
		 * @brief 브로드캐스트 중 안전한 해제를 지원하기 위해 공유 소유하는 구독 목록.
		 */
		std::vector<std::shared_ptr<Subscription>> subscriptions;

		/**
		 * @brief 새 리스너에 발급할 다음 식별자.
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
		/**
		 * @brief 지정한 닫힌 정수 구간 `[min, max]`에서 균등 분포 정수 난수를 생성합니다.
		 * @param[in] min 난수 범위의 최솟값
		 * @param[in] max 난수 범위의 최댓값
		 * @return 생성된 정수 난수
		 */
		[[nodiscard]] I32 RandInt(I32 min, I32 max);

		/**
		 * @brief 지정한 범위 `[min, max]`에서 균등 분포 부동소수점 난수를 생성합니다.
		 * @param[in] min 난수 범위의 최솟값
		 * @param[in] max 난수 범위의 최댓값
		 * @return 생성된 부동소수점 난수
		 */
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
		 * @brief 검사된 로그 형식 문자열과 호출 위치를 정의합니다.
		 */
		template <class TChar, class... TArgs>
		struct Format final
		{
			/**
			 * @brief 서식 문자열과 호출 위치를 보관하도록 초기화합니다.
			 * @tparam T 문자열 뷰로 변환 가능한 입력 타입
			 * @param[in] text 검사할 로그 서식 문자열
			 * @param[in] loc 호출 위치 정보
			 */
			template <std::convertible_to<std::basic_string_view<TChar>> T>
			consteval Format(const T& text, std::source_location loc = std::source_location::current()) noexcept;

			/**
			 * @brief 컴파일 시점에 검증되는 로그 서식 문자열.
			 */
			std::basic_format_string<TChar, TArgs...> text;

			/**
			 * @brief 로그 호출이 발생한 소스 파일과 줄 번호 정보.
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

		/**
		 * @brief 지정한 등급과 호출 위치를 포함해 UTF-8 로그 메시지를 출력합니다.
		 * @param[in] level 로그 메시지의 심각도 등급
		 * @param[in] message 출력할 UTF-8 로그 문자열
		 * @param[in] location 로그가 호출된 소스 위치
		 */
		void Log(
			Category                    level,
			std::string_view            message,
			const std::source_location& location = std::source_location::current());

		/**
		 * @brief 지정한 등급과 호출 위치를 포함해 와이드 문자열 로그 메시지를 출력합니다.
		 * @param[in] level 로그 메시지의 심각도 등급
		 * @param[in] message 출력할 와이드 로그 문자열
		 * @param[in] location 로그가 호출된 소스 위치
		 */
		void Log(
			Category                    level,
			std::wstring_view           message,
			const std::source_location& location = std::source_location::current());

		/**
		 * @brief `TRACE` 등급의 좁은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogTrace(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::TRACE, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief `TRACE` 등급의 넓은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogTrace(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::TRACE, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief `INFO` 등급의 좁은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogInfo(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::INFO, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief `INFO` 등급의 넓은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogInfo(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::INFO, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief `WARNING` 등급의 좁은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogWarning(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::WARNING, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief `WARNING` 등급의 넓은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogWarning(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::WARNING, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief `ERROR_LEVEL` 등급의 좁은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogError(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::ERROR_LEVEL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief `ERROR_LEVEL` 등급의 넓은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogError(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::ERROR_LEVEL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief `CRITICAL` 등급의 좁은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogCritical(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::CRITICAL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief `CRITICAL` 등급의 넓은 문자열 서식 로그를 출력합니다.
		 * @tparam TArgs 서식 인자 타입 목록
		 * @param[in] fmt 서식 문자열과 호출 위치 정보
		 * @param[in] args 서식 문자열에 바인딩할 인자 목록
		 */
		template <class... TArgs>
		void LogCritical(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::CRITICAL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}
	}
}

#ifdef _DEBUG
	/**
	 * @def LOG_TRACE
	 * @brief 디버그 빌드에서 추적 등급 로그를 출력합니다.
	 */
	#define LOG_TRACE(...) TUK::Logger::LogTrace(__VA_ARGS__)

	/**
	 * @def LOG_INFO
	 * @brief 디버그 빌드에서 일반 정보 등급 로그를 출력합니다.
	 */
	#define LOG_INFO(...) TUK::Logger::LogInfo(__VA_ARGS__)

	/**
	 * @def LOG_WARNING
	 * @brief 디버그 빌드에서 경고 등급 로그를 출력합니다.
	 */
	#define LOG_WARNING(...) TUK::Logger::LogWarning(__VA_ARGS__)

	/**
	 * @def LOG_ERROR
	 * @brief 디버그 빌드에서 오류 등급 로그를 출력합니다.
	 */
	#define LOG_ERROR(...) TUK::Logger::LogError(__VA_ARGS__)

	/**
	 * @def LOG_CRITICAL
	 * @brief 디버그 빌드에서 치명적 오류 등급 로그를 출력합니다.
	 */
	#define LOG_CRITICAL(...) TUK::Logger::LogCritical(__VA_ARGS__)
#else
	/**
	 * @def LOG_TRACE
	 * @brief 릴리스 빌드에서 추적 등급 로그 출력을 비활성화합니다.
	 */
	#define LOG_TRACE(...) ((void)0)

	/**
	 * @def LOG_INFO
	 * @brief 릴리스 빌드에서 일반 정보 등급 로그 출력을 비활성화합니다.
	 */
	#define LOG_INFO(...) ((void)0)

	/**
	 * @def LOG_WARNING
	 * @brief 릴리스 빌드에서 경고 등급 로그 출력을 비활성화합니다.
	 */
	#define LOG_WARNING(...) ((void)0)

	/**
	 * @def LOG_ERROR
	 * @brief 릴리스 빌드에서 오류 등급 로그 출력을 비활성화합니다.
	 */
	#define LOG_ERROR(...) ((void)0)

	/**
	 * @def LOG_CRITICAL
	 * @brief 릴리스 빌드에서 치명적 오류 등급 로그 출력을 비활성화합니다.
	 */
	#define LOG_CRITICAL(...) ((void)0)
#endif

#ifndef ABORT
	/**
	 * @def ABORT
	 * @brief 디버거 중단점을 발생시킨 뒤 프로세스를 즉시 종료합니다.
	 */
	#define ABORT() \
		do \
		{ \
			__debugbreak(); \
			::exit(1); \
		} while (0)
#endif

#ifndef ASSERT
	/**
	 * @def ASSERT
	 * @brief 조건식이 거짓이면 즉시 프로세스를 중단합니다.
	 */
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
	/**
	 * @def ASSERT_FMT
	 * @brief 조건식이 거짓이면 치명적 오류 로그를 남긴 뒤 프로세스를 중단합니다.
	 */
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
