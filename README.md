# 6번 과제

5차 과제 프레임워크에 기하 셰이더 빌보드, 헐·도메인 셰이더 테셀레이션 LOD, 컴퓨트 셰이더 GPU 파티클, 메시 LOD, 데칼·후처리와 플러그인·독립 물리·액터 기반 구조를 도입한 3D 전차·헬기 슈팅 게임 *(3D게임프로그래밍 2 · 2차 과제)*

## 개요

5차 과제의 텍스처 매핑·DXC 파이프라인을 확장해 Direct3D 12의 기하 셰이더(`gs_6_0`), 헐·도메인 셰이더(`hs_6_0`/`ds_6_0`), 컴퓨트 셰이더(`cs_6_0`) 파이프라인을 전면 도입했다. 싱글톤을 제거하고 `SystemContext`와 `PluginBase` 조립 구조, 독립 `Physics` 모듈, `Actors`·`UI` 계층, 상태 기반 애니메이션(`AnimatorController`), `Content/` 에셋 체계로 프레임워크를 재정비했으며, 암석 전차 스테이지(`World_LevelRock`)와 초원 헬기 스테이지(`World_LevelGrass`)에 데칼·점 광원·부스터 잔상·직교 미니맵·전투 HUD·디버그 시각화를 구현했다.

## 주요 구현 기능

- **프레임워크 구조 개선 (`Core`, `Actors`, `UI`, `Physics`)**
  - **시스템 컨텍스트와 플러그인 조립**: 중앙 싱글톤을 제거하고 생명주기 콜백에 `SystemContext`를 전달해 엔진·앱 서브시스템을 조회. `PluginBase` 기반으로 `MyEngine`(`PlatformPlugin`, `RenderPlugin`)과 `MyGame`(`InputPlugin`, `WorldPlugin`, `AssetPlugin`, `PhysicsPlugin`)을 모듈 단위로 구성
  - **액터·컴포넌트 및 UI 계층 확장**: `Actor`·`Character`·`WorldBase`·`ComponentBase` 파생 구조와 `UIElement`·`RectTransform`·`Widget`·`ImageWidget`·`TextWidget` UI 체계 도입, `Resources/` → `Content/` 경로 개편 및 한국어 Doxygen 주석 정비
  - **독립 물리 서브시스템**: `PhysicsSubsystem`에 충돌체(`BoxCollider`, `SphereCollider`, `TerrainCollider`) 등록, 충돌 레이어, 대상 필터 기반 `Raycast`, 고정 시간 간격 접촉 단계(`ENTER`/`STAY`/`EXIT`) 및 트리거 구분, 공간 후보 탐색 최적화 구현
  - **컴퓨트 파이프라인과 다중 카메라 동기화**: `GPUComputePipeline` 및 `ParticleSimulator` 도입. `COMMON` ↔ `UNORDERED_ACCESS`(UAV) / `NON_PIXEL_SHADER_RESOURCE`(SRV) 상태 전환과 프레임 번호 중복 검사를 통해 메인 카메라·미니맵 다중 렌더 패스에서도 프레임당 1회만 시뮬레이션 디스패치

- **렌더링 파이프라인 및 시각 기술 (`Graphics`, `Content/Shaders`)**
  - **기하 셰이더 기반 빌보드**: `Billboard.hlsl`(`gs_6_0`)에서 `PointList` 단일 입력 점을 뷰 공간 4정점 `TriangleStream` 쿼드로 동적 확장하고, `4×2` 스프라이트 시트 프레임 인덱스를 UV로 변환해 헬기 총구 섬광과 폭발 빌보드 구현
  - **시야 기반 테셀레이션 LOD**: 3제어점 패치 토폴로지(`TessellationHull.hlsl`, `TessellationTerrain.hlsl`, `TessellationMesh.hlsl`)로 절두체 이탈 비트 기반 공유 변 분할 계수를 일치시키고, 도메인 셰이더(`TerrainDS`)에서 충돌 메시와 동일한 삼각형 대각선 기준으로 지형 높이를 보간
  - **메시 LOD 및 절두체 컬링**: 원근 카메라 화면 높이 비율(일반 건물 22%/10% 등)과 6% 히스테리시스로 건물·성벽·망루·기체의 LOD 메시를 교체하고, `BoundingFrustum` 기반 시야 절두체 컬링 적용
  - **하늘·구름 레이어 및 점 광원**: 낮·밤 스카이박스 큐브맵 합성에 독립 회전하는 구름 레이어(`RetroCloudLayer.dds`)와 색상 틴트를 추가. 방향광 외에 `PointLight`(`LightBase`)를 도입해 총구 섬광과 폭발 위치에 감쇠 커브 애니메이션 점 광원 부착

