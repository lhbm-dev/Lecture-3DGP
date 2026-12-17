/**
 * @file
 * @brief 전투 스테이지의 환경 구성, HUD, 입력 및 결과 전환을 선언합니다.
 */

#pragma once

#include <array>
#include <deque>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_set>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/UI.hpp"

#include "../UI/Transition.hpp"

class PlayerCameraController;

/**
 * @class World_LevelBase
 * @brief 전투 스테이지의 환경 구성, HUD, 입력 및 결과 전환을 제공합니다.
 */
class World_LevelBase : public TUK::WorldBase
{
public:
	TUK_FRAMEWORK_WORLD;

	/**
	 * @brief 해당 스테이지에 남아 있는 적의 수를 반환합니다.
	 * @return 남아 있는 적의 수
	 */
	[[nodiscard]] TUK::USize GetEnemyCount() const noexcept;

	/**
	 * @brief 피격된 전투 액터나 건물의 표면에 그을음을 배치합니다.
	 * @param[in,out] target 피격된 액터
	 * @param[in] ray 피격을 일으킨 광선
	 * @param[in] markSize 월드 단위 그을음 크기
	 */
	void AddImpactScorch(TUK::Actor* target, const TUK::Ray& ray, TUK::F32 markSize = 1.45f);

	/**
	 * @brief 포구의 월드 위치에서 단발성 연기를 방출합니다.
	 * @param[in] position 포구의 월드 위치
	 * @param[in] direction 발사체의 월드 공간 진행 방향
	 */
	void SpawnMuzzleSmoke(const TUK::Vector3D<TUK::F32>& position, const TUK::Vector3D<TUK::F32>& direction);

protected:
	/**
	 * @brief 정적 지형 콜라이더에 할당하는 물리 레이어 번호.
	 */
	static constexpr TUK::U8 TERRAIN_LAYER = 1;

	/**
	 * @brief 정적 건물·성벽 콜라이더에 할당하는 물리 레이어 번호.
	 */
	static constexpr TUK::U8 BUILDING_LAYER = 2;

	/**
	 * @struct HudGauge
	 * @brief 게이지 레이어와 표시 전환을 묶습니다.
	 */
	struct HudGauge final
	{
		/**
		 * @brief 게이지 내부 텍스처에서 좌측 불투명 영역이 시작하는 가로 비율.
		 */
		static constexpr TUK::F32 INNER_LEFT_RATIO = 9.0f / 512.0f;

		/**
		 * @brief 남은 대기 시간에 맞춰 게이지 표시 여부와 채움 폭을 갱신합니다.
		 * @param[in] remainingSeconds 완료까지 남은 시간(초)
		 * @param[in] totalDuration 전체 대기 시간(초)
		 */
		void Update(TUK::F32 remainingSeconds, TUK::F32 totalDuration);

		/**
		 * @brief 지정한 비율에 맞춰 게이지를 항상 표시 상태로 유지하며 채움 폭을 갱신합니다.
		 * @param[in] ratio 0과 1 사이의 채움 비율
		 */
		void UpdateRatio(TUK::F32 ratio) const noexcept;

		/**
		 * @brief 표시 또는 숨김 상태로 전환을 시작합니다.
		 * @param[in] active 표시하려면 참, 숨기려면 거짓
		 */
		void SetActive(bool active) noexcept;

		/**
		 * @brief 표시 전환의 진행에 맞춰 게이지와 라벨의 불투명도를 갱신합니다.
		 * @param[in,out] context 전환을 갱신할 시스템 컨텍스트
		 */
		void UpdateTransition(TUK::SystemContext& context);

		/**
		 * @brief 게이지 바를 구성하는 모든 레이어의 활성화 상태를 설정합니다.
		 * @param[in] visible 화면에 표시하려면 참, 숨기려면 거짓
		 */
		void SetVisible(bool visible) const noexcept;

		/**
		 * @brief 게이지 내부 배경 레이어 액터.
		 */
		TUK::Actor* backgroundActor = nullptr;

		/**
		 * @brief 진행률에 따라 가로 폭이 변하는 채움 레이어 액터.
		 */
		TUK::Actor* fillActor = nullptr;

		/**
		 * @brief 게이지 외곽 테두리 프레임 레이어 액터.
		 */
		TUK::Actor* frameActor = nullptr;

		/**
		 * @brief 게이지 바 상단 중앙에 표시할 선택적 라벨 액터.
		 */
		TUK::Actor* labelActor = nullptr;

