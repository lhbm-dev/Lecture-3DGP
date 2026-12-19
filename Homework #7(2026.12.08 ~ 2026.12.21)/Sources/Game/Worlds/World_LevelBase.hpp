/**
 * @file
 * @brief 전투 스테이지의 환경 구성, HUD, 입력 및 결과 전환을 선언합니다.
 */

#pragma once

#include <array>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

#include <wrl/client.h>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/UI.hpp"

class DirectionalLightActor;
class HudGaugeActor;
class MinimapCameraController;
class ParticleEffectActor;

class PlayerCameraController;
class SkyboxActor;

/**
 * @class World_LevelBase
 * @brief 전투 스테이지의 환경 구성, HUD, 입력 및 결과 전환을 제공합니다.
 */
class World_LevelBase : public TUK::WorldBase
{
public:
	TUK_WORLD;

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
	 * @param[in] context 스테이지 초기화에 필요한 서브시스템을 조회할 컨텍스트
	 * @return 시작 시 배치한 적의 수
	 */
	[[nodiscard]] virtual TUK::USize CreateLevel(const TUK::SystemContext& context) = 0;

	/**
	 * @brief 적 파괴 시 남은 적 수 알림 문구에 표시할 적 유닛 복수 명칭을 반환합니다.
	 * @return 적 유닛 복수 영문 명칭(예: "mechs", "aircraft")
	 */
	[[nodiscard]] virtual std::string_view GetEnemyUnitPluralName() const noexcept = 0;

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
	 * @param[in] height 카메라의 시작 높이
	 * @return 생성한 카메라 컨트롤러
	 */
	[[nodiscard]] PlayerCameraController* CreatePlayerCamera(TUK::F32 height);

	/**
	 * @brief 지정한 큐브맵으로 스카이박스를 생성합니다.
	 * @param[in] name 스카이박스 액터 이름
	 * @param[in] cubemapPath 큐브맵 에셋 경로
	 * @return 생성한 스카이박스 액터
	 */
	SkyboxActor* CreateSkybox(std::string_view name, const std::filesystem::path& cubemapPath);

