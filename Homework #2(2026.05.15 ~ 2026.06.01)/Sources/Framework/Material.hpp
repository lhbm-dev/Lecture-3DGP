#pragma once

#include <string_view>

#include "ColorRGBA.hpp"
#include "Resource.hpp"

namespace TUK
{
	class Shader;

	/**
	 * @class Material
	 * @brief 메쉬를 렌더링할 때 사용하는 셰이더와 머터리얼 값을 관리합니다.
	 */
	class Material final : public Resource
	{
	public:
		Material() = default;
		~Material() override = default;

		/**
		 * @brief `Material`를 로드합니다.
		 * @return 입력에서 머티리얼 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief `Material`를 언로드합니다.
		 */
		void Unload() override;

		/**
		 * @brief 셰이더를 반환합니다.
		 * @return 셰이더 포인터
		 */
		[[nodiscard]] Shader* GetShader() const;

		/**
		 * @brief 셰이더를 지정합니다.
		 * @param newShader 셰이더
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
		 * @brief 태그를 읽습니다.
		 * @param newFile 파일
		 * @param[in] expectedTag 예상 태그
		 * @return 파일에서 읽은 태그와 지정한 태그의 일치 여부
		 */
		bool ReadTag(std::ifstream& newFile, const std::string& expectedTag);

		/**
		 * @brief `String`를 읽습니다.
		 * @param newFile 파일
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
