/**
 * @file
 * @brief 바이너리 파일의 남은 범위와 할당 한도를 추적하며 기본 값과 문자열을 안전하게 읽는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "BinaryReader.hpp"

namespace TUK
{
	BinaryReader::BinaryReader(std::ifstream& inputStream) noexcept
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

	bool BinaryReader::Read(bool& value)
	{
		U8 encoded = 0;
		if (!Read(encoded) || encoded > 1)
		{
			return false;
		}

		value = encoded != 0;
		return true;
	}

	bool BinaryReader::Read(std::string& value)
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

	bool BinaryReader::ReadCount(I32& count, USize elementSize)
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

	bool BinaryReader::ReadBytes(char* destination, USize size)
	{
		if (!file || size > remainingBytes || !file.read(destination, static_cast<std::streamsize>(size)))
		{
			return false;
		}

		remainingBytes -= size;
		return true;
	}

	bool BinaryReader::IsValidText(std::string_view text) noexcept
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