- **애니메이션, GPU 파티클, 후처리 및 데칼 (`Actors`, `Graphics`, `Game`)**
  - **상태 머신 기반 애니메이션**: `AnimatorController`·`AnimationCurve`로 전차 정지/주행/발사 반동과 주행 속도 비례 궤도 재생, 헬기 순항(`1.0x`) ↔ 부스터(`1.45x`, `0.08초` 전환) 로터 회전 구현
  - **부스터 잔상 및 화면 후처리**: 부스터 이동 중 메시 자세·월드 행렬 스냅샷을 누적해 잔상을 그리는 `PlayerAfterimage`(`BoostAfterimage.hlsl`)와 화면 가장자리 블러 후처리(`EdgeBlur.hlsl`) 구현
  - **GPU 파티클과 다단계 폭발 연출**: `ParticlesSimulation.hlsl`(`cs_6_0`)에서 파괴 시 112개 파편의 포물선·중력 궤적과 연기를 갱신하고 `ParticleRenderer` 인스턴싱으로 출력. 파편·연기·시차 폭발을 조합해 파괴 연출 구성
  - **궤도 자국과 피격·파괴 그을음 데칼**: 직교 투영 타일 렌더 타깃(`DecalProjector`, `DecalTerrain.hlsl`)으로 굴곡진 지형 위 전차 궤도 자국(`TerrainDecalTrail`)과 지면 그을음을 누적(신규 타일만 초기화). 건물·메시 표면은 광선/직교 투영(`DecalMesh.hlsl`)으로 피격 및 플레이어·적군별 파괴 그을음 표시

- **레벨, 전투 AI, HUD 및 디버그 시각화 (`Game`)**
  - **타이틀 및 전투 스테이지**: 기체 전환 시 360° 공전 카메라와 낮·밤 환경 전환이 동작하는 `World_Title`, 파괴 가능 건물(최대 120동)·외곽 성벽 및 망루·적 전차 10대를 배치한 `World_LevelRock`, 야간 초원 공중전·적 헬기 10대를 배치한 `World_LevelGrass`, 공통 결과 월드(`World_ResultBase`, `World_LevelClear`, `World_LevelFail`) 및 암전·로딩 전환(`WorldTransition`) 구현
  - **적 AI와 발사체 충돌 판정**: `TargetTracker`로 탐지·해제 거리를 분리하고, 적 전차(교전 거리 유지·포구 정렬 사격)와 적 헬기(거리 보정·`3.5~6.5초` 주기 좌우 선회) AI를 구분. `ProjectileController`는 프레임 간 이동 구간 레이캐스트로 지형·건물·기체 피격 및 건물 파괴를 처리
  - **직교 미니맵과 전투 HUD**: `MinimapCameraController` 직교 카메라 및 `M` 키 확대·축소(`MinimapBorderShadow.hlsl`), 3분 제한 시간 타이머(1분 펄스·30초 경고·10초 적색 강조), `FPS`·좌표, 내구도(`DURABILITY`) 및 `R` 키 자가 수리(`REPAIRING...`, 초당 1 회복), 발사 쿨다운(`COOLDOWN...`/`CHAMBERING...`)·완전 재장전(`RELOADING...`), 남은 적 수 알림, 피격 누적 연기(`DamageSmokeEmitter`), `Space` 일시 정지 구현
  - **디버그 렌더링**: Debug 빌드에서 숫자키 `[1]~[9]`로 적 탐지 범위, 메시 LOD 색상, 메시 경계, 물리 충돌체, 테셀레이션 와이어프레임(마우스 휠로 분할 비율 조절), 적군 투시 외곽선, AI 조준선, 렌더·LOD 통계, 발사체 레이캐스트 궤적·포구 기즈모를 개별 토글

## 조작 방법 및 화면 구성

### 디스플레이

- **해상도:** `1280 × 720` (클라이언트 영역)
- **창 모드:** 테두리가 있는 고정 크기 창(Windowed)

### 화면 구성