		/**
		 * @brief 화면 좌표계에서 게이지 바의 좌측 끝 X 좌표.
		 */
		TUK::F32 left = 0.0f;

		/**
		 * @brief 화면 좌표계에서 게이지 바의 중심 Y 좌표.
		 */
		TUK::F32 centerY = 0.0f;

		/**
		 * @brief 게이지 바 전체 가로 폭(픽셀).
		 */
		TUK::F32 width = 0.0f;

		/**
		 * @brief 게이지 바 전체 세로 높이(픽셀).
		 */
		TUK::F32 height = 0.0f;

		/**
		 * @brief 완전히 표시되었을 때 채움 레이어의 불투명도.
		 */
		TUK::F32 fillOpacity = 1.0f;

		/**
		 * @brief 게이지와 라벨이 나타나고 사라지는 전환.
		 */
		Transition transition;
	};

	/**
	 * @brief 해당 스테이지에 들어갈 때 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnEnter(TUK::SystemContext& context) final;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnLateUpdate(TUK::SystemContext& context) final;

	/**
	 * @brief 각 카메라의 장면을 그린 뒤 화면 후처리 전에 호출됩니다.
	 * @param[in,out] context 현재 렌더링의 시스템 컨텍스트
	 */
	void OnRenderTransparent(TUK::SystemContext& context) final;

	/**
	 * @brief 각 카메라의 후처리 이후 해당 뷰포트 위에 오버레이를 그릴 때 호출됩니다.
	 * @param[in,out] context 현재 렌더링의 시스템 컨텍스트
	 */
	void OnRenderOverlay(TUK::SystemContext& context) final;

	/**
	 * @brief 해당 스테이지를 벗어날 때 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnExit(TUK::SystemContext& context) final;

	/**
	 * @brief 해당 스테이지에서 지형에 자국을 추가할 컴포넌트를 반환합니다.
	 * @return 사용 가능한 데칼 투영 컴포넌트, 없으면 널 값
	 */
	[[nodiscard]] TUK::DecalProjector* GetDecalProjector() noexcept;

	/**
	 * @brief 스테이지별 환경과 플레이어 및 적을 배치합니다.
	 * @param[in,out] context 스테이지 초기화에 사용할 시스템 컨텍스트
	 * @param[in,out] assets 스테이지 에셋을 불러올 서브시스템
	 * @return 시작 시 배치한 적의 수
	 */
	[[nodiscard]] virtual TUK::USize CreateLevel(TUK::SystemContext& context, TUK::AssetSubsystem* assets) = 0;

	/**
	 * @brief 적 파괴 시 남은 적 수 알림 문구에 표시할 적 유닛 복수 명칭을 반환합니다.
	 * @return 적 유닛 복수 영문 명칭(예: "mechs", "aircraft")
	 */
	[[nodiscard]] virtual std::string_view GetEnemyUnitPluralName() const noexcept = 0;

	/**
	 * @brief 해당 프레임의 일반 갱신 뒤 스테이지 전용 상태를 반영할 때 호출됩니다.
	 */
	virtual void OnLevelLateUpdate();

	/**
	 * @brief 스테이지 퇴장 시 전용 상태와 리소스를 정리할 때 호출됩니다.
	 */
	virtual void OnLevelExit() noexcept;

	/**
	 * @brief 지정한 지형 에셋과 머티리얼을 사용해 지형과 충돌체를 생성합니다.
	 * @param[in,out] assets 에셋을 불러올 서브시스템
	 * @param[in] terrainPath 지형 에셋 경로
	 * @param[in] materialPath 지형 머티리얼 경로
	 * @return 생성한 지형 컴포넌트
	 */
	[[nodiscard]] TUK::Terrain* CreateTerrain(
		TUK::AssetSubsystem* assets,
		const std::filesystem::path& terrainPath,
		const std::filesystem::path& materialPath);

	/**
	 * @brief 플레이어의 수평 시작점인 원점에서 지표면 위치를 반환합니다.
	 * @param[in] terrain 높이를 조회할 지형, 널 값이면 높이 0
	 * @return X와 Z가 0인 지표면 위치
	 */
	[[nodiscard]] static TUK::Vector3D<TUK::F32> GetPlayerGroundSpawn(const TUK::Terrain* terrain) noexcept;

	/**
	 * @brief 플레이어 추적 카메라를 배치하고 커서 이동 범위를 설정합니다.
	 * @param[in,out] context 입력 및 디스플레이에 접근할 시스템 컨텍스트
	 * @param[in] height 카메라의 시작 높이
	 * @return 생성한 카메라 컨트롤러
	 */
	[[nodiscard]] PlayerCameraController* CreatePlayerCamera(TUK::SystemContext& context, TUK::F32 height);

