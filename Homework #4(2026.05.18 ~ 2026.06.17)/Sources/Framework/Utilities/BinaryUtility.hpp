/**
 * @file
 * @brief 바이너리 직렬화·역직렬화 개념과 공용 유틸리티 함수를 선언합니다.
 */

#pragma once

#include <array>
#include <bit>
#include <concepts>
#include <cstring>
#include <istream>
#include <limits>
#include <ostream>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @brief 바이너리 직렬화 및 역직렬화가 가능한 스칼라 형식 개념을 정의합니다.
	 * @tparam TValue 검사할 값 형식
	 */
	template <class TValue>
	concept BinaryScalar = (std::integral<TValue> && !std::same_as<TValue, bool>) || std::floating_point<TValue>;

	/**
	 * @brief 문자열로 바이너리 직렬화할 수 있는 객체 형식 개념을 정의합니다.
	 * @tparam TObject 검사할 객체 형식
	 */
	template <class TObject>
	concept Serializable = requires(const TObject& object) {
		{ object.Serialize() } -> std::same_as<std::string>;
	};

	/**
	 * @brief 문자열 뷰에서 바이너리 역직렬화할 수 있는 객체 형식 개념을 정의합니다.
	 * @tparam TObject 검사할 객체 형식
	 */
	template <class TObject>
	concept Deserializable = requires(TObject& object, std::string_view text) {
		{ object.Deserialize(text) } -> std::same_as<bool>;
	};

	namespace BinaryUtility
	{
		/**
		 * @brief 스칼라 값을 원시 바이트 문자열로 변환합니다.
		 * @tparam TValue 변환할 스칼라 형식
		 * @param[in] value 변환할 스칼라 값
		 * @return 원시 바이트가 담긴 문자열
		 */
		template <BinaryScalar TValue>
		[[nodiscard]] std::string ToBin(const TValue& value)
		{
			return std::string(reinterpret_cast<const char*>(&value), sizeof(TValue));
		}

		/**
		 * @brief 바이트 문자열에서 스칼라 값을 복원합니다.
		 * @tparam TValue 복원할 스칼라 형식
		 * @param[in] text 원시 바이트가 담긴 문자열 뷰
		 * @return 복원된 스칼라 값 (길이가 일치하지 않으면 기본값)
		 */
		template <BinaryScalar TValue>
		[[nodiscard]] TValue FromBin(std::string_view text) noexcept
		{
			if (text.size() != sizeof(TValue))
			{
				return {};
			}

			std::array<Byte, sizeof(TValue)> bytes{};
			std::memcpy(bytes.data(), text.data(), sizeof(TValue));
			return std::bit_cast<TValue>(bytes);
		}

		/**
		 * @brief 직렬화 가능한 객체를 바이트 문자열로 변환합니다.
		 * @tparam TObject 직렬화할 객체 형식
		 * @param[in] object 직렬화할 객체
		 * @return 직렬화된 바이트 문자열
		 */
		template <Serializable TObject>
		[[nodiscard]] std::string ToBin(const TObject& object)
		{
			return object.Serialize();
		}

		/**
		 * @brief 바이트 문자열에서 역직렬화 가능한 객체를 복원합니다.
		 * @tparam TObject 역직렬화할 객체 형식
		 * @param[in] text 직렬화된 바이트가 담긴 문자열 뷰
		 * @return 복원된 객체 (역직렬화에 실패하면 기본 생성 객체)
		 */
		template <Deserializable TObject>
		[[nodiscard]] TObject FromBin(std::string_view text)
		{
			TObject object{};
			if (object.Deserialize(text))
			{
				return object;
			}

			return {};
		}

		/**
		 * @brief 스칼라 값을 출력 스트림에 원시 바이트로 기록합니다.
		 * @tparam TValue 기록할 스칼라 형식
		 * @param[in,out] stream 기록 대상 출력 스트림
		 * @param[in] value 기록할 스칼라 값
		 * @return 스트림 기록 성공 여부
		 */
		template <BinaryScalar TValue>
		bool ToBin(std::ostream& stream, const TValue& value)
		{
			stream.write(reinterpret_cast<const char*>(&value), sizeof(TValue));
			return static_cast<bool>(stream);
		}

		/**
		 * @brief 1바이트 길이 접두사를 포함한 문자열을 출력 스트림에 기록합니다.
		 * @param[in,out] stream 기록 대상 출력 스트림
		 * @param[in] text 기록할 문자열 뷰
		 * @return 스트림 기록 성공 여부
		 */
		inline bool ToBin(std::ostream& stream, std::string_view text)
		{
			if (text.size() > (std::numeric_limits<U8>::max)())
			{
				stream.setstate(std::ios::failbit);
				return false;
			}

			if (!ToBin(stream, static_cast<U8>(text.size())))
			{
				return false;
			}

			if (!text.empty())
			{
				stream.write(text.data(), static_cast<std::streamsize>(text.size()));
			}

			return static_cast<bool>(stream);
		}

		/**
		 * @brief 직렬화 가능한 객체를 출력 스트림에 기록합니다.
		 * @tparam TObject 직렬화할 객체 형식
		 * @param[in,out] stream 기록 대상 출력 스트림
		 * @param[in] object 기록할 객체
		 * @return 스트림 기록 성공 여부
		 */
		template <Serializable TObject>
		bool ToBin(std::ostream& stream, const TObject& object)
		{
			const std::string bytes = object.Serialize();
			if (bytes.empty())
			{
				stream.setstate(std::ios::failbit);
				return false;
			}

			stream.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
			return static_cast<bool>(stream);
		}

		/**
		 * @brief 입력 스트림에서 지정한 바이트 버퍼 크기만큼 원시 데이터를 읽습니다.
		 * @param[in,out] stream 읽기 대상 입력 스트림
		 * @param[out] destination 읽은 바이트를 저장할 대상 버퍼
		 * @return 스트림 읽기 성공 여부
		 */
		inline bool FromBin(std::istream& stream, std::span<Byte> destination)
		{
			if (destination.size() > static_cast<USize>((std::numeric_limits<std::streamsize>::max)()))
			{
				stream.setstate(std::ios::failbit);
				return false;
			}

			if (!destination.empty())
			{
				stream.read(
					reinterpret_cast<char*>(destination.data()),
					static_cast<std::streamsize>(destination.size()));
			}

			return static_cast<bool>(stream);
		}

		/**
		 * @brief 입력 스트림에서 스칼라 값을 읽어 출력 변수에 저장합니다.
		 * @tparam TValue 읽을 스칼라 형식
		 * @param[in,out] stream 읽기 대상 입력 스트림
		 * @param[out] value 읽은 값을 저장할 스칼라 변수
		 * @return 스트림 읽기 성공 여부
		 */
		template <BinaryScalar TValue>
		bool FromBin(std::istream& stream, TValue& value)
		{
			std::array<Byte, sizeof(TValue)> bytes{};
			if (!FromBin(stream, bytes))
			{
				value = TValue{};
				return false;
			}

			value = std::bit_cast<TValue>(bytes);
			return true;
		}

		/**
		 * @brief 입력 스트림에서 스칼라 값을 읽어 반환합니다.
		 * @tparam TValue 읽을 스칼라 형식
		 * @param[in,out] stream 읽기 대상 입력 스트림
		 * @return 읽은 스칼라 값 (읽기에 실패하면 기본값)
		 */
		template <BinaryScalar TValue>
		[[nodiscard]] TValue FromBin(std::istream& stream)
		{
			TValue value{};
			FromBin(stream, value);
			return value;
		}

		/**
		 * @brief 입력 스트림에서 1바이트 길이 접두사를 가진 문자열을 읽습니다.
		 * @param[in,out] stream 읽기 대상 입력 스트림
		 * @param[out] text 읽은 문자열을 저장할 출력 문자열
		 * @return 스트림 읽기 성공 여부
		 */
		inline bool FromBin(std::istream& stream, std::string& text)
		{
			U8 length = 0;
			if (!FromBin(stream, length))
			{
				text.clear();
				return false;
			}

			text.assign(length, '\0');
			return FromBin(stream, std::as_writable_bytes(std::span<char>(text)));
		}

		/**
		 * @brief 입력 스트림에서 1바이트 길이 접두사를 가진 문자열을 읽어 반환합니다.
		 * @tparam TString 반환할 문자열 형식 (`std::string`)
		 * @param[in,out] stream 읽기 대상 입력 스트림
		 * @return 읽은 문자열 (읽기에 실패하면 빈 문자열)
		 */
		template <class TString>
		requires std::same_as<TString, std::string> [[nodiscard]] TString FromBin(std::istream& stream)
		{
			std::string text;
			FromBin(stream, text);
			return text;
		}

		/**
		 * @brief 입력 스트림에서 고정 크기 바이트를 읽어 객체를 역직렬화합니다.
		 * @tparam TObject 역직렬화할 표준 레이아웃 객체 형식
		 * @param[in,out] stream 읽기 대상 입력 스트림
		 * @param[out] object 역직렬화 결과를 저장할 객체
		 * @return 스트림 읽기 및 역직렬화 성공 여부
		 */
		template <Deserializable TObject>
		requires std::is_standard_layout_v<TObject> bool FromBin(std::istream& stream, TObject& object)
		{
			std::array<char, sizeof(TObject)> buffer{};
			if (!FromBin(stream, std::as_writable_bytes(std::span<char>(buffer))))
			{
				object = TObject{};
				return false;
			}

			if (!object.Deserialize(std::string_view(buffer.data(), buffer.size())))
			{
				stream.setstate(std::ios::failbit);
				object = TObject{};
				return false;
			}

			return true;
		}

		/**
		 * @brief 입력 스트림에서 고정 크기 바이트를 읽어 역직렬화된 객체를 반환합니다.
		 * @tparam TObject 역직렬화할 표준 레이아웃 객체 형식
		 * @param[in,out] stream 읽기 대상 입력 스트림
		 * @return 역직렬화된 객체 (실패하면 기본 생성 객체)
		 */
		template <Deserializable TObject>
		requires std::is_standard_layout_v<TObject> [[nodiscard]] TObject FromBin(std::istream& stream)
		{
			TObject object{};
			FromBin(stream, object);
			return object;
		}
	}
}
