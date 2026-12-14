#pragma once

#include <bit>

#include "Types.hpp"

namespace TUK
{
	/**
	 * @class BinaryReader
	 * @brief 바이너리 파일의 남은 범위와 할당 한도를 추적하며 기본 값과 문자열을 안전하게 읽는 기능을 제공합니다.
	 */
	class BinaryReader final
	{
	public:
		/**
		 * @brief 가변 길이 데이터를 읽을 때 허용하는 총 메모리 할당 한도.
		 */
		static constexpr USize MAX_BYTES = 512 * 1024 * 1024;

		/**
		 * @brief 읽을 수 있는 개별 문자열 길이 또는 컨테이너 요소 개수의 상한.
		 */
		static constexpr U32 MAX_ELEMENTS = 16 * 1024 * 1024;

		/**
		 * @brief 중첩된 데이터를 읽을 때 허용하는 최대 깊이.
		 */
		static constexpr U32 MAX_DEPTH = 128;

		/**
		 * @brief 지정한 입력 파일 스트림을 대상으로 크기와 읽기 범위를 초기화합니다.
		 * @param[in,out] inputStream 바이너리 데이터를 읽을 입력 파일 스트림
		 */
		explicit BinaryReader(std::ifstream& inputStream) noexcept;
		~BinaryReader() noexcept = default;

		BinaryReader(const BinaryReader&) = delete;
		BinaryReader& operator=(const BinaryReader&) = delete;

		BinaryReader(BinaryReader&&) = delete;
		BinaryReader& operator=(BinaryReader&&) = delete;

		/**
		 * @brief 지정한 변수에 파일에서 읽은 정수 또는 실수를 저장합니다.
		 * @tparam T 읽을 정수 또는 실수의 형식
		 * @param[out] value 읽은 수를 저장할 변수
		 * @return 정수 또는 유한한 실숫값의 읽기 성공 여부
		 */
		template <class T>
		requires((std::integral<T> && !std::same_as<T, bool>) || std::floating_point<T>)
		[[nodiscard]] bool Read(T& value);

		/**
		 * @brief 파일에 한 바이트로 기록된 논리값을 읽습니다.
		 * @param[out] value 읽은 논리값을 저장할 변수
		 * @return 0 또는 1로 기록된 논리값의 읽기 성공 여부
		 */
		[[nodiscard]] bool Read(bool& value);

		/**
		 * @brief 길이가 앞에 기록된 UTF-8 문자열을 읽습니다.
		 * @param[out] value 읽은 문자열을 저장할 변수
		 * @return 길이와 본문을 포함한 문자열의 읽기 및 유효성 검사 성공 여부
		 */
		[[nodiscard]] bool Read(std::string& value);

		/**
		 * @brief 고정 크기 배열의 요소를 파일에서 순서대로 읽습니다.
		 * @tparam T 배열 요소의 형식
		 * @tparam N 읽을 배열 요소 수
		 * @param[out] values 읽은 요소를 저장할 배열
		 * @return 배열 요소 전체의 읽기 성공 여부
		 */
		template <class T, USize N>
		[[nodiscard]] bool Read(std::array<T, N>& values);

		/**
		 * @brief 지정한 변수에 파일에서 값을 인자 순서대로 읽어 저장합니다.
		 * @tparam T 첫 번째 값의 형식
		 * @tparam TRest 나머지 값의 형식
		 * @param[out] first 첫 번째 값을 저장할 변수
		 * @param[out] rest 나머지 값을 순서대로 저장할 변수
		 * @return 지정한 값 전체의 읽기 성공 여부
		 */
		template <class T, class... TRest>
		[[nodiscard]] bool Read(T& first, TRest&... rest);

		/**
		 * @brief 파일에 남은 바이트 수를 기준으로 요소 개수가 유효한지 검사합니다.
		 * @param[out] count 검증할 요소 개수를 받을 위치
		 * @param[in] elementSize 요소 하나의 최소 바이트 크기
		 * @return 읽기와 범위 검증을 모두 통과했는지 여부
		 */
		[[nodiscard]] bool ReadCount(I32& count, USize elementSize);

		/**
		 * @brief 입력 파일을 오류 없이 끝까지 읽었는지 확인합니다.
		 * @return 스트림이 정상인 상태에서 파일 끝에 도달했는지 여부
		 */
		[[nodiscard]] bool IsAtEnd() const noexcept;

	private:
		/**
		 * @brief 지정한 크기만큼 읽어 지정한 버퍼에 저장합니다.
		 * @param[out] destination 지정한 바이트 수를 저장할 출력 버퍼
		 * @param[in] size 입력 파일에서 읽을 바이트 수
		 * @return 지정한 바이트 수의 읽기 성공 여부
		 */
		[[nodiscard]] bool ReadBytes(char* destination, USize size);

		/**
		 * @brief 지정한 문자열에 널 문자가 없고 UTF-8 인코딩이 올바른지 확인합니다.
		 * @param[in] text 널 문자 포함 여부와 UTF-8 인코딩을 검사할 문자열
		 * @return 널 문자가 없는 유효한 UTF-8 바이트열인지 여부
		 */
		[[nodiscard]] static bool IsValidText(std::string_view text) noexcept;