	/**
	 * @brief 지정한 큐브맵으로 스카이박스를 생성합니다.
	 * @param[in,out] assets 에셋을 불러올 서브시스템
	 * @param[in] name 스카이박스 액터 이름
	 * @param[in] cubemapPath 큐브맵 에셋 경로
	 */
	void CreateSkybox(TUK::AssetSubsystem* assets, std::string_view name, const std::filesystem::path& cubemapPath);

	/**
	 * @brief 스테이지의 방향광을 생성하고 직접광과 주변광을 설정합니다.
	 * @param[in] height 방향광 액터의 높이
	 * @param[in] angles 방향광의 오일러 각도
	 * @param[in] color 직접광 색상
	 * @param[in] intensity 직접광 세기
	 * @param[in] ambientColor 주변광 색상
	 */
	void CreateDirectionalLight(
		TUK::F32 height,
		const TUK::Vector3D<TUK::F32>& angles,
		const TUK::ColorRGBA<TUK::F32>& color,
		TUK::F32 intensity,
		const TUK::ColorRGBA<TUK::F32>& ambientColor);

	/**
	 * @brief 적의 배치 칸을 기준으로 지형 위의 시작 위치를 구합니다.
	 * @param[in] terrain 높이와 배치 범위를 조회할 지형
	 * @param[in] index 적의 배치 순서
	 * @param[in] spawnCount 배치할 적의 총수
	 * @param[in] altitude 지표면에서 띄울 높이
	 * @return 적의 시작 위치
	 * @pre 배치 순서는 0 이상이며 총수보다 작아야 합니다.
	 */
	[[nodiscard]] static TUK::Vector3D<TUK::F32> GetEnemySpawnPosition(
		const TUK::Terrain* terrain,
		TUK::I32 index,
		TUK::I32 spawnCount,
		TUK::F32 altitude);

	/**
	 * @brief 지형을 위에서 직교 투영한 수평 영역에 6종 건물 모델을 겹치지 않게 무작위 배치합니다.
	 * @param[in,out] assets 건물 모델을 불러올 에셋 서브시스템
	 * @param[in] terrain 건물을 올릴 지형
	 * @param[in] reservedPositions 건물이 겹치지 않도록 비워 둘 월드 위치 목록
	 * @param[in] buildingCount 배치할 목표 건물 수
	 */
	void PopulateBuildings(
		TUK::AssetSubsystem*                         assets,
		const TUK::Terrain*                          terrain,
		std::span<const TUK::Vector3D<TUK::F32>>     reservedPositions,
		TUK::USize                                   buildingCount);

	/**
	 * @brief 화면 하단 중앙의 지정한 게이지 행에 게이지 바를 생성하고 초기에는 숨김 상태로 둡니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 * @param[in,out] assets 게이지 에셋을 불러올 서브시스템
	 * @param[in] row 하단 중앙 기준 위치에서 위부터 0으로 시작하는 게이지 행 번호
	 * @param[in] namePrefix 게이지 레이어 액터에 붙일 이름 접두사
	 * @param[in] fillColor 채움 바에 적용할 색상
	 * @param[in] labelText 게이지 바 상단 중앙에 표시할 라벨 문자열, 비어 있으면 라벨을 만들지 않음
	 * @param[in] extraOffsetY 행 기본 위치에 추가로 더할 세로 오프셋(픽셀)
	 * @return 스테이지에 등록된 게이지, 디스플레이나 에셋이 없으면 널 값
	 */
	[[nodiscard]] HudGauge* CreateHudGauge(
		const TUK::SystemContext& context,
		TUK::AssetSubsystem* assets,
		TUK::USize row,
		std::string_view namePrefix,
		const TUK::ColorRGBA<TUK::F32>& fillColor,
		std::string_view labelText = {},
		TUK::F32 extraOffsetY = 0.0f);

private:
	/**
	 * @struct BuildingAssetPaths
	 * @brief 건물 모델과 대응하는 하위 LOD 메시 경로를 묶습니다.
	 */
	struct BuildingAssetPaths final
	{
		/**
		 * @brief 기본 건물 모델 에셋 경로.
		 */
		std::string_view modelPath;

		/**
		 * @brief 중거리 단순화 LOD1 메시 경로.
		 */
		std::string_view lod1MeshPath;

		/**
		 * @brief 원거리 초경량 LOD2 메시 경로.
		 */
		std::string_view lod2MeshPath;
	};

