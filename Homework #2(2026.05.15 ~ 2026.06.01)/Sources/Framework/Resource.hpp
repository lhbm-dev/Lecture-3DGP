/**
 * @file
 * @brief 리소스 파일 경로 관리와 로드 수명 인터페이스를 선언합니다.
 */

#pragma once

#include <string>

namespace TUK
{
	/**
	 * @class Resource
	 * @brief 리소스의 파일 경로와 로드 인터페이스를 제공합니다.
	 */
	class Resource
	{
	public:
		Resource() = default;
		virtual ~Resource() = default;

		Resource(const Resource&) = delete;
		Resource& operator=(const Resource&) = delete;

		/**
		 * @brief 리소스가 가리키는 파일을 읽어 사용할 상태로 준비합니다.
		 * @return 리소스를 읽어 사용할 수 있으면 true
		 */
		virtual bool Load() = 0;

		/**
		 * @brief 로드한 리소스 데이터를 해제합니다.
		 */
		virtual void Unload() = 0;

		/**
		 * @brief 경로를 반환합니다.
		 * @return 경로 참조
		 */
		[[nodiscard]] const std::wstring& GetPath() const noexcept;

		/**
		 * @brief 경로를 지정합니다.
		 * @param newPath 설정할 리소스 파일 경로
		 */
		void SetPath(std::wstring_view newPath);

		/**
		 * @brief 리소스 이름을 반환합니다.
		 * @return 리소스 이름에 대한 참조
		 */
		[[nodiscard]] const std::wstring& GetName() const noexcept;

		/**
		 * @brief 이름을 지정합니다.
		 * @param newName 설정할 리소스 이름
		 */
		void SetName(std::wstring_view newName);

	protected:
		/**
		 * @brief 경로.
		 */
		std::wstring path;

		/**
		 * @brief 해당 리소스의 이름.
		 */
		std::wstring name;
	};
}
