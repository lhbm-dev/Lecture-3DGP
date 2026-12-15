/**
 * @file
 * @brief 리소스 베이스 클래스와 파일 직렬화 보조 인터페이스를 선언합니다.
 */

#pragma once

#include <fstream>
#include <string>
#include <string_view>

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
		 * @brief 리소스 이름을 지정합니다.
		 * @param newName 설정할 리소스 이름
		 */
		void SetName(std::wstring_view newName);

	protected:
		/**
		 * @brief 파일 스트림의 다음 토큰이 예상 태그와 일치하는지 확인합니다.
		 * @param[in,out] file 읽을 입력 파일 스트림
		 * @param expectedTag 기대하는 태그 문자열
		 * @return 태그가 일치하면 true, 아니면 false
		 */
		[[nodiscard]] bool HasTag(std::ifstream& file, std::string_view expectedTag) const;

		/**
		 * @brief 파일 스트림에서 태그 문자열을 읽습니다.
		 * @param[in,out] file 읽을 입력 파일 스트림
		 * @return 파일 스트림에서 읽은 태그 문자열
		 */
		[[nodiscard]] std::string ReadTag(std::ifstream& file) const;

		/**
		 * @brief 파일 스트림에서 길이 접두사로 저장된 문자열을 읽습니다.
		 * @param[in,out] file 읽을 입력 파일 스트림
		 * @return 파일 스트림에서 읽은 문자열
		 */
		[[nodiscard]] std::wstring ReadString(std::ifstream& file) const;

		/**
		 * @brief 파일 스트림에서 현재 줄의 나머지 문자열을 읽습니다.
		 * @param[in,out] file 읽을 입력 파일 스트림
		 * @return 파일 스트림에서 읽은 나머지 문자열
		 */
		[[nodiscard]] std::wstring ReadRemainingString(std::ifstream& file) const;

		/**
		 * @brief 파일 스트림에서 지정한 타입의 이진 값을 읽습니다.
		 * @tparam TValue 읽을 값의 타입
		 * @param[in,out] file 읽을 입력 파일 스트림
		 * @param[out] value 읽은 값을 저장할 대상
		 * @return 값 읽기에 성공하면 true, 아니면 false
		 */
		template <class TValue>
		bool ReadValue(std::ifstream& file, TValue& value) const;

		/**
		 * @brief 경로.
		 */
		std::wstring path;

		/**
		 * @brief 해당 리소스의 이름.
		 */
		std::wstring name;
	};

	template <class TValue>
	inline bool Resource::ReadValue(std::ifstream& file, TValue& value) const
	{
		return static_cast<bool>(file.read(reinterpret_cast<char*>(&value), sizeof(TValue)));
	}
}