	/**
	 * @struct BuildingPrototype
	 * @brief 건물 모델과 수평 점유 반경 및 높이 정보를 묶습니다.
	 */
	struct BuildingPrototype final
	{
		/**
		 * @brief 인스턴스화할 건물 모델 에셋.
		 */
		const TUK::ModelAsset* model = nullptr;

		/**
		 * @brief 중거리 렌더링에 사용할 LOD1 메시.
		 */
		const TUK::MeshAsset* lod1Mesh = nullptr;

		/**
		 * @brief 원거리 및 미니맵 렌더링에 사용할 LOD2 메시.
		 */
		const TUK::MeshAsset* lod2Mesh = nullptr;

		/**
		 * @brief 모델 바닥의 수평 외접 반경.
		 */
		TUK::F32 footprintRadius = 10.0f;

		/**
		 * @brief 다른 건물과 겹치지 않도록 확보할 수평 점유 반경.
		 */
		TUK::F32 clearanceRadius = 16.0f;

		/**
		 * @brief 건물 모델의 전체 높이.
		 */
		TUK::F32 height = 10.0f;

		/**
		 * @brief 건물 콜라이더의 로컬 중심 좌표.
		 */
		TUK::Vector3D<TUK::F32> colliderCenter{};

		/**
		 * @brief 건물 콜라이더의 로컬 크기.
		 */
		TUK::Vector3D<TUK::F32> colliderSize{ 10.0f, 10.0f, 10.0f };
	};

	/**
	 * @struct OccupiedCircle
	 * @brief 위에서 직교 투영한 XZ 평면에서 이미 점유된 원형 범위를 정의합니다.
	 */
	struct OccupiedCircle final
	{
		/**
		 * @brief 점유 영역 중심의 X 좌표.
		 */
		TUK::F32 x = 0.0f;

		/**
		 * @brief 점유 영역 중심의 Z 좌표.
		 */
		TUK::F32 z = 0.0f;

		/**
		 * @brief 점유 영역의 수평 반경.
		 */
		TUK::F32 radius = 0.0f;
	};

	/**
	 * @brief 스테이지 일시정지 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view PAUSE_ACTION_NAME = "ToggleLevelPause";

	/**
	 * @brief 미니맵 크기 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view MINIMAP_TOGGLE_ACTION_NAME = "ToggleMinimapSize";

	/**
	 * @brief 메시 LOD 디버그 색상 표시 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view LOD_DEBUG_TOGGLE_ACTION_NAME = "ToggleLODDebugColor";

#ifdef _DEBUG
	/**
	 * @brief 적군 반경 디버그 기즈모 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view DEBUG_ENEMY_RANGE_ACTION_NAME = "DebugToggleEnemyRange";

	/**
	 * @brief 메시 LOD 디버그 표시 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view DEBUG_LOD_ACTION_NAME = "DebugToggleMeshLOD";

	/**
	 * @brief 메시 경계 상자 기즈모 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view DEBUG_MESH_BOUNDS_ACTION_NAME = "DebugToggleMeshBounds";

	/**
	 * @brief 충돌체 기즈모 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view DEBUG_COLLIDER_ACTION_NAME = "DebugToggleColliderGizmos";

	/**
	 * @brief 테셀레이션 와이어프레임 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view DEBUG_TESSELLATION_ACTION_NAME = "DebugToggleTessellation";

	/**
	 * @brief 적군 외곽선 투시 표시 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view DEBUG_ENEMY_OUTLINE_ACTION_NAME = "DebugToggleEnemyOutline";

	/**
	 * @brief 적군 AI 표적 추적선 및 조준선 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view DEBUG_AI_AIM_ACTION_NAME = "DebugToggleAIAimLine";

	/**
	 * @brief 렌더·컬링·LOD 통계 HUD 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view DEBUG_RENDER_STATS_ACTION_NAME = "DebugToggleRenderStats";

	/**
	 * @brief 발사체 궤적 및 포구 기즈모 전환 입력 동작의 등록 이름.
	 */
	static constexpr std::string_view DEBUG_PROJECTILE_RAY_ACTION_NAME = "DebugToggleProjectileRay";

	/**
	 * @brief 좌측 디버그 안내 HUD에 표시할 토글 항목 수.
	 */
	static constexpr TUK::USize DEBUG_HUD_LINE_COUNT = 9;

	/**
	 * @brief 렌더·LOD 통계 HUD에 표시할 줄 수.
	 */
	static constexpr TUK::USize DEBUG_STATS_LINE_COUNT = 2;
#endif