- **타이틀 월드 (`World_Title`):** 전차·헬기 전시 모델, 선택 전환 시 360° 공전 카메라 및 낮·밤 스카이박스·독립 구름 회전 배경 위 `PLAY WITH MECH`, `PLAY WITH AIRCRAFT`, `EXIT` 메뉴 배치
- **암석 전차 레벨 (`World_LevelRock`):** 낮 시간대 암석 지형과 외곽 성벽·망루, 건물(최대 120동) 환경에서 적 전차 10대와 교전(제한 시간 3분, 전멸 시 클리어)
- **초원 헬기 레벨 (`World_LevelGrass`):** 밤 시간대 초원 지형과 건물 환경에서 적 헬기 10대와 공중전(제한 시간 3분, 전멸 시 클리어)
- **결과 월드 (`World_LevelClear` / `World_LevelFail`):** `RETURN TO TITLE` 선택 또는 `ESC` 키 입력 시 타이틀 복귀

### 조작키

#### 모드별 조작

| 입력 | 전차 모드 (`PLAY WITH MECH`) | 헬기 모드 (`PLAY WITH AIRCRAFT`) |
| --- | --- | --- |
| `W` / `S` *(또는 `↑` / `↓`)* | 전진 / 후진 | 전진 / 후진 |
| `A` / `D` *(또는 `←` / `→`)* | 차체 좌회전 / 우회전 | 좌 / 우 이동 |
| `마우스 이동` | 포탑·포신 조준 | 비행 방향 조절 |
| `마우스 좌클릭` | 누를 때 포탄 발사 | 누르고 있는 동안 연속 발사 |

#### 공통 조작

| 입력 | 동작 |
| --- | --- |
| `마우스 우클릭` | 누르는 동안 1인칭 시점 및 크로스헤어 조준, 놓으면 3인칭 복귀 |
| `Left Shift` | 누르는 동안 부스터 사용 (잔상 및 화면 가장자리 블러) |
| `R` | 누르는 동안 자가 수리 (초당 1 회복) |
| `M` | 미니맵 확대·축소 전환 |
| `Space` | 일시 정지·재개 |
| `L` | 메시 LOD 디버그 색상 표시 토글 |
| `ESC` | 타이틀 월드 복귀 |

#### Debug 빌드 전용 디버그 시각화 토글

| 입력 | 동작 |
| --- | --- |
| `1` | 적군 탐지·해제 반경 기즈모 (`Enemy Ranges`) |
| `2` | 메시 LOD 단계 색상 (`Mesh LOD`) |
| `3` | 메시 경계 상자 기즈모 (`Mesh Bounds`) |
| `4` | 물리 충돌체 기즈모 (`Colliders`) |
| `5` / `마우스 휠` | 테셀레이션 와이어프레임 (`Tessellation`) / 휠로 분할 비율 조절 |
| `6` | 적군 외곽선 투시 (`Enemy Outline`) |
| `7` | AI 추적·조준선 (`AI Aim Lines`) |
| `8` | 렌더·LOD 통계 (`Render/LOD Stats`) |
| `9` | 발사체 레이캐스트 궤적·포구 기즈모 (`Projectile Rays`) |

## 개발 환경

| 항목 | 내용 |
| --- | --- |
| 플랫폼 | Windows (`x64` / `Win32`) |
| 빌드 환경 | Visual Studio / MSVC (`v143`) |
| 언어 표준 | C++ Latest (`/std:c++latest`), C Latest (`/std:clatest`) |
| Windows SDK | Windows 10 SDK (`10.0`) |
| 디버깅 작업 디렉터리 | `$(OutDir)` (빌드 시 `Content/`·컴파일 셰이더·런타임 DLL 자동 복사) |
| 셰이더 | HLSL (`Content/Shaders/*.hlsl`, 빌드 시 DXC `vs_6_0`/`hs_6_0`/`ds_6_0`/`gs_6_0`/`ps_6_0`/`cs_6_0` 사전 컴파일) |
| 솔루션 | [`Lecture-3DGP.slnx`](./Lecture-3DGP.slnx) |

## 디렉터리 및 파일 구조

