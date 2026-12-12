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

/** @enum Stage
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

/** @class World_Stage
 * @brief 과제의 텍스처 없는 3차원 씬과 게임 규칙을 제공합니다.
 */
class World_Stage final : public TUK::World
{
public:
	/**
	 * @brief `World_Stage` 인스턴스의 상태를 주어진 값으로 초기화합니다.
	 * @param stage 스테이지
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
		 * @brief 엔티티.
		 */
		TUK::Entity* entity;

		/**
		 * @brief `halfExtents`.
		 */
		Point halfExtents;

		/**
		 * @brief `action`.
		 */
		MenuAction action;

		/**
		 * @brief 결과를 저장할 대상.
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
		 * @brief 엔티티.
		 */
		TUK::Entity* entity;

		/**
		 * @brief 위치.
		 */
		Point position;

		/**
		 * @brief `cooldown`.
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
		 * @brief 엔티티.
		 */
		TUK::Entity* entity;

		/**
		 * @brief 속도 벡터.
		 */
		Point velocity;

		/**
		 * @brief 시간 왼쪽.
		 */
		TUK::F32 timeLeft;

		/**
		 * @brief 대상 플레이어 여부.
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
	 * @param[in] input 시작 화면에서 선택 동작을 읽을 입력 상태
	 * @param seconds 이전 화면 갱신 이후 경과한 시간
	 */
	void UpdateTitle(const TUK::InputProvider* input, TUK::F32 seconds);

	/**
	 * @brief 현재 입력과 경과 시간을 바탕으로 메뉴 화면을 갱신합니다.
	 * @param[in] input 메뉴에서 항목 선택을 판정할 입력 상태
	 * @param seconds 이전 메뉴 갱신 이후 경과한 시간
	 */
	void UpdateMenu(const TUK::InputProvider* input, TUK::F32 seconds);

	/**
	 * @brief 현재 입력과 경과 시간을 바탕으로 플레이 중인 레벨을 갱신합니다.
	 * @param[in] input 레벨에서 플레이어를 조작할 입력 상태
	 * @param seconds 이전 레벨 갱신 이후 경과한 시간
	 */
	void UpdateLevel(const TUK::InputProvider& input, TUK::F32 seconds);

	/**
	 * @brief 경과 시간만큼 레벨의 발사체를 이동시키고 충돌과 남은 수명을 확인합니다.
	 * @param seconds 이번 갱신에서 진행할 시간
	 */
	void UpdateProjectiles(TUK::F32 seconds);

	/**
	 * @brief 경과 시간만큼 레벨의 시각 효과를 진행합니다.
	 * @param seconds 이번 갱신에서 진행할 시간
	 */
	void UpdateEffects(TUK::F32 seconds);

	/**
	 * @brief 카메라를 갱신합니다.
	 */
	void UpdateCamera();

	/**
	 * @brief 방어막 상태에 맞춰 플레이어의 표시 색상을 갱신합니다.
	 */
	void UpdateShield();

	/**
	 * @brief `SpawnBurst`를 처리합니다.
	 * @param[in] position 위치
	 * @param title `title`
	 */
	void SpawnBurst(const Point& position, bool title);

	/**
	 * @brief `Win`를 표시합니다.
	 */
	void ShowWin();

	/**
	 * @brief `Fire`를 처리합니다.
	 * @param[in] origin 원점
	 * @param[in] direction 방향
	 * @param targetsPlayer 대상 플레이어
	 */
	void Fire(const Point& origin, const Point& direction, bool targetsPlayer);

	/**
	 * @brief 요청 스테이지를 처리합니다.
	 * @param destination 결과를 저장할 대상
	 */
	void RequestStage(Stage destination);

	/**
	 * @brief 요청 exit를 처리합니다.
	 */
	void RequestExit();

	/**
	 * @brief 지정한 모델을 불러와 해당 위치와 크기로 레벨에 배치합니다.
	 * @param asset 불러올 모델 에셋의 이름
	 * @param[in] position 모델을 배치할 위치
	 * @param[in] scale 모델 크기에 적용할 축별 배율
	 * @return 모델이 배치된 엔티티
	 * @retval 널 포인터 모델 에셋을 불러올 수 없는 경우
	 */
	[[nodiscard]] TUK::Entity* SpawnModel(std::string_view asset, const Point& position, const Point& scale);