	/**
	 * @brief 플레이어 사망 후 게임 오버 화면으로 전환하기 전 대기 시간(초).
	 */
	static constexpr TUK::F32 PLAYER_DEATH_GAME_OVER_DELAY = 0.75f;

	/**
	 * @brief 자가 수리 중 1초당 회복하는 체력.
	 */
	static constexpr TUK::F64 PLAYER_REPAIR_HEALTH_PER_SECOND = 1.0;

	/**
	 * @brief 모든 적을 처치하는 데 주어지는 제한 시간(초).
	 */
	static constexpr TUK::I32 STAGE_TIME_LIMIT_SECONDS = 180;

	/**
	 * @brief 구름 스카이박스의 초기 수평 회전 각도(도).
	 */
	static constexpr TUK::F32 INITIAL_CLOUD_YAW = -28.0f;

	/**
	 * @brief 구름 스카이박스의 초당 수평 회전 속도(도).
	 */
	static constexpr TUK::F32 CLOUD_YAW_SPEED = 1.2f;

	/**
	 * @brief 적 파괴 시 남은 적 수 알림을 화면에 유지하는 전체 시간(초).
	 */
	static constexpr TUK::F32 ENEMY_REMAINING_DISPLAY_DURATION = 2.8f;

	/**
	 * @brief 남은 적 수 알림이 사라지기 직전에 서서히 투명해지는 시간(초).
	 */
	static constexpr TUK::F32 ENEMY_REMAINING_FADE_DURATION = 0.6f;

	/**
	 * @brief 직교 투영 미니맵 카메라를 배치할 월드 Y 고도.
	 */
	static constexpr TUK::F32 MINIMAP_CAMERA_HEIGHT = 450.0f;

	/**
	 * @brief 미니맵 직교 투영의 기본 세로 가시 범위.
	 */
	static constexpr TUK::F32 MINIMAP_ORTHO_SIZE = 240.0f;

	/**
	 * @brief 확대된 미니맵 직교 투영의 세로 가시 범위.
	 */
	static constexpr TUK::F32 MINIMAP_EXPANDED_ORTHO_SIZE = 360.0f;

	/**
	 * @brief 미니맵 카메라의 근거리 절단면 거리.
	 */
	static constexpr TUK::F32 MINIMAP_NEAR_PLANE = 1.0f;

	/**
	 * @brief 미니맵 카메라의 원거리 절단면 거리.
	 */
	static constexpr TUK::F32 MINIMAP_FAR_PLANE = 700.0f;

	/**
	 * @brief 미니맵 뷰포트가 화면 우하단 가장자리에서 떨어질 여백(픽셀).
	 */
	static constexpr TUK::I32 MINIMAP_MARGIN = 24;

	/**
	 * @brief 기본 미니맵 뷰포트의 최소 한 변 크기(픽셀).
	 */
	static constexpr TUK::I32 MINIMAP_MIN_SIZE = 160;

	/**
	 * @brief 기본 미니맵 뷰포트의 최대 한 변 크기(픽셀).
	 */
	static constexpr TUK::I32 MINIMAP_MAX_SIZE = 260;

	/**
	 * @brief 확대된 미니맵 뷰포트의 최소 한 변 크기(픽셀).
	 */
	static constexpr TUK::I32 MINIMAP_EXPANDED_MIN_SIZE = 240;

	/**
	 * @brief 확대된 미니맵 뷰포트의 최대 한 변 크기(픽셀).
	 */
	static constexpr TUK::I32 MINIMAP_EXPANDED_MAX_SIZE = 380;

	/**
	 * @brief 미니맵 외곽 드롭 섀도우가 뷰포트 바깥으로 확장되는 여백(픽셀).
	 */
	static constexpr TUK::I32 MINIMAP_SHADOW_PADDING = 16;

	/**
	 * @brief 해당 스테이지의 전투 진행을 일시정지합니다.
	 * @param[in,out] context 시간 서브시스템에 접근할 컨텍스트
	 */
	void PauseGameplay(TUK::SystemContext& context);

	/**
	 * @brief 일시정지 직전의 시간 배율과 컴포넌트 상태를 복원합니다.
	 * @param[in,out] context 시간 서브시스템에 접근할 컨텍스트
	 */
	void ResumeGameplay(TUK::SystemContext& context);

	/**
	 * @brief 스테이지 타이머, 플레이어 체력 게이지와 적 파괴 알림 HUD를 생성합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 * @param[in,out] assets HUD 에셋을 불러올 서브시스템
	 */
	void CreateHud(const TUK::SystemContext& context, TUK::AssetSubsystem* assets);