```text
Homework #6(2026.11-13 ~ 2026.12.11)/
├── Content/                                        # 텍스처(.dds), 큐브맵, 폰트, 모델·메시·머티리얼·애니메이션(.tuk*), 지형, HLSL 셰이더
├── External/                                       # 내장 외부 라이브러리·도구·재배포 패키지
└── Sources/                                        # C++ 소스 및 Unity 에셋 익스포터 코드
    ├── Framework/                                  # 플러그인 기반 서브시스템·RHI·물리·액터·UI·콘텐츠 프레임워크
    │   ├── Actors/                                 # 월드, 액터·캐릭터·컴포넌트, 변환, 지형·애니메이터
    │   │   ├── Actor.hpp / .cpp                    # 컴포넌트 소유 및 계층·태그·레이어 관리 액터
    │   │   ├── Animator.hpp / .cpp                 # 상태 머신·클립·스칼라 커브 애니메이션 재생 컴포넌트
    │   │   ├── Character.hpp / .cpp                # 전투·이동 기체용 파생 캐릭터 기반
    │   │   ├── ComponentBase.hpp                   # 액터 부착 컴포넌트 생명주기·렌더 콜백 기반
    │   │   ├── Terrain.hpp / .cpp                  # 지형 에셋 연결 및 월드 높이·법선 조회 컴포넌트
    │   │   ├── Transform.hpp / .cpp                # 부모·자식 계층 기반 로컬·월드 변환
    │   │   ├── WorldBase.hpp / .cpp                # 액터·카메라·광원 관리 및 갱신·렌더링 기반 월드
    │   │   ├── WorldPlugin.hpp                     # 월드 서브시스템 등록 및 렌더 콜백 연결 플러그인
    │   │   └── WorldSubsystem.hpp / .cpp           # 월드 등록·전환 및 프레임 실행 관리
    │   ├── Content/                                # 에셋 플러그인·서브시스템 및 타입별 에셋·임포터
    │   │   ├── Editor/                             # Unity 커스텀 에디터 바이너리(.tuk*) 익스포터
    │   │   │   ├── TUKAnimationExporter.cs / Window.cs
    │   │   │   ├── TUKBinaryWriter.cs
    │   │   │   ├── TUKCubemapExporter.cs / Window.cs
    │   │   │   ├── TUKExporter.cs / Window.cs
    │   │   │   ├── TUKFontExporter.cs / Window.cs
    │   │   │   ├── TUKMaterialExporter.cs / Window.cs
    │   │   │   ├── TUKMeshExporter.cs / Window.cs
    │   │   │   └── TUKModelExporter.cs / Window.cs
    │   │   ├── AnimationClip.hpp / Importer.hpp/.cpp # TRS 키프레임·커브·이벤트 애니메이션 클립 에셋·임포터
    │   │   ├── AnimationCurve.hpp                  # 스칼라 커브 보간 정의
    │   │   ├── AnimationPlayback.hpp               # 애니메이션 반복·재생 모드 정의
    │   │   ├── AnimatorController.hpp / .cpp       # 파라미터·상태·전환 조건 기반 애니메이션 상태 머신
    │   │   ├── Asset.hpp / AssetImporter.hpp / AssetPath.hpp
    │   │   ├── AssetPlugin.hpp / .cpp              # 에셋 서브시스템·표준 임포터 등록 플러그인
    │   │   ├── AssetSubsystem.hpp / .cpp           # 타입별 임포터 등록 및 경로별 캐시 관리
    │   │   ├── BitmapFontAsset.hpp / Importer.hpp/.cpp
    │   │   ├── CubemapAsset.hpp / Importer.hpp/.cpp
    │   │   ├── MaterialAsset.hpp/.cpp / Importer.hpp/.cpp
    │   │   ├── MeshAsset.hpp/.cpp / Importer.hpp/.cpp
    │   │   ├── ModelAsset.hpp/.cpp / Importer.hpp/.cpp
    │   │   ├── ShaderAsset.hpp/.cpp / Importer.hpp/.cpp
    │   │   ├── TerrainAsset.hpp/.cpp / Importer.hpp/.cpp
    │   │   └── TextureAsset.hpp/.cpp / Importer.hpp/.cpp
    │   ├── Core/                                   # 엔진·앱 생명주기, 시스템 컨텍스트, 플러그인, 유틸리티
    │   │   ├── App.hpp / .cpp / AppSubsystem.hpp
    │   │   ├── Assert.hpp / BinaryReader.hpp/.cpp / Delegate.hpp / Logger.hpp/.cpp / Types.hpp
    │   │   ├── Engine.hpp / .cpp / EngineSubsystem.hpp
    │   │   └── PluginBase.hpp / Subsystem.hpp / System.hpp / SystemContext.hpp / SystemStatus.hpp
    │   ├── Graphics/                               # DirectX 12 RHI 래퍼, 렌더러, 데칼, GPU 파티클
    │   │   ├── BillboardRenderer.hpp / .cpp        # 기하 셰이더 기반 카메라 정면 스프라이트 빌보드 렌더러
    │   │   ├── Camera.hpp / .cpp                   # 원근·직교 투영 카메라 및 뷰포트·시저 제어 컴포넌트
    │   │   ├── DecalProjector.hpp / .cpp           # 직교 타일 지형 데칼 및 메시 표면 데칼 투영기
    │   │   ├── DirectionalLight.hpp/.cpp / PointLight.hpp/.cpp / LightBase.hpp/.cpp
    │   │   ├── GPUBuffer.hpp/.cpp / GPUCommandBuffer.hpp/.cpp / GPUComputePipeline.hpp/.cpp
    │   │   ├── GPUConstants.hpp / GPUDevice.hpp/.cpp / GPUFence.hpp/.cpp / GPUGraphicsPipeline.hpp
    │   │   ├── GPUMesh.hpp/.cpp / GPUResource.hpp / GPUShader.hpp / GPUSwapChain.hpp/.cpp
    │   │   ├── GPUTarget.hpp / GPUTexture2D.hpp / MeshVertex.hpp
    │   │   ├── MeshRenderer.hpp / .cpp             # 메시 LOD, 테셀레이션, 절두체 컬링 및 디버그 렌더링
    │   │   ├── ParticleRenderer.hpp / .cpp         # GPU 파티클 버퍼 SRV 기반 인스턴싱 렌더러
    │   │   ├── ParticleSimulator.hpp / .cpp        # 컴퓨트 셰이더 UAV 파티클 시뮬레이션 및 중복 디스패치 방지
    │   │   ├── RenderPlugin.hpp/.cpp / RenderSubsystem.hpp/.cpp
    │   │   └── SkyboxRenderer.hpp / .cpp           # 큐브맵 스카이박스 및 색상 틴트 렌더러
    │   ├── Math/                                   # 벡터·행렬·쿼터니언·색상·경계 볼륨·절두체 수학 라이브러리
    │   │   ├── BoundingBox.hpp/.cpp / BoundingFrustum.hpp/.cpp / BoundingOrientedBox.hpp/.cpp / BoundingSphere.hpp/.cpp
    │   │   └── CollisionTypes.hpp / ColorRGB.hpp/.cpp / ColorRGBA.hpp/.cpp / Mathf.hpp / Matrix4x4.hpp/.cpp / Quaternion.hpp/.cpp / Vector2D~4D.hpp/.cpp
    │   ├── Physics/                                # 독립 물리 서브시스템 및 충돌체(Box/Sphere/Terrain)
    │   │   ├── BoxCollider.hpp/.cpp / SphereCollider.hpp/.cpp / TerrainCollider.hpp/.cpp / Collider.hpp/.cpp
    │   │   └── PhysicsPlugin.hpp/.cpp / PhysicsSubsystem.hpp/.cpp / PhysicsTypes.hpp
    │   ├── Platform/                               # Win32 디스플레이, 이벤트, 입력, 시간 서브시스템
    │   │   ├── Display.hpp/.cpp / DisplayEvents.hpp / DisplayOptions.hpp / DisplaySubsystem.hpp/.cpp
    │   │   ├── Event.hpp / EventSubsystem.hpp/.cpp / TimeSubsystem.hpp/.cpp
    │   │   └── InputAction.hpp / InputEvents.hpp / InputPlugin.hpp/.cpp / InputProvider.hpp / InputStates.hpp / InputSubsystem.hpp/.cpp / PlatformPlugin.hpp/.cpp
    │   ├── UI/                                     # 계층형 UI 위젯·레이아웃·버튼·이미지·텍스트
    │   │   ├── ButtonUI.hpp/.cpp / ImageView.hpp/.cpp / TextView.hpp/.cpp
    │   │   └── ImageWidget.hpp/.cpp / TextWidget.hpp/.cpp / RectTransform.hpp/.cpp / UIElement.hpp/.cpp / Widget.hpp/.cpp
    │   ├── Utilities/                              # 옵션 파라미터 및 시드 난수 유틸리티
    │   │   └── OptionParams.hpp / Random.hpp/.cpp
    │   └── Actors.hpp / Content.hpp / Core.hpp / Graphics.hpp / Math.hpp / Physics.hpp / Platform.hpp / UI.hpp / Utilities.hpp
    ├── Game/                                       # 전차·헬기 3D 슈팅 게임 구현
    │   ├── Actors/                                 # 카메라, 조명, 스카이박스, 지형, 파티클, 플레이어·적 기체 액터
    │   │   ├── CameraActor.hpp/.cpp / DirectionalLightActor.hpp/.cpp / SkyboxActor.hpp/.cpp / TerrainActor.hpp/.cpp
    │   │   ├── ParticleEffectActor.hpp / .cpp      # 파편·연기·폭발 GPU 파티클 이펙트 액터
    │   │   └── PlayerTank.hpp/.cpp / EnemyTank.hpp/.cpp / TankCharacter.hpp/.cpp / PlayerJet.hpp/.cpp / EnemyJet.hpp/.cpp
    │   ├── Components/                             # 조작, AI, 전투, 연출, 데칼, 미니맵 게임 컴포넌트
    │   │   ├── AutoRepairComponent.hpp/.cpp / AutoRotateComponent.hpp/.cpp / BuildingCollisionResolver.hpp/.cpp
    │   │   ├── DamageSmokeEmitter.hpp/.cpp / ExplosionEffect.hpp/.cpp / HealthComponent.hpp
    │   │   ├── MinimapCameraController.hpp/.cpp / PlayerAfterimage.hpp/.cpp / PlayerCameraController.hpp/.cpp
    │   │   ├── PlayerTankController.hpp/.cpp / EnemyTankController.hpp/.cpp / TankControllerBase.hpp/.cpp
    │   │   ├── PlayerJetController.hpp/.cpp / EnemyJetController.hpp/.cpp / JetControllerBase.hpp/.cpp
    │   │   └── ProjectileController.hpp/.cpp / TargetTracker.hpp/.cpp / TerrainDecalTrail.hpp/.cpp
    │   ├── Core/                                   # 게임 전용 엔진·앱 구성
    │   │   └── MyEngine.hpp/.cpp / MyGame.hpp/.cpp
    │   ├── UI/                                     # HUD 게이지 및 월드 화면 전환 UI
    │   │   └── BaseTransition.hpp/.cpp / Transition.hpp/.cpp / WorldTransition.hpp/.cpp / HudGaugeActor.hpp/.cpp
    │   ├── Worlds/                                 # 타이틀, 암석·초원 전투, 결과 월드
    │   │   ├── World_Title.hpp / .cpp              # 타이틀 메뉴, 기체 전환 공전 카메라 및 낮·밤·구름 연출
    │   │   ├── World_LevelBase.hpp / .cpp          # 전투 공통 환경, 건물·LOD, 미니맵, HUD, 디버그 토글 및 결과 전환
    │   │   ├── World_LevelRock.hpp / .cpp          # 암석 지형, 외곽 성벽·망루, 전차 전투 월드
    │   │   ├── World_LevelGrass.hpp / .cpp         # 야간 초원 지형, 헬기 공중전 월드
    │   │   └── World_ResultBase.hpp/.cpp / World_LevelClear.hpp/.cpp / World_LevelFail.hpp/.cpp
    │   └── Main.cpp                                # Win32 애플리케이션 진입점 및 디버그 콘솔 초기화
    ├── Precompiled.hpp / .cpp                      # 미리 컴파일된 헤더(PCH)
    └── Resources.hpp                               # Visual Studio 리소스 식별자
```

