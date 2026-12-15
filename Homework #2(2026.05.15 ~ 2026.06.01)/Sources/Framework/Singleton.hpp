/**
 * @file
 * @brief 파생 형식의 단일 공유 인스턴스 접근을 제공하는 싱글턴 템플릿을 선언합니다.
 */

#pragma once

namespace TUK
{
	/**
	 * @class Singleton
	 * @brief 파생 형식의 공유 인스턴스 접근을 제공합니다.
	 */
	template <class TInstance>
	class Singleton
	{
	protected:
		Singleton() = default;
		virtual ~Singleton() = default;

		Singleton(const Singleton&) = delete;
		Singleton& operator=(const Singleton&) = delete;

		Singleton(Singleton&&) = delete;
		Singleton& operator=(Singleton&&) = delete;

	public:
		/**
		 * @brief 인스턴스를 반환합니다.
		 * @return 인스턴스 참조
		 */
		[[nodiscard]] static TInstance& GetInstance();
	};

	template <class TInstance>
	TInstance& Singleton<TInstance>::GetInstance()
	{
		static TInstance* instance = new TInstance();
		return *instance;
	}
}