	/**
	 * @brief 화면 상단 중앙의 제한 시간 표시 위치와 경고 색상을 갱신합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 */
	void UpdateStageTimerHud(const TUK::SystemContext& context);

	/**
	 * @brief 화면 좌상단의 FPS 표시 위치와 초당 프레임 수치를 갱신합니다.
	 * @param[in] context 디스플레이와 경과 시간에 접근할 시스템 컨텍스트
	 */
	void UpdateFpsHud(const TUK::SystemContext& context);

#ifdef _DEBUG
	/**
	 * @brief 화면 좌측의 디버그 토글 안내 텍스트 위치와 활성 상태를 갱신합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 */
	void UpdateDebugOverlayHud(const TUK::SystemContext& context);

	/**
	 * @brief 화면 좌측의 메시 렌더·컬링·LOD 통계 텍스트를 갱신합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 */
	void UpdateDebugStatsHud(const TUK::SystemContext& context);

	/**
	 * @brief 적군 액터와 하위 메시의 외곽선을 건물 뒤 투시 포함으로 그립니다.
	 * @param[in,out] context 렌더링 서브시스템에 접근할 시스템 컨텍스트
	 */
	void RenderEnemyOutlineGizmos(TUK::SystemContext& context);
#endif

	/**
	 * @brief 내구도 게이지의 표시 시간을 연장하고 나타나는 전환을 시작합니다.
	 */
	void ShowHealthGauge();

	/**
	 * @brief 내구도 게이지의 표시 시간과 수리 문구를 갱신합니다.
	 * @param[in] context 경과 시간에 접근할 시스템 컨텍스트
	 * @param[in] isRepairing 플레이어가 현재 수리 중인지 여부
	 */
	void UpdateHealthGauge(const TUK::SystemContext& context, bool isRepairing);

	/**
	 * @brief 적 파괴 후 표시되는 남은 적 수 알림의 표시 시간과 투명도를 갱신합니다.
	 * @param[in] context 경과 시간에 접근할 시스템 컨텍스트
	 */
	void UpdateEnemyRemainingBanner(const TUK::SystemContext& context);

	/**
	 * @brief 우하단 미니맵 카메라와 플레이어 좌표 라벨을 생성합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 * @param[in,out] assets 좌표 라벨의 글꼴과 머티리얼을 불러올 서브시스템
	 */
	void CreateMinimapCamera(const TUK::SystemContext& context, TUK::AssetSubsystem* assets);

	/**
	 * @brief 미니맵의 뷰포트, 플레이어 추적 위치와 좌표 라벨을 갱신합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 */
	void UpdateMinimapCamera(const TUK::SystemContext& context);

	/**
	 * @brief 자가 수리 입력을 유지한 시간에 비례해 플레이어의 체력을 회복합니다.
	 * @param[in] context 경과 시간에 접근할 시스템 컨텍스트
	 * @return 이번 갱신 후에도 수리 중이면 참
	 */
	[[nodiscard]] bool UpdatePlayerRepair(const TUK::SystemContext& context);

	/**
	 * @brief 전투 액터의 컴포넌트 구성 완료 이벤트를 구독합니다.
	 */
	void ObserveCombatActors();

	/**
	 * @brief 해당 전투 액터의 체력과 사망 이벤트를 HUD 및 스테이지 상태와 연결합니다.
	 * @param[in,out] actor 체력 컴포넌트의 구성이 완료된 액터
	 */
	void BindHealthEvents(TUK::Actor* actor);

	/**
	 * @brief 플레이어 사망을 기록하고 카메라 추적을 해제합니다.
	 */
	void OnPlayerDead();

	/**
	 * @brief 파괴 위치 바로 아래의 지형에 지정한 그을음 자국을 남깁니다.
	 * @param[in] position 객체가 파괴된 월드 위치
	 * @param[in] scorchTexture 지형에 투영할 파괴 그을음 텍스처
	 */
	void LeaveDestructionScorch(
		const TUK::Vector3D<TUK::F32>& position,
		const TUK::TextureAsset* scorchTexture);

	/**
	 * @brief 지정한 위치에 단발성 파편 파티클을 배치합니다.
	 * @param[in] position 파편을 방출할 월드 위치
	 * @param[in] trackStageClear 스테이지 클리어 대기 카운트에 포함할지 여부
	 * @param[in] isPlayerDebris 플레이어 장갑 파편 에셋을 사용할지 여부
	 */
	void SpawnDestructionDebris(
		const TUK::Vector3D<TUK::F32>& position,
		bool trackStageClear,
		bool isPlayerDebris = false);