	/**
	 * @brief 천체와 하늘의 전환 레이어, 방향광을 스테이지 시간에 연결합니다.
	 * @param[in,out] skybox 해 또는 달을 표시하는 스카이박스
	 * @param[in,out] transitionSky 천체가 떠 있는 동안 기본 하늘 위에 합성할 하늘 레이어
	 * @param[in] localDirection 큐브맵에서 천체의 중심을 향하는 방향
	 * @param[in] orbitCenter 방향광이 바라볼 궤도 중심
	 * @param[in] orbitRadius 궤도 중심에서 방향광 액터까지의 거리
	 * @param[in] color 직접광 색상
	 * @param[in] intensity 천체가 지평선에서 충분히 높을 때의 직접광 세기
	 * @param[in] ambientColor 주변광 색상
	 */
	void CreateCelestialEnvironment(
		SkyboxActor* skybox,
		TUK::SkyboxRenderer* transitionSky,
		const TUK::Vector3D<TUK::F32>& localDirection,
		const TUK::Vector3D<TUK::F32>& orbitCenter,
		TUK::F32 orbitRadius,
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
	[[nodiscard]] HudGaugeActor* CreateHudGauge(
		const TUK::SystemContext& context,
		TUK::AssetSubsystem* assets,
		TUK::USize row,
		std::string_view namePrefix,
		const TUK::ColorRGBA<TUK::F32>& fillColor,
		std::string_view labelText = {},
		TUK::F32 extraOffsetY = 0.0f);

	/**
	 * @brief 메시 계층에 두 단계의 상세도와 선택적 화면 크기 컬링을 적용합니다.
	 * @param[in,out] actor 적용할 계층의 루트 액터
	 * @param[in] lod1 첫 번째 상세도 메시
	 * @param[in] lod2 두 번째 상세도 메시
	 * @param[in] lod1Ratio 첫 번째 상세도의 화면 높이 비율
	 * @param[in] lod2Ratio 두 번째 상세도의 화면 높이 비율
	 * @param[in] cullRatio 컬링할 화면 높이 비율, 0이면 기존 값을 유지
	 */
	void AttachHierarchyLODs(
		TUK::Actor* actor,
		const TUK::MeshAsset* lod1,
		const TUK::MeshAsset* lod2,
		TUK::F32 lod1Ratio,
		TUK::F32 lod2Ratio,
		TUK::F32 cullRatio = 0.0f) const;

	/**
	 * @brief 지정한 플레이어의 발사 대기 시간과 재장전 시간을 HUD에 연결합니다.
	 * @tparam TController 플레이어의 무기 타이머를 제공하는 제어 컴포넌트
	 * @param[in] context 게이지를 배치할 디스플레이에 접근할 시스템 컨텍스트
	 * @param[in,out] assets 게이지 에셋을 불러올 서브시스템
	 * @param[in,out] player 구성 완료 시 제어 컴포넌트를 제공할 플레이어
	 * @param[in] cooldownLabel 발사 대기 게이지의 라벨
	 */
	template <typename TController>
	void CreateWeaponGauges(
		const TUK::SystemContext& context,
		TUK::AssetSubsystem* assets,
		TUK::Character* player,
		std::string_view cooldownLabel);

private:
	/**
	 * @struct FocusMaskTarget
	 * @brief 표적 마스크의 텍스처와 렌더 타깃 뷰를 보관합니다.
	 */
	struct FocusMaskTarget
	{
		/**
		 * @brief 화면 공간 마스크를 저장하는 텍스처.
		 */
		TUK::GPUTexture2D texture;

		/**
		 * @brief 마스크 텍스처를 그리는 데 사용할 디스크립터 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> renderTargetViews;
	};

	/**
	 * @struct CelestialEnvironment
	 * @brief 천체, 하늘 전환 레이어와 방향광의 궤도 설정을 정의합니다.
	 */
	struct CelestialEnvironment
	{
		/**
		 * @brief 천체를 그리는 스카이박스.
		 */
		SkyboxActor* skybox;

		/**
		 * @brief 천체가 떠 있는 동안 기본 하늘 위에 합성할 하늘 레이어.
		 */
		TUK::SkyboxRenderer* transitionSky;

		/**
		 * @brief 천체에서 스테이지를 비추는 방향광.
		 */
		DirectionalLightActor* light;

		/**
		 * @brief 큐브맵에서 천체의 중심을 향하는 단위 벡터.
		 */
		TUK::Vector3D<TUK::F32> localDirection;

		/**
		 * @brief 월드 공간에서 방향광이 바라보는 지점.
		 */
		TUK::Vector3D<TUK::F32> orbitCenter;

		/**
		 * @brief 월드 공간에서 궤도 중심과 방향광 사이의 거리.
		 */
		TUK::F32 orbitRadius;

		/**
		 * @brief 천체 중심을 시작 쪽 지평선까지 내리는 X축 회전 각도.
		 */
		TUK::F32 risingPitch;

		/**
		 * @brief 지평선 부근의 감쇠를 적용하기 전 직접광 세기.
		 */
		TUK::F32 intensity;
	};

	/**
	 * @brief 스테이지 시간에 맞춰 천체의 회전과 직접광을 갱신하고 하늘의 전환 레이어를 합성합니다.
	 */
	void UpdateCelestialEnvironment();

	/**
	 * @brief 무기 타이머 변경을 게이지에 연결합니다.
	 * @param[in,out] gauge 남은 시간을 표시할 게이지, 널이면 연결을 생략
	 * @param[in,out] timerChanged 남은 시간이 변경되면 발생하는 이벤트
	 * @param[in] duration 타이머의 전체 시간(초)
	 */
	void BindWeaponGauge(HudGaugeActor* gauge, TUK::Delegate<TUK::F32>& timerChanged, TUK::F32 duration);
	/**
	 * @brief 내구도가 충분한 채움 바의 색상.
	 */
	static inline const TUK::ColorRGBA<TUK::F32> HEALTH_GAUGE_NORMAL_COLOR{ 0.32f, 0.72f, 0.20f, 0.95f };

	/**
	 * @brief 내구도가 낮은 채움 바의 색상.
	 */
	static inline const TUK::ColorRGBA<TUK::F32> HEALTH_GAUGE_LOW_COLOR{ 0.74f, 0.15f, 0.075f, 0.95f };

	/**
	 * @brief 수리 중이 아닐 때 표시하는 내구도 라벨.
	 */
	static constexpr std::string_view HEALTH_GAUGE_LABEL = "DURABILITY";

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

	/**
	 * @brief 현재 렌더 타깃의 해상도에 맞는 표적 마스크를 준비합니다.
	 * @param[in] device 텍스처와 렌더 타깃 뷰를 생성할 그래픽 장치
	 * @param[in] bounds 현재 렌더 타깃의 전체 영역
	 * @return 마스크를 사용할 수 있으면 참
	 */
	[[nodiscard]] bool PrepareFocusMask(const TUK::GPUDevice& device, const D3D12_RECT& bounds);

	/**
	 * @brief 지정한 표적의 투영 실루엣 바깥에 흰색 테두리를 합성합니다.
	 * @param[in,out] context 렌더링 서브시스템에 접근할 시스템 컨텍스트
	 * @param[in] target 테두리를 표시할 표적
	 */
	void RenderFocusTargetOutline(TUK::SystemContext& context, const TUK::Actor* target);

#ifdef _DEBUG
	/**
	 * @brief 화면 좌측의 디버그 토글 안내 텍스트 위치와 활성 상태를 갱신합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 */
	void UpdateDebugOverlayHud(const TUK::SystemContext& context);

	/**
	 * @brief 지정한 키에 디버그 설정 전환과 HUD 갱신을 연결합니다.
	 * @param[in,out] input 입력 동작을 등록할 서브시스템
	 * @param[in] actionName 입력 동작 이름
	 * @param[in] key 전환에 사용할 키
	 * @param[in] onToggle 설정을 전환할 콜백
	 */
	void RegisterDebugToggle(
		TUK::InputSubsystem* input,
		std::string_view actionName,
		TUK::KeyCode key,
		const TUK::Action<>& onToggle);

	/**
	 * @brief 화면 좌측의 메시 렌더·컬링·LOD 통계 텍스트를 갱신합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 */
	void UpdateDebugStatsHud(const TUK::SystemContext& context);

	/**
	 * @brief 모든 적군의 디버그 외곽선을 건물 뒤 투시 포함으로 그립니다.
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
	 * @brief 적 헬기의 접촉 위치에 파괴 그을음을 투영합니다.
	 * @param[in,out] target 기체가 부딪힌 지형 또는 건물
	 * @param[in] point 접촉점의 월드 위치
	 * @param[in] normal 접촉한 표면의 바깥쪽 월드 단위 법선
	 */
	void LeaveEnemyCrashScorch(
		TUK::Actor* target,
		const TUK::Vector3D<TUK::F32>& point,
		const TUK::Vector3D<TUK::F32>& normal);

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
	 * @brief 지정한 위치에 폭발 입자와 점광원을 배치합니다.
	 * @param[in] actor 폭발을 일으킨 액터
	 * @param[in] position 폭발 입자를 방출할 월드 위치
	 * @param[in] trackStageClear 스테이지 클리어 대기 카운트에 포함할지 여부
	 */
	void SpawnDestructionExplosion(
		const TUK::Actor* actor,
		const TUK::Vector3D<TUK::F32>& position,
		bool trackStageClear);

	/**
	 * @brief 적 파괴 효과가 종료될 때까지 스테이지 결과 전환을 늦춥니다.
	 * @param[in,out] effect 종료를 추적할 파티클 효과
	 */
	void TrackDestructionEffect(ParticleEffectActor* effect);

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
	 * @brief 건물 모델과 LOD를 불러오고 배치에 사용할 경계를 계산합니다.
	 * @param[in,out] assets 건물 에셋을 불러올 서브시스템
	 * @return 모델을 정상적으로 불러온 건물 원형 목록
	 */
	[[nodiscard]] std::vector<BuildingPrototype> LoadBuildingPrototypes(TUK::AssetSubsystem* assets) const;

	/**
	 * @brief 이미 점유된 영역과 지형 경사를 고려해 건물 위치를 찾습니다.
	 * @param[in] terrain 경사와 높이를 샘플링할 지형
	 * @param[in] prototype 건물 크기와 필요 여유 범위
	 * @param[in] occupiedZones 기존 건물과 시작 지점의 점유 영역
	 * @param[in] halfWidth 건물 배치에 사용할 지형의 반너비
	 * @param[in] halfDepth 건물 배치에 사용할 지형의 반깊이
	 * @return 배치 가능한 위치, 찾지 못하면 빈 값
	 */
	[[nodiscard]] std::optional<TUK::Vector3D<TUK::F32>> FindBuildingPosition(
		const TUK::Terrain* terrain,
		const BuildingPrototype& prototype,
		std::span<const OccupiedCircle> occupiedZones,
		TUK::F32 halfWidth,
		TUK::F32 halfDepth) const;

	/**
	 * @brief 확정된 위치에 건물을 생성하고 충돌체·상세도·체력을 구성합니다.
	 * @param[in] prototype 건물에 적용할 모델과 구성 정보
	 * @param[in] position 건물의 배치 위치
	 * @param[in] index 건물 이름에 사용할 0부터 시작하는 배치 번호
	 * @return 건물을 생성했으면 참
	 */
	[[nodiscard]] bool SpawnBuilding(
		const BuildingPrototype& prototype,
		const TUK::Vector3D<TUK::F32>& position,
		TUK::USize index);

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
	 * @brief 현재 스테이지의 천체와 방향광 설정.
	 */
	std::optional<CelestialEnvironment> celestialEnvironment;

	/**
	 * @brief 미니맵 외곽 드롭 섀도우와 내부 가장자리 음영을 그리는 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> minimapShadowPipeline;

	/**
	 * @brief 피격 자국에 사용하는 그을음 텍스처.
	 */
	const TUK::TextureAsset* impactScorchTexture = nullptr;

	/**
	 * @brief 지형과 독립적으로 메시 표면에 그을음을 투영하는 컴포넌트.
	 */
	TUK::DecalProjector* meshDecalProjector = nullptr;

	/**
	 * @brief 플레이어 기체 파괴 시 지형에 남기는 대형 그을음 텍스처.
	 */
	const TUK::TextureAsset* playerDestructionScorchTexture = nullptr;

	/**
	 * @brief 적 기체 파괴 시 지형에 남기는 대형 그을음 텍스처.
	 */
	const TUK::TextureAsset* enemyDestructionScorchTexture = nullptr;

	/**
	 * @brief 해당 월드에서 표시 전환을 갱신할 게이지 목록.
	 */
	std::vector<HudGaugeActor*> hudGauges;

	/**
	 * @brief 플레이어 체력을 표시하는 하단 게이지 바.
	 */
	HudGaugeActor* hpGauge = nullptr;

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

	/**
	 * @brief 표적을 구성하는 메시를 하나의 마스크로 그리는 그래픽 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> focusMaskPipeline;

	/**
	 * @brief 마스크 바깥쪽에 흰색 테두리를 합성하는 그래픽 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> focusOutlinePipeline;

	/**
	 * @brief 현재 렌더 타깃과 같은 해상도의 표적 마스크.
	 */
	std::optional<FocusMaskTarget> focusMask;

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
	 * @brief 가시 영역의 디버그 적군 외곽선을 그리는 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> enemyOutlineVisiblePipeline;

	/**
	 * @brief 가려진 디버그 적군 외곽선을 투시해 그리는 파이프라인.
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
	MinimapCameraController* minimapController = nullptr;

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


template <typename TController>
void World_LevelBase::CreateWeaponGauges(
	const TUK::SystemContext& context,
	TUK::AssetSubsystem* assets,
	TUK::Character* player,
	std::string_view cooldownLabel)
{
	constexpr TUK::USize COOLDOWN_ROW = 0;
	constexpr TUK::USize RELOAD_ROW = 1;

	HudGaugeActor* cooldownGauge = CreateHudGauge(
		context,
		assets,
		COOLDOWN_ROW,
		"Fire Cooldown Gauge",
		TUK::ColorRGBA<TUK::F32>(0.88f, 0.42f, 0.08f, 0.95f),
		cooldownLabel);
	HudGaugeActor* reloadGauge = CreateHudGauge(
		context,
		assets,
		RELOAD_ROW,
		"Reload Gauge",
		TUK::ColorRGBA<TUK::F32>(0.16f, 0.42f, 0.84f, 0.95f),
		"RELOADING...");
	if (!cooldownGauge && !reloadGauge)
	{
		return;
	}

	player->OnComponentsReady().AddListener(
		[this, cooldownGauge, reloadGauge](TUK::Character* actor)
		{
			TController* controller = actor->GetComponent<TController>();
			ASSERT_FMT(controller, "플레이어 제어 컴포넌트를 찾을 수 없습니다.");

			BindWeaponGauge(cooldownGauge, controller->OnFireCooldownChanged(), controller->GetFireInterval());
			BindWeaponGauge(reloadGauge, controller->OnReloadTimeChanged(), controller->GetReloadDuration());
		});
}
