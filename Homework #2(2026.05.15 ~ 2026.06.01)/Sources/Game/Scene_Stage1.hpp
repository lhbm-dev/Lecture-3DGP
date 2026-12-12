#pragma once

#include <fstream>
#include <string>
#include <string_view>

#include "Framework/Framework.hpp"

/**
 * @class Scene_Stage1
 * @brief 첫 번째 스테이지의 플레이 요소를 구성합니다.
 */
class Scene_Stage1 final : public TUK::Scene
{
public:
	Scene_Stage1() = default;
	~Scene_Stage1() override = default;

protected:
	/**
	 * @brief 해당 장면을 불러오는 단계에서 호출됩니다.
	 */
	void OnLoad() override;

	/**
	 * @brief 해당 장면을 내리는 단계에서 호출됩니다.
	 */
	void OnUnload() override;

private:
	/**
	 * @brief 장면 객체 목록을 구성합니다.
	 * @param mapPath map 경로
	 */
	void BuildSceneObjects(std::wstring_view mapPath);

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
};