	/**
	 * @brief 지정한 위치에 여러 빌보드 입자로 구성된 폭발을 배치합니다.
	 * @param[in] position 폭발 입자를 방출할 월드 위치
	 * @param[in] trackStageClear 스테이지 클리어 대기 카운트에 포함할지 여부
	 */
	void SpawnDestructionExplosion(const TUK::Vector3D<TUK::F32>& position, bool trackStageClear);

	/**
	 * @brief 파괴된 적의 위치에서 폭발을 재생하고 남은 적 수를 갱신합니다.
	 * @param[in,out] actor 파괴할 적 액터
	 */
	void OnEnemyDead(TUK::Actor* actor);

	/**
	 * @brief 체력이 다한 건물 위치에서 폭발과 파편을 재생하고 건물을 제거합니다.
	 * @param[in,out] actor 파괴할 건물 액터
	 */
	void OnBuildingDead(TUK::Actor* actor);

	/**
	 * @brief 해당 스테이지에 남아 있는 적의 수.
	 */
	TUK::USize enemyCount = 0;

	/**
	 * @brief 해당 스테이지 시작 시 배치한 적의 총수.
	 */
	TUK::USize totalEnemyCount = 0;

	/**
	 * @brief 결과 화면으로 전환하기 전에 재생 종료를 기다릴 파편 및 폭발 효과 수.
	 */
	TUK::USize activeEnemyDestructionEffects = 0;

	/**
	 * @brief 해당 스테이지에서 플레이어가 사망했는지 여부.
	 */
	bool hasPlayerDied = false;

	/**
	 * @brief 플레이어 사망 후 게임 오버 전환까지 남은 대기 시간(초).
	 */
	TUK::F32 playerDeathDelayRemaining = 0.0f;

	/**
	 * @brief 정수 체력으로 적용하기 위해 누적 중인 자가 수리량.
	 */
	TUK::F64 pendingPlayerRepair = 0.0;

	/**
	 * @brief 해당 스테이지의 결과 화면 전환이 예약되었는지 여부.
	 */
	bool isGameOver = false;

	/**
	 * @brief 폭발 재생이 끝난 뒤 표시할 결과 월드.
	 */
	TUK::WorldBase* resultWorld = nullptr;

	/**
	 * @brief 스테이지 제한 시간까지 남은 시간(초).
	 */
	TUK::F64 stageTimeRemaining = STAGE_TIME_LIMIT_SECONDS;

	/**
	 * @brief 미니맵 외곽 드롭 섀도우와 내부 가장자리 음영을 그리는 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> minimapShadowPipeline;

	/**
	 * @brief 피격 자국에 사용하는 그을음 텍스처.
	 */
	const TUK::TextureAsset* impactScorchTexture = nullptr;

	/**
	 * @brief 플레이어 기체 파괴 시 지형에 남기는 대형 그을음 텍스처.
	 */
	const TUK::TextureAsset* playerDestructionScorchTexture = nullptr;

	/**
	 * @brief 적 기체 파괴 시 지형에 남기는 대형 그을음 텍스처.
	 */
	const TUK::TextureAsset* enemyDestructionScorchTexture = nullptr;

	/**
	 * @brief 스테이지의 플레이어 게이지와 표시 전환을 보관하는 목록.
	 * @note 게이지를 추가해도 이벤트 콜백이 보관한 기존 게이지의 주소는 유지됩니다.
	 */
	std::deque<HudGauge> hudGauges;

	/**
	 * @brief 플레이어 체력을 표시하는 하단 게이지 바.
	 */
	HudGauge* hpGauge = nullptr;

	/**
	 * @brief 내구도 게이지가 사라지기 시작할 때까지 남은 시간(초).
	 */
	TUK::F32 healthGaugeDisplayRemaining = 0.0f;

	/**
	 * @brief 스테이지 제한 시간 문자열의 고정 문자 슬롯 수("MM:SS,mmm").
	 */
	static constexpr TUK::USize STAGE_TIMER_CHAR_COUNT = 9;

	/**
	 * @brief 스테이지 제한 시간을 고정폭으로 표시하는 문자별 텍스트 뷰.
	 */
	std::array<TUK::TextView*, STAGE_TIMER_CHAR_COUNT> stageTimerCharViews{};

	/**
	 * @brief 타이머의 각 문자 슬롯이 차지하는 고정 가로 폭(픽셀).
	 */
	std::array<TUK::F32, STAGE_TIMER_CHAR_COUNT> stageTimerCharWidths{};