## 종속성

- **Windows SDK**
  - `DirectX 12` (`d3d12.lib`) / `DXGI` (`dxgi.lib`): GPU 그래픽스·컴퓨트 파이프라인 및 스왑 체인
  - `OLE32` (`ole32.lib`) / `WIC` (`windowscodecs.lib`): COM 초기화 및 이미지 코덱 지원
- **외부 라이브러리 (`External/`)**
  - `DirectX-Headers` / `DirectX-Guids`: DirectX 12 헬퍼(`d3dx12`) 및 GUID 정의
  - `DirectXMath`: SIMD 기반 3D 수학 연산
  - `DirectXTK12` / `DirectXTex` / `DirectXMesh`: DirectX 12 유틸리티, `.dds` 텍스처 로딩, 메시 처리
  - `DXC` (`dxcompiler.lib`, `dxcompiler.dll`, `dxil.dll`): HLSL 사전 컴파일(`vs_6_0`/`hs_6_0`/`ds_6_0`/`gs_6_0`/`ps_6_0`/`cs_6_0`) 및 런타임 리플렉션
  - `GameInput` (`gameinput.lib`): 키보드·마우스 입력 수집
  - `XAudio2 Redist` (`xaudio2_9redist.lib`, `xapobaseredist*.lib`): 오디오 런타임 링크 기반
