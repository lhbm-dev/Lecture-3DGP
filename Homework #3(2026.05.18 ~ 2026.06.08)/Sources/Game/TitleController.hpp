#pragma once

#include <random>
#include <string>
#include <string_view>

#include "Framework/Framework.hpp"

/**
 * @class TitleController
 * @brief 타이틀 화면의 조작과 다음 화면 진입을 처리합니다.
 */
class TitleController final : public TUK::Component
{
public:
	TitleController() = default;
	~TitleController() override = default;

	/**
	 * @brief 제목 로고 객체를 지정합니다.
	 * @param newTitleLogoObject 제목 로고 객체
	 */
	void SetTitleLogoObject(TUK::GameObject* newTitleLogoObject) noexcept;

	/**
	 * @brief 이름 객체를 지정합니다.
	 * @param newNameObject 이름 객체
	 */
	void SetNameObject(TUK::GameObject* newNameObject) noexcept;

	/**
	 * @brief 튜토리얼 버튼 객체를 지정합니다.
	 * @param newTutorialButtonObject 튜토리얼 버튼 객체
	 */
	void SetTutorialButtonObject(TUK::GameObject* newTutorialButtonObject) noexcept;

	/**
	 * @brief 레벨 1 버튼 객체를 지정합니다.
	 * @param newLevel1ButtonObject 레벨 1 버튼 객체
	 */
	void SetLevel1ButtonObject(TUK::GameObject* newLevel1ButtonObject) noexcept;

	/**
	 * @brief 레벨 2 버튼 객체를 지정합니다.
	 * @param newLevel2ButtonObject 레벨 2 버튼 객체
	 */
	void SetLevel2ButtonObject(TUK::GameObject* newLevel2ButtonObject) noexcept;

	/**
	 * @brief 레벨 3 버튼 객체를 지정합니다.
	 * @param newLevel3ButtonObject 레벨 3 버튼 객체
	 */
	void SetLevel3ButtonObject(TUK::GameObject* newLevel3ButtonObject) noexcept;

	/**
	 * @brief 시작 버튼 객체를 지정합니다.
	 * @param newStartButtonObject 시작 버튼 객체
	 */
	void SetStartButtonObject(TUK::GameObject* newStartButtonObject) noexcept;

	/**
	 * @brief 끝 버튼 객체를 지정합니다.
	 * @param newEndButtonObject 끝 버튼 객체
	 */
	void SetEndButtonObject(TUK::GameObject* newEndButtonObject) noexcept;

protected:
	/**
	 * @brief 해당 컴포넌트의 첫 일반 갱신 직전에 호출됩니다.
	 */
	void OnStart() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

private:
	/**
	 * @brief 제목 로고 회전을 갱신합니다.
	 */
	void UpdateTitleLogoRotation();

	/**
	 * @brief 메뉴 버튼을 표시합니다.
	 */
	void RevealMenuButtons();

	/**
	 * @brief 메뉴 버튼을 숨깁니다.
	 */
	void HideMenuButtons();

	/**
	 * @brief `ExplodeTitleLogo`를 처리합니다.
	 */
	void ExplodeTitleLogo();

	/**
	 * @brief 레벨을 선택합니다.
	 * @param sceneName 장면 이름
	 * @param buttonObject 버튼 객체
	 */
	void SelectLevel(std::wstring_view sceneName, TUK::GameObject* buttonObject);

private:
	/**
	 * @brief 제목 로고 객체.
	 */
	TUK::GameObject* titleLogoObject{ nullptr };

	/**
	 * @brief 이름 객체.
	 */
	TUK::GameObject* nameObject{ nullptr };

	/**
	 * @brief 튜토리얼 버튼 객체.
	 */
	TUK::GameObject* tutorialButtonObject{ nullptr };

	/**
	 * @brief 레벨 1 버튼 객체.
	 */
	TUK::GameObject* level1ButtonObject{ nullptr };

	/**
	 * @brief 레벨 2 버튼 객체.
	 */
	TUK::GameObject* level2ButtonObject{ nullptr };

	/**
	 * @brief 레벨 3 버튼 객체.
	 */
	TUK::GameObject* level3ButtonObject{ nullptr };

	/**
	 * @brief 시작 버튼 객체.
	 */
	TUK::GameObject* startButtonObject{ nullptr };

	/**
	 * @brief 끝 버튼 객체.
	 */
	TUK::GameObject* endButtonObject{ nullptr };

	/**
	 * @brief 메뉴 표시 여부.
	 */
	bool isMenuVisible{ false };

	/**
	 * @brief 선택된 장면 이름.
	 */
	std::wstring selectedSceneName{ L"" };

	/**
	 * @brief 난수 엔진.
	 */
	std::mt19937 randomEngine{ std::random_device{}() };
};
