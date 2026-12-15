/**
 * @file
 * @brief 첫 번째 스테이지 장면의 맵 로드와 플레이 구성을 선언합니다.
 */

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
	 * @param mapPath 불러올 바이너리 맵 파일 경로
	 */
	void BuildSceneObjects(std::wstring_view mapPath);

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
};
