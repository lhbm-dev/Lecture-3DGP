/**
 * @file
 * @brief 과제의 모든 스테이지와 게임 플레이 규칙을 구현하는 `World_Stage` 클래스를 선언합니다.
 */

#pragma once

#include <chrono>
#include <cstddef>
#include <optional>
#include <string_view>
#include <vector>

#include "Framework/Core.hpp"
#include "Framework/Entities.hpp"
#include "Framework/Math.hpp"

namespace TUK
{
	class AssetSubsystem;
	class Entity;
	class InputProvider;
	class InputSubsystem;
	class MaterialAsset;
	class MeshRenderer;
	class Transform;
}

/**
 * @enum Stage
 * @brief 시작 화면, 메뉴, 튜토리얼 및 레벨의 등록 순서를 정의합니다.
 */
enum class Stage
{
	/**
	 * @brief 시작 화면을 의미합니다.
	 */
	TITLE,

	/**
	 * @brief 레벨 선택 화면을 의미합니다.
	 */
	MENU,

	/**
	 * @brief 조작 안내 레벨을 의미합니다.
	 */
	TUTORIAL,

	/**
	 * @brief 첫 번째 플레이 레벨을 의미합니다.
	 */
	LEVEL_1,

	/**
	 * @brief 두 번째 플레이 레벨을 의미합니다.
	 */
	LEVEL_2,

	/**
	 * @brief 세 번째 플레이 레벨을 의미합니다.
	 */
	LEVEL_3
};

/**
 * @class World_Stage
 * @brief 과제의 텍스처 없는 3차원 씬과 게임 규칙을 제공합니다.
 */
class World_Stage final : public TUK::World
{
public:
	/**
	 * @brief 실행할 스테이지 단계를 지정해 월드 인스턴스를 초기화합니다.
	 * @param[in] stage 해당 월드가 담당할 스테이지 단계
	 */
	explicit World_Stage(Stage stage) noexcept;

	/**
	 * @brief 해당 월드에 들어갈 때 호출됩니다.
	 */
	void OnEnter() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

	/**
	 * @brief 해당 월드를 벗어날 때 호출됩니다.
	 */
	void OnExit() override;

private:
	/**
	 * @brief 3차원 공간 좌표를 나타내는 벡터 타입을 정의합니다.
	 */
	using Point = TUK::Vector3D<TUK::F32>;

	/**
	 * @enum MenuAction
	 * @brief 메뉴에서 실행할 선택, 시작 또는 종료 동작을 정의합니다.
	 */
	enum class MenuAction
	{
		/**
		 * @brief 진입할 레벨 선택을 의미합니다.
		 */
		SELECT,

		/**
		 * @brief 선택한 레벨 시작을 의미합니다.
		 */
		START,

		/**
		 * @brief 프로그램 종료를 의미합니다.
		 */
		EXIT
	};

	/**
	 * @struct MenuChoice
	 * @brief 메뉴 항목의 선택 동작과 연결할 레벨 정보를 정의합니다.
	 */
	struct MenuChoice
	{
		/**
		 * @brief 메뉴 항목을 표현하는 3차원 텍스트 엔티티 포인터.
		 */
		TUK::Entity* entity;

		/**
		 * @brief 선택 판정용 경계 상자의 반폭 벡터.
		 */
		Point halfExtents;

		/**
		 * @brief 선택 시 수행할 메뉴 동작 종류.
		 */
		MenuAction action;

		/**
		 * @brief 선택 동작 시 전환할 목적지 스테이지.
		 */
		Stage destination;
	};

	/**
	 * @struct Enemy
	 * @brief 스테이지에서 갱신하는 적 객체의 상태를 정의합니다.
	 */
	struct Enemy
	{
		/**
		 * @brief 적 모델을 포함하는 엔티티 포인터.
		 */
		TUK::Entity* entity;

		/**
		 * @brief 적의 기준 월드 위치.
		 */
		Point position;

		/**
		 * @brief 다음 발사까지 남은 대기 시간.
		 */
		TUK::F32 cooldown;
	};

	/**
	 * @struct MovingObject
	 * @brief 스테이지에서 위치와 이동을 갱신할 객체 정보를 정의합니다.
	 */
	struct MovingObject
	{
		/**
		 * @brief 이동하는 객체의 엔티티 포인터.
		 */
		TUK::Entity* entity;

		/**
		 * @brief 초당 이동 속도 벡터.
		 */
		Point velocity;

		/**
		 * @brief 소멸까지 남은 수명 시간.
		 */
		TUK::F32 timeLeft;

		/**
		 * @brief 발사체가 플레이어를 표적으로 삼는지 여부.
		 */
		bool targetsPlayer;
	};

	/**
	 * @brief 시작 화면으로 전환하고 표시할 객체를 준비합니다.
	 */
	void EnterTitle();

	/**
	 * @brief 메뉴 화면으로 전환하고 선택 항목을 준비합니다.
	 */
	void EnterMenu();

	/**
	 * @brief 선택한 레벨로 전환합니다.
	 */
	void EnterLevel();

