/**
 * @file
 * @brief 스테이지 결과 화면의 공통 카메라, UI 및 타이틀 복귀 입력 구성 인터페이스를 선언합니다.
 */

#pragma once

#include <string_view>

#include "Framework/Actors.hpp"
#include "Framework/Platform.hpp"

/**
 * @class World_ResultBase
 * @brief 스테이지 결과 화면의 공통 카메라, UI 및 타이틀 복귀 입력 구성 기능을 제공합니다.
 */
class World_ResultBase : public TUK::WorldBase
{
protected:
	/**
	 * @struct ResultScreenSpec
	 * @brief 결과 화면별 제목 문구와 식별 정보를 정의합니다.
	 */
	struct ResultScreenSpec final
	{
		/**
		 * @brief 결과 제목 텍스트 액터의 이름.
		 */
		std::string_view titleActorName;

		/**
		 * @brief 결과 화면 중앙에 표시할 제목 문자열.
		 */
		std::string_view titleText;

		/**
		 * @brief 디스플레이가 없을 때 출력할 진단 메시지.
		 */
		std::string_view missingDisplayMessage;
	};

	/**
	 * @brief 해당 결과 화면에 들어갈 때 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnEnter(TUK::SystemContext& context) final;

	/**
	 * @brief 해당 결과 화면을 벗어날 때 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnExit(TUK::SystemContext& context) final;

	/**
	 * @brief 파생 결과 화면이 표시할 제목과 진단 문구 구성을 반환합니다.
	 * @return 결과 화면 표시 정보
	 */
	[[nodiscard]] virtual ResultScreenSpec GetResultScreenSpec() const noexcept = 0;

private:
	/**
	 * @brief 결과 화면을 나갈 때 메뉴 복귀 입력 콜백을 해제하는 데 사용할 식별자.
	 */
	TUK::InputAction::ActionCallback::ListenerId returnListenerId = -1;
};
