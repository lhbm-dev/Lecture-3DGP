/**
 * @file
 * @brief 메시 렌더링에 적용할 셰이더와 표면 속성을 관리하는 머티리얼 클래스를 선언합니다.
 */

#pragma once

#include <string_view>

#include "ColorRGBA.hpp"
#include "Resource.hpp"

namespace TUK
{
	class Shader;

	/**
	 * @class Material
	 * @brief 메시를 렌더링할 때 사용하는 셰이더와 머티리얼 값을 관리합니다.
	 */
	class Material final : public Resource
	{
	public:
		Material() = default;
		~Material() override = default;

		/**
		 * @brief 머티리얼 파일에서 셰이더 경로와 색상 속성을 불러옵니다.
		 * @return 입력에서 머티리얼 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief 로드한 머티리얼 속성과 셰이더 참조를 초기화합니다.
		 */
		void Unload() override;

		/**
		 * @brief 셰이더를 반환합니다.
		 * @return 셰이더 포인터
		 */
		[[nodiscard]] Shader* GetShader() const;

		/**
		 * @brief 셰이더를 지정합니다.
		 * @param[in] newShader 렌더링에 사용할 셰이더
		 */
		void SetShader(Shader* newShader);

		/**
		 * @brief 색상을 반환합니다.
		 * @return 색상 참조
		 */
		[[nodiscard]] const ColorRGBA& GetColor() const;

		/**
		 * @brief 색상을 지정합니다.
		 * @param[in] newColor 색상
		 */
		void SetColor(const ColorRGBA& newColor);

	private:
		/**
		 * @brief 파일 스트림의 다음 토큰이 예상 태그와 일치하는지 확인합니다.
		 * @param[in,out] newFile 읽을 입력 파일 스트림
		 * @param[in] expectedTag 기대하는 태그 문자열
		 * @return 파일에서 읽은 태그와 지정한 태그의 일치 여부
		 */
		bool ReadTag(std::ifstream& newFile, const std::string& expectedTag);

		/**
		 * @brief 파일 스트림에서 길이 접두사로 저장된 문자열을 읽습니다.
		 * @param[in,out] newFile 읽을 입력 파일 스트림
		 * @return 파일의 현재 위치에서 읽은 문자열
		 */
		std::wstring ReadString(std::ifstream& newFile);

		/**
		 * @brief 셰이더.
		 */
		Shader* shader{ nullptr };

		/**
		 * @brief 색상.
		 */
		ColorRGBA color{ 1.0f, 1.0f, 1.0f, 1.0f };
	};
}