	/**
	 * @brief 현재 입력과 경과 시간을 바탕으로 시작 화면을 갱신합니다.
	 * @param[in] input 시작 화면에서 선택 동작을 읽을 입력 제공자 포인터
	 * @param[in] seconds 이전 화면 갱신 이후 경과한 시간 (초)
	 */
	void UpdateTitle(const TUK::InputProvider* input, TUK::F32 seconds);

	/**
	 * @brief 현재 입력과 경과 시간을 바탕으로 메뉴 화면을 갱신합니다.
	 * @param[in] input 메뉴에서 항목 선택을 판정할 입력 제공자 포인터
	 * @param[in] seconds 이전 메뉴 갱신 이후 경과한 시간 (초)
	 */
	void UpdateMenu(const TUK::InputProvider* input, TUK::F32 seconds);

	/**
	 * @brief 현재 입력과 경과 시간을 바탕으로 플레이 중인 레벨을 갱신합니다.
	 * @param[in] input 레벨에서 플레이어를 조작할 입력 제공자 참조
	 * @param[in] seconds 이전 레벨 갱신 이후 경과한 시간 (초)
	 */
	void UpdateLevel(const TUK::InputProvider& input, TUK::F32 seconds);

	/**
	 * @brief 경과 시간만큼 레벨의 발사체를 이동시키고 충돌과 남은 수명을 확인합니다.
	 * @param[in] seconds 이번 갱신에서 진행할 시간 (초)
	 */
	void UpdateProjectiles(TUK::F32 seconds);

	/**
	 * @brief 경과 시간만큼 레벨의 시각 효과를 진행합니다.
	 * @param[in] seconds 이번 갱신에서 진행할 시간 (초)
	 */
	void UpdateEffects(TUK::F32 seconds);

	/**
	 * @brief 현재 조작 모드와 기체 위치·시야각에 맞춰 카메라 변환을 갱신합니다.
	 */
	void UpdateCamera();

	/**
	 * @brief 방어막 상태에 맞춰 플레이어의 표시 머티리얼을 갱신합니다.
	 */
	void UpdateShield();

	/**
	 * @brief 지정한 위치에 이름 파편 또는 폭발 입자 효과를 생성합니다.
	 * @param[in] position 입자 효과를 생성할 중심 월드 위치
	 * @param[in] title 시작 화면 이름 파편 효과 여부
	 */
	void SpawnBurst(const Point& position, bool title);

	/**
	 * @brief 승리 상태 표시를 활성화하고 카메라 앞에 승리 문구 모델을 배치합니다.
	 */
	void ShowWin();

	/**
	 * @brief 지정한 위치와 방향으로 발사체를 생성해 발사합니다.
	 * @param[in] origin 발사체를 생성할 시작 월드 위치
	 * @param[in] direction 발사체 진행 방향 벡터
	 * @param[in] targetsPlayer 발사체가 플레이어를 표적으로 삼는지 여부
	 */
	void Fire(const Point& origin, const Point& direction, bool targetsPlayer);

	/**
	 * @brief 지정한 스테이지 월드로의 전환을 요청합니다.
	 * @param[in] destination 전환할 목표 스테이지 단계
	 */
	void RequestStage(Stage destination);

	/**
	 * @brief 현재 월드 세션을 종료하고 애플리케이션 종료를 요청합니다.
	 */
	void RequestExit();

	/**
	 * @brief 지정한 모델을 불러와 해당 위치와 크기로 레벨에 배치합니다.
	 * @param[in] asset 불러올 모델 에셋의 이름
	 * @param[in] position 모델을 배치할 월드 위치
	 * @param[in] scale 모델 크기에 적용할 축별 배율
	 * @return 모델이 배치된 엔티티 포인터
	 * @retval nullptr 모델 에셋을 불러올 수 없는 경우
	 */
	[[nodiscard]] TUK::Entity* SpawnModel(std::string_view asset, const Point& position, const Point& scale);

	/**
	 * @brief 마우스 포인터 위치에서 직교 광선과 교차하는 가장 가까운 메뉴 항목 인덱스를 찾습니다.
	 * @param[in] input 마우스 포인터 좌표를 읽을 입력 제공자
	 * @return 가장 가까운 메뉴 항목의 인덱스 (교차하는 항목이 없으면 빈 값)
	 */
	[[nodiscard]] std::optional<TUK::USize> PickMenuChoice(const TUK::InputProvider& input) const;

	/**
	 * @brief 마우스 포인터 광선과 가장 가까운 적 객체의 인덱스를 찾습니다.
	 * @param[in] input 마우스 포인터 좌표를 읽을 입력 제공자
	 * @return 마우스로 가리킨 적의 인덱스 (해당하는 적이 없으면 선택 없음 인덱스)
	 */
	[[nodiscard]] TUK::USize PickEnemy(const TUK::InputProvider& input) const;

	/**
	 * @brief 지정한 가로·깊이 위치에서 현재 레벨의 지면 높이를 계산합니다.
	 * @param[in] x 높이를 계산할 가로 좌표
	 * @param[in] z 높이를 계산할 깊이 좌표
	 * @return 지정한 위치의 지면 높이
	 */
	[[nodiscard]] TUK::F32 GroundAt(TUK::F32 x, TUK::F32 z) const noexcept;