		/**
		 * @brief 바이너리 데이터를 읽을 입력 파일.
		 */
		std::ifstream& file;

		/**
		 * @brief 입력 파일에서 아직 읽지 않은 바이트 수.
		 */
		USize remainingBytes = 0;

		/**
		 * @brief 가변 길이 데이터를 읽는 데 남은 메모리 할당 한도.
		 */
		USize allocationBudget = MAX_BYTES;
	};

	inline BinaryReader::BinaryReader(std::ifstream& inputStream) noexcept
		: file(inputStream)
	{
		if (!inputStream)
		{
			return;
		}

		inputStream.seekg(0, std::ios::end);
		const auto size = inputStream.tellg();
		if (size <= 0 || size > static_cast<std::streamoff>(MAX_BYTES))
		{
			inputStream.setstate(std::ios::failbit);
			return;
		}

		remainingBytes = static_cast<USize>(size);
		inputStream.seekg(0);
	}

	template <class T>
	requires((std::integral<T> && !std::same_as<T, bool>) || std::floating_point<T>) bool BinaryReader::Read(T& value)
	{
		std::array<char, sizeof(T)> encoded{};
		if (!ReadBytes(encoded.data(), encoded.size()))
		{
			return false;
		}

		if constexpr (std::endian::native == std::endian::big)
		{
			std::ranges::reverse(encoded);
		}

		value = std::bit_cast<T>(encoded);
		if constexpr (std::floating_point<T>)
		{
			return std::isfinite(value);
		}

		return true;
	}

	inline bool BinaryReader::Read(bool& value)
	{
		U8 encoded = 0;
		if (!Read(encoded) || encoded > 1)
		{
			return false;
		}

		value = encoded != 0;
		return true;
	}

	inline bool BinaryReader::Read(std::string& value)
	{
		U32  length = 0;
		bool complete = false;
		for (U32 i = 0; i < 5; ++i)
		{
			U8 encoded = 0;
			if (!Read(encoded) || (i == 4 && encoded > 7))
			{
				return false;
			}

			length |= static_cast<U32>(encoded & 0x7F) << (i * 7);
			if ((encoded & 0x80) == 0)
			{
				complete = true;
				break;
			}
		}

		if (!complete || length > MAX_ELEMENTS || length > remainingBytes || length > allocationBudget)
		{
			return false;
		}

		allocationBudget -= length;
		value.resize(length);

		return ReadBytes(value.data(), length) && IsValidText(value);
	}

	template <class T, USize N>
	bool BinaryReader::Read(std::array<T, N>& values)
	{
		for (T& value : values)
		{
			if (!Read(value))
			{
				return false;
			}
		}

		return true;
	}

	template <class T, class... TRest>
	bool BinaryReader::Read(T& first, TRest&... rest)
	{
		return Read(first) && (Read(rest) && ...);
	}

	inline bool BinaryReader::ReadCount(I32& count, USize elementSize)
	{
		if (!Read(count) || count < 0 || static_cast<U32>(count) > MAX_ELEMENTS ||
			static_cast<USize>(count) > remainingBytes || elementSize == 0 ||
			static_cast<USize>(count) > allocationBudget / elementSize)
		{
			return false;
		}

		allocationBudget -= static_cast<USize>(count) * elementSize;
		return true;
	}

	inline bool BinaryReader::IsAtEnd() const noexcept
	{
		return file.good() && remainingBytes == 0;
	}

	inline bool BinaryReader::ReadBytes(char* destination, USize size)
	{
		if (!file || size > remainingBytes || !file.read(destination, static_cast<std::streamsize>(size)))
		{
			return false;
		}

		remainingBytes -= size;
		return true;
	}

	inline bool BinaryReader::IsValidText(std::string_view text) noexcept
	{
		for (USize i = 0; i < text.size();)
		{
			const auto first = static_cast<U8>(text[i++]);
			if (first == 0)
			{
				return false;
			}

			if (first < 0x80)
			{
				continue;
			}

			U32   codepoint = 0;
			U32   minimum = 0;
			USize continuationCount = 0;
			if (first >= 0xC2 && first <= 0xDF)
			{
				codepoint = first & 0x1F;
				minimum = 0x80;
				continuationCount = 1;
			}
			else if (first >= 0xE0 && first <= 0xEF)
			{
				codepoint = first & 0x0F;
				minimum = 0x800;
				continuationCount = 2;
			}
			else if (first >= 0xF0 && first <= 0xF4)
			{
				codepoint = first & 0x07;
				minimum = 0x10000;
				continuationCount = 3;
			}
			else
			{
				return false;
			}

			if (continuationCount > text.size() - i)
			{
				return false;
			}

			for (USize j = 0; j < continuationCount; ++j)
			{
				const auto next = static_cast<U8>(text[i++]);
				if ((next & 0xC0) != 0x80)
				{
					return false;
				}

				codepoint = (codepoint << 6) | (next & 0x3F);
			}

			if (codepoint < minimum || codepoint > 0x10FFFF || (codepoint >= 0xD800 && codepoint <= 0xDFFF))
			{
				return false;
			}
		}

		return true;
	}
}