	/**
	 * @brief 각 타이머 슬롯에 마지막으로 설정한 문자 캐시.
	 */
	std::array<char, STAGE_TIMER_CHAR_COUNT> stageTimerLastChars{};

	/**
	 * @brief 스테이지 타이머의 영문 라벨을 표시하는 텍스트 뷰.
	 */
	TUK::TextView* stageTimerLabelTextView = nullptr;

	/**
	 * @brief 화면 좌상단에 FPS 라벨을 표시하는 텍스트 뷰.
	 */
	TUK::TextView* fpsLabelTextView = nullptr;

	/**
	 * @brief 화면 좌상단에 초당 프레임 수치를 표시하는 텍스트 뷰.
	 */
	TUK::TextView* fpsValueTextView = nullptr;

	/**
	 * @brief 평균 FPS 계산을 위해 누적 중인 비배율 경과 시간(초).
	 */
	TUK::F32 fpsAccumulatedTime = 0.0f;

	/**
	 * @brief 평균 FPS 계산을 위해 누적 중인 프레임 수.
	 */
	TUK::U32 fpsAccumulatedFrames = 0;

	/**
	 * @brief 마지막으로 HUD에 출력한 초당 프레임 수치.
	 */
	TUK::F32 displayedFps = 0.0f;

#ifdef _DEBUG
	/**
	 * @brief 화면 좌측에 디버그 키 안내와 활성 상태를 표시하는 텍스트 뷰 목록.
	 */
	std::array<TUK::TextView*, DEBUG_HUD_LINE_COUNT> debugHudTextViews{};

	/**
	 * @brief 화면 좌측 하단에 메시 렌더·컬링·LOD 통계를 표시하는 텍스트 뷰 목록.
	 */
	std::array<TUK::TextView*, DEBUG_STATS_LINE_COUNT> debugStatsTextViews{};

	/**
	 * @brief 가시 영역의 적군 외곽선을 그리는 디버그 그래픽 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> enemyOutlineVisiblePipeline;

	/**
	 * @brief 건물이나 지형 뒤에 가려진 적군 외곽선을 투시해 그리는 디버그 그래픽 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> enemyOutlineOccludedPipeline;

	/**
	 * @brief 적군 외곽선 투시 디버그 표시 활성화 여부.
	 */
	bool debugEnemyOutlineEnabled = false;

	/**
	 * @brief 렌더·컬링·LOD 통계 HUD 표시 활성화 여부.
	 */
	bool debugRenderStatsEnabled = false;
#endif

	/**
	 * @brief 적 파괴 시 상단 중앙에 남은 적 수를 알리는 텍스트 뷰.
	 */
	TUK::TextView* enemyRemainingTextView = nullptr;

	/**
	 * @brief 남은 적 수 알림이 사라질 때까지 남은 표시 시간(초).
	 */
	TUK::F32 enemyRemainingDisplayRemaining = 0.0f;

	/**
	 * @brief 우하단 미니맵을 렌더링하는 직교 투영 카메라.
	 */
	TUK::Camera* minimapCamera = nullptr;

	/**
	 * @brief 미니맵 상단에 X, Y, Z 축 이름을 표시하는 텍스트 뷰.
	 */
	std::array<TUK::TextView*, 3> minimapCoordinateLabels{};

	/**
	 * @brief 축 이름 옆에 플레이어 월드 좌표값을 표시하는 텍스트 뷰.
	 */
	std::array<TUK::TextView*, 3> minimapCoordinateValues{};

	/**
	 * @brief 글자 크기 1을 기준으로 환산한 좌표 표시용 ASCII 문자의 가로 전진 거리.
	 */
	std::array<TUK::F32, 128> minimapCoordinateGlyphAdvances{};

	/**
	 * @brief 미니맵 뷰포트가 확대 상태인지 여부.
	 */
	bool isMinimapExpanded = false;

	/**
	 * @brief 메뉴 복귀 입력 콜백을 해제할 때 사용하는 식별자.
	 */
	TUK::InputAction::ActionCallback::ListenerId cancelListenerId = -1;

	/**
	 * @brief 일시정지 전에 적용되던 시간 배율.
	 */
	std::optional<TUK::F32> timeScaleBeforePause;

	/**
	 * @brief 일시정지로 비활성화한 전투 컴포넌트.
	 */
	std::unordered_set<TUK::ComponentBase*> pausedComponents;
};

inline TUK::USize World_LevelBase::GetEnemyCount() const noexcept
{
	return enemyCount;
}