	/**
	 * @brief 지정한 위치가 지상 장애물의 차단 영역 안에 있는지 확인합니다.
	 * @param[in] point 장애물 점유 여부를 검사할 위치
	 * @return 지정한 위치에 이동을 막는 장애물이 있는지 여부
	 */
	[[nodiscard]] bool IsGroundBlocked(const Point& point) const noexcept;

	/**
	 * @brief 현재 스테이지가 전차를 조작하는 레벨인지 확인합니다.
	 * @return 전차 조작 레벨 여부
	 */
	[[nodiscard]] bool IsTankLevel() const noexcept;

	/**
	 * @brief 현재 월드가 실행 중인 스테이지 단계.
	 */
	const Stage stage;

	/**
	 * @brief 에셋 로드에 사용할 에셋 서브시스템 포인터.
	 */
	TUK::AssetSubsystem* assets = nullptr;

	/**
	 * @brief 키보드·마우스 입력 조회에 사용할 입력 서브시스템 포인터.
	 */
	TUK::InputSubsystem* input = nullptr;

	/**
	 * @brief 활성 카메라 엔티티의 변환 컴포넌트 포인터.
	 */
	TUK::Transform* camera = nullptr;

	/**
	 * @brief 시작 화면의 작성자 이름 텍스트 엔티티 포인터.
	 */
	TUK::Entity* name = nullptr;

	/**
	 * @brief 시작 화면의 제목 텍스트 엔티티 포인터.
	 */
	TUK::Entity* title = nullptr;

	/**
	 * @brief 현재 레벨의 플레이어 기체 엔티티 포인터.
	 */
	TUK::Entity* player = nullptr;

	/**
	 * @brief 방어막 머티리얼 전환에 사용할 플레이어 메시 렌더러 포인터.
	 */
	TUK::MeshRenderer* playerRenderer = nullptr;

	/**
	 * @brief 방어막 활성화 시 적용할 머티리얼 에셋 포인터.
	 */
	const TUK::MaterialAsset* shieldMaterial = nullptr;

	/**
	 * @brief 메뉴에서 선택할 수 있는 항목 목록.
	 */
	std::vector<MenuChoice> choices;

	/**
	 * @brief 현재 레벨에 배치된 적 목록.
	 */
	std::vector<Enemy> enemies;

	/**
	 * @brief 현재 레벨에 배치된 지상 장애물의 위치 목록.
	 */
	std::vector<Point> obstacles;

	/**
	 * @brief 현재 비행 중인 발사체 목록.
	 */
	std::vector<MovingObject> projectiles;

	/**
	 * @brief 화면에 표시 중인 폭발 및 파편 시각 효과 목록.
	 */
	std::vector<MovingObject> effects;

	/**
	 * @brief 현재 메뉴에서 선택되어 회전 연출 중인 항목 인덱스.
	 */
	std::optional<TUK::USize> selectedChoice;

	/**
	 * @brief 직전 프레임 갱신 시각.
	 */
	std::chrono::steady_clock::time_point lastUpdate{};

	/**
	 * @brief 조준 또는 선택된 적의 인덱스.
	 */
	TUK::USize selectedEnemy = static_cast<TUK::USize>(-1);

	/**
	 * @brief 현재 화면의 가로 뷰 크기.
	 */
	TUK::F32 viewWidth = 1280.0f;

	/**
	 * @brief 현재 화면의 세로 뷰 크기.
	 */
	TUK::F32 viewHeight = 960.0f;

	/**
	 * @brief 스테이지 진입 후 누적 경과 시간.
	 */
	TUK::F32 time = 0.0f;

	/**
	 * @brief 시작 화면 이름 폭발 연출 경과 시간 (비활성 시 음수).
	 */
	TUK::F32 explosionTime = -1.0f;

	/**
	 * @brief 선택된 메뉴 항목의 현재 누적 회전 각도.
	 */
	TUK::F32 menuRotation = 0.0f;

	/**
	 * @brief 플레이어 기체의 현재 수평 회전각 (도 단위).
	 */
	TUK::F32 yaw = 0.0f;

	/**
	 * @brief 비행 기체의 현재 지면 기준 고도.
	 */
	TUK::F32 altitude = 7.0f;

	/**
	 * @brief 다음 자동 사격까지 남은 재사용 대기 시간.
	 */
	TUK::F32 fireCooldown = 0.0f;

	/**
	 * @brief 플레이어의 남은 체력.
	 */
	TUK::I32 playerHealth = 5;

	/**
	 * @brief 자동 사격 활성화 여부.
	 */
	bool autoFire = true;

	/**
	 * @brief 방어막 활성화 여부.
	 */
	bool shield = false;

	/**
	 * @brief 1인칭 시점 카메라 사용 여부.
	 */
	bool firstPerson = false;

	/**
	 * @brief 스테이지 승리 조건 달성 여부.
	 */
	bool won = false;
};
