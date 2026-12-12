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
		 * @return 리소스를 읽어 사용할 수 있으면 참
		 */
		virtual bool Load() = 0;

		/**
		 * @brief `Resource`를 언로드합니다.
		 */
		virtual void Unload() = 0;

		/**
		 * @brief 경로를 반환합니다.
		 * @return 경로 참조
		 */
		[[nodiscard]] const std::wstring& GetPath() const noexcept;

		/**
		 * @brief 경로를 지정합니다.
		 * @param newPath 경로
		 */
		void SetPath(std::wstring_view newPath);

		/**
		 * @brief 해당 리소스의 이름을 반환합니다.
		 * @return 해당 리소스의 이름에 대한 참조
		 */
		[[nodiscard]] const std::wstring& GetName() const noexcept;

		/**
		 * @brief 이름을 지정합니다.
		 * @param newName 이름
		 */
		void SetName(std::wstring_view newName);

	protected:
		/**
		 * @brief 태그 포함 여부를 확인합니다.
		 * @param file 파일
		 * @param expectedTag 예상 태그
		 * @return 조건이 충족되거나 작업이 성공하면 참, 아니면 거짓
		 */
		[[nodiscard]] bool HasTag(std::ifstream& file, std::string_view expectedTag) const;

		/**
		 * @brief 태그를 읽습니다.
		 * @param file 파일
		 * @return 연산 또는 조회 결과
		 */
		[[nodiscard]] std::string ReadTag(std::ifstream& file) const;

		/**
		 * @brief `String`를 읽습니다.
		 * @param file 파일
		 * @return 연산 또는 조회 결과
		 */
		[[nodiscard]] std::wstring ReadString(std::ifstream& file) const;

		/**
		 * @brief `RemainingString`를 읽습니다.
		 * @param file 파일
		 * @return 연산 또는 조회 결과
		 */
		[[nodiscard]] std::wstring ReadRemainingString(std::ifstream& file) const;

		/**
		 * @brief 값을 읽습니다.
		 * @tparam TValue 처리할 값의 타입
		 * @param file 파일
		 * @param value 값
		 * @return 조건이 충족되거나 작업이 성공하면 참, 아니면 거짓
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