	/**
	 * @brief pick 메뉴 선택을 처리합니다.
	 * @param[in] input 입력
	 * @return 값이 있으면 계산 또는 조회 결과, 없으면 빈 선택 사항
	 */
	[[nodiscard]] std::optional<TUK::USize> PickMenuChoice(const TUK::InputProvider& input) const;

	/**
	 * @brief 대상이 될 적을 선택합니다.
	 * @param[in] input 입력
	 * @return 마우스로 가리킨 적의 인덱스, 해당하는 적이 없으면 선택 없음 인덱스
	 */
	[[nodiscard]] TUK::USize PickEnemy(const TUK::InputProvider& input) const;

	/**
	 * @brief 지정한 가로 위치에서 현재 레벨의 지면 높이를 계산합니다.
	 * @param x 높이를 계산할 가로 좌표
	 * @param z 높이를 계산할 깊이 좌표
	 * @return 지정한 가로 위치의 지면 높이
	 */
	[[nodiscard]] TUK::F32 GroundAt(TUK::F32 x, TUK::F32 z) const noexcept;

	/**
	 * @brief 지정한 위치가 지상 장애물의 차단 영역 안에 있는지 확인합니다.
	 * @param[in] point 장애물 점유 여부를 검사할 위치
	 * @return 지정한 위치에 이동을 막는 장애물이 있는지 여부
	 */
	[[nodiscard]] bool IsGroundBlocked(const Point& point) const noexcept;

	/**
	 * @brief 현재 레벨이 전차를 조작하는 레벨인지 확인합니다.
	 * @return 현재 레벨이 전차 레벨인지 여부
	 */
	[[nodiscard]] bool IsTankLevel() const noexcept;

	/**
	 * @brief 스테이지.
	 */
	const Stage stage;

	/**
	 * @brief 에셋 목록.
	 */
	TUK::AssetSubsystem* assets = nullptr;

	/**
	 * @brief 입력.
	 */
	TUK::InputSubsystem* input = nullptr;

	/**
	 * @brief 카메라.
	 */
	TUK::Transform* camera = nullptr;

	/**
	 * @brief 이름.
	 */
	TUK::Entity* name = nullptr;

	/**
	 * @brief `title`.
	 */
	TUK::Entity* title = nullptr;

	/**
	 * @brief 플레이어.
	 */
	TUK::Entity* player = nullptr;

	/**
	 * @brief 플레이어 렌더러.
	 */
	TUK::MeshRenderer* playerRenderer = nullptr;

	/**
	 * @brief shield 머터리얼.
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
	 * @brief `projectiles` 목록.
	 */
	std::vector<MovingObject> projectiles;

	/**
	 * @brief `effects` 목록.
	 */
	std::vector<MovingObject> effects;

	/**
	 * @brief `selectedChoice`.
	 */
	std::optional<TUK::USize> selectedChoice;

	/**
	 * @brief 마지막 갱신 시점.
	 */
	std::chrono::steady_clock::time_point lastUpdate{};

	/**
	 * @brief 선택된 적.
	 */
	TUK::USize selectedEnemy = static_cast<TUK::USize>(-1);

	/**
	 * @brief 뷰 너비.
	 */
	TUK::F32 viewWidth = 1280.0f;

	/**
	 * @brief 뷰 높이.
	 */
	TUK::F32 viewHeight = 960.0f;

	/**
	 * @brief 시간.
	 */
	TUK::F32 time = 0.0f;

	/**
	 * @brief explosion 시간.
	 */
	TUK::F32 explosionTime = -1.0f;

	/**
	 * @brief 메뉴 회전.
	 */
	TUK::F32 menuRotation = 0.0f;

	/**
	 * @brief `yaw`.
	 */
	TUK::F32 yaw = 0.0f;

	/**
	 * @brief `altitude`.
	 */
	TUK::F32 altitude = 7.0f;

	/**
	 * @brief `fireCooldown`.
	 */
	TUK::F32 fireCooldown = 0.0f;

	/**
	 * @brief 플레이어 체력.
	 */
	TUK::I32 playerHealth = 5;

	/**
	 * @brief `autoFire` 여부.
	 */
	bool autoFire = true;

	/**
	 * @brief `shield` 여부.
	 */
	bool shield = false;

	/**
	 * @brief `firstPerson` 여부.
	 */
	bool firstPerson = false;

	/**
	 * @brief `won` 여부.
	 */
	bool won = false;
};
