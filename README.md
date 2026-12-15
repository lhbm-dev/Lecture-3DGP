# 5번 과제

4차 과제 프레임워크에 텍스처 매핑, 알파 블렌딩, DXC 사전 컴파일·리플렉션과 On-Demand 에셋 파이프라인을 도입한 3D 탱크·제트기 슈팅 게임 *(3D게임프로그래밍 2 · 1차 과제)*

## 개요

4차 과제의 텍스처 없는 3D 씬에서 확장하여 `.dds` 텍스처 매핑, 스카이박스·빌보드·비트맵 글꼴 렌더링, 셰이더 기반 알파 블렌딩 추가. 반응형 이벤트·액션 입력, DXC 사전 컴파일 및 셰이더 리플렉션, Unity 커스텀 에디터 익스포터 기반 On-Demand 에셋 파이프라인 위에 탱크(낮)와 제트기(밤) 스테이지 구성.

## 주요 구현 기능

- **텍스처 매핑 및 알파 블렌딩**
  - `.dds` 텍스처 기반 PBR 머티리얼 매핑(`Standard.hlsl`)
  - 낮·밤 스카이박스 큐브맵(`SkyboxRenderer`) 알파 블렌딩 전환 및 암전 씬 전환 연출(`SceneTransition`)
  - 스프라이트 시트 격자 기반 빌보드 폭발 이펙트(`BillboardRenderer`)
  - 비트맵 글꼴 아틀라스(`BitmapFontAsset`) 및 UI 컴포넌트(`TextView`, `ButtonUI`, `ImageView`), Debug 빌드 충돌체·지형·UI 기즈모 렌더링
- **DXC 사전 컴파일 및 셰이더 리플렉션**
  - 빌드 단계에서 `dxc.exe`로 `.hlsl`을 Shader Model 6.0(`.vert.cso`, `.frag.cso`) 및 `.meta`로 사전 컴파일
  - 런타임 셰이더 리플렉션을 통한 정점 입력 레이아웃 및 파이프라인 상태 자동 구성
- **On-Demand 에셋 파이프라인 및 Unity 커스텀 익스포터**
  - 에셋과 GPU 리소스 핸들 분리 및 임포트 시점 종속성 해결(On-Demand 로딩)
  - Unity 커스텀 에디터 창(`TUK*ExporterWindow.cs`)을 통한 모델·메시·머티리얼·큐브맵·비트맵 글꼴·애니메이션 `.tuk*` 바이너리 내보내기
- **반응형 입력·이벤트 및 탱크·제트기 스테이지**
  - 구독형 이벤트 브로드캐스트(`EventSubsystem`) 및 `GameInput`·액션 바인딩 입력 시스템(`InputAction`)
  - 낮 시간대 완만한 지형 탱크 스테이지(`Scene_LevelTank`) 및 밤 시간대 험준한 지형 제트기 스테이지(`Scene_LevelJet`), 좌상단 HUD(`HP`, `LEFT`), 1인칭 조준점, 클리어/실패 씬 구성

## 조작 방법 및 화면 구성

### 디스플레이

- **해상도:** `800 × 600`
- **창 모드:** 테두리 있는 고정 크기 창(Windowed)

### 화면 구성

- **메인 메뉴 (`Scene_Title`):** 공전 카메라와 낮·밤 전환 스카이박스 배경 위 `PLAY WITH TANK`, `PLAY WITH JET`, `EXIT` 메뉴 배치
- **탱크 스테이지 (`Scene_LevelTank`):** 낮 시간대 완만한 지형에서 적 탱크 10대 격파 시 클리어 씬 이동
- **제트기 스테이지 (`Scene_LevelJet`):** 밤 시간대 험준한 지형에서 공중 적군 10대 격파, 지형 충돌 시 체력과 무관하게 즉시 게임 오버 처리
- **결과 화면 (`Scene_LevelClear` / `Scene_LevelFail`):** `RETURN TO TITLE` 선택 또는 `ESC` 키 입력 시 메인 메뉴 복귀

### 조작키

| 입력 | 탱크 모드 | 제트기 모드 |
| --- | --- | --- |
| `W` / `S` *(또는 `↑` / `↓`)* | 전진 / 후진 | 전진 / 후진 |
| `A` / `D` *(또는 `←` / `→`)* | Y축 좌 / 우 회전 | 좌 / 우 이동 |
| `Left Shift` | 부스터 (이동 속도 증가) | 부스터 (이동 속도 증가) |
| `마우스 이동` | 시점 조작 | 비행 궤도 회전 |
| `마우스 좌클릭` | 포탄 발사 | 탄환 발사 |
| `Enter` | 1인칭 / 3인칭 시점 전환 | 1인칭 / 3인칭 시점 전환 |
| `ESC` | 메인 메뉴(타이틀) 이동 | 메인 메뉴(타이틀) 이동 |

## 개발 환경

| 항목 | 내용 |
| --- | --- |
| 플랫폼 | Windows (`x64` / `Win32`) |
| 빌드 환경 | Visual Studio / MSVC (`v143`) |
| 언어 표준 | C++ Latest (`/std:c++latest`), C Latest (`/std:clatest`) |
| Windows SDK | Windows 10 SDK (`10.0`) |
| 디버깅 작업 디렉터리 | `$(OutDir)` (빌드 시 `Resources/`·컴파일 셰이더·런타임 DLL 자동 복사) |
| 셰이더 | HLSL (`Resources/Shaders/*.hlsl`, 빌드 시 DXC `vs_6_0`/`ps_6_0` 사전 컴파일) |
| 솔루션 | [`Lecture-3DGP.slnx`](./Lecture-3DGP.slnx) |

## 디렉터리 및 파일 구조

```text
Homework #5(2026.09.21 ~ 2026.11.13)/
├── External/                                       # 내장 외부 라이브러리·도구·재배포 패키지
├── Resources/                                      # 텍스처(.dds), 큐브맵, 폰트, 모델·메시·머티리얼(.tuk*), 지형, HLSL 셰이더
└── Sources/                                        # C++ 소스 및 에셋 익스포터 코드
    ├── Framework/                                  # 범용 서브시스템·RHI·에셋·UI 프레임워크
    │   ├── Core/                                   # 엔진·앱 생명주기, 서브시스템, 공통 유틸리티
    │   │   ├── App.hpp / .cpp                      # 앱 측 서브시스템 관리 및 프레임 갱신 루프
    │   │   ├── AppSubsystem.hpp                    # 앱 서브시스템 생명주기 콜백 인터페이스
    │   │   ├── BinaryReader.hpp                    # 경계 검사를 지원하는 바이너리 스트림 리더
    │   │   ├── Common.hpp / .cpp                   # 고정 폭 자료형·콜백 별칭 및 진단 매크로
    │   │   ├── Engine.hpp / .cpp                   # 엔진 초기화·메인 루프·종료 제어
    │   │   ├── EngineSubsystem.hpp                 # 엔진 서브시스템 틱 콜백 인터페이스
    │   │   ├── Subsystem.hpp                       # 서브시스템 시작·종료 계약 및 실행 우선순위
    │   │   ├── System.hpp                          # 타입별 서브시스템 소유 및 우선순위 생명주기 처리
    │   │   └── SystemStatus.hpp                    # 시스템 실행·종료·오류 상태 열거형
    │   ├── Graphics/                               # DirectX 12 RHI 래퍼 및 렌더 서브시스템·렌더러 컴포넌트
    │   │   ├── BillboardRenderer.hpp / .cpp        # 카메라 정면 빌보드 및 스프라이트 시트 렌더러
    │   │   ├── Camera.hpp / .cpp                   # 원근·직교 투영 카메라 컴포넌트
    │   │   ├── DirectionalLight.hpp / .cpp         # 방향광 및 주변광 컴포넌트
    │   │   ├── GPUBuffer.hpp / .cpp                # DirectX 12 버퍼 리소스 래퍼
    │   │   ├── GPUCommandBuffer.hpp / .cpp         # GPU 명령 기록·리소스 바인딩·제출 래퍼
    │   │   ├── GPUConstants.hpp                    # 카메라·조명·객체·머티리얼 셰이더 상수 레이아웃
    │   │   ├── GPUDevice.hpp / .cpp                # DirectX 12 장치 및 GPU 리소스·파이프라인 생성 래퍼
    │   │   ├── GPUFence.hpp / .cpp                 # CPU–GPU 동기화용 DirectX 12 펜스 래퍼
    │   │   ├── GPUGraphicsPipelineState.hpp        # 셰이더·고정 기능 상태 그래픽 PSO 래퍼
    │   │   ├── GPUMesh.hpp / .cpp                  # GPU 정점·인덱스 버퍼 및 토폴로지 래퍼
    │   │   ├── GPUShader.hpp                       # DXC 컴파일 셰이더 바이트코드 래퍼
    │   │   ├── GPUSwapChain.hpp / .cpp             # 스왑 체인·백버퍼·깊이 버퍼 관리 래퍼
    │   │   ├── GPUTarget.hpp                       # 렌더 타깃 및 깊이 뷰 바인딩 구조체
    │   │   ├── GPUTexture2D.hpp                    # 2차원 GPU 텍스처 리소스 래퍼
    │   │   ├── MeshRenderer.hpp / .cpp             # 월드 변환·머티리얼 기반 메시 렌더링 컴포넌트
    │   │   ├── MeshVertex.hpp                      # 정점 입력 레이아웃 속성 구조체
    │   │   ├── RenderSubsystem.hpp / .cpp          # 스왑 체인 관리 및 프레임 렌더링 명령 조율
    │   │   └── SkyboxRenderer.hpp / .cpp           # 큐브맵 스카이박스 렌더링 컴포넌트
    │   ├── Math/                                   # 벡터·행렬·쿼터니언·색상·경계 볼륨 수학 라이브러리
    │   │   ├── BoundingBox.hpp / .cpp              # 축 정렬 경계 상자(AABB) 변환·충돌 질의
    │   │   ├── BoundingOrientedBox.hpp / .cpp      # 방향 경계 상자(OBB) 변환·충돌 질의
    │   │   ├── BoundingSphere.hpp / .cpp           # 경계 구(Sphere) 변환·충돌 질의
    │   │   ├── CollisionTypes.hpp                  # 경계 볼륨 분리·교차·포함 판정 열거형
    │   │   ├── ColorRGB.hpp / .cpp                 # RGB 색상 연산 및 변환
    │   │   ├── ColorRGBA.hpp / .cpp                # RGBA 색상 연산 및 변환
    │   │   ├── Mathf.hpp                           # 스칼라 수학 함수 및 상수 유틸리티
    │   │   ├── Matrix4x4.hpp / .cpp                # 4x4 변환 행렬 연산
    │   │   ├── Quaternion.hpp / .cpp               # 회전 쿼터니언 합성·보간·변환
    │   │   ├── Vector2D.hpp / .cpp                 # 2차원 벡터 연산
    │   │   ├── Vector3D.hpp / .cpp                 # 3차원 벡터 연산(내적·외적 등)
    │   │   └── Vector4D.hpp / .cpp                 # 4차원 벡터 연산
    │   ├── Objects/                                # 씬/월드, 객체·컴포넌트, 변환, 지형·애니메이터
    │   │   ├── BoxCollider.hpp / .cpp              # 박스 충돌체 및 디버그 기즈모 표시
    │   │   ├── Collider.hpp / .cpp                 # 충돌 범위 질의 및 디버그 표시 공통 계약
    │   │   ├── Component.hpp                       # 객체 부착 컴포넌트 생명주기·렌더 콜백
    │   │   ├── GameObject.hpp / .cpp               # 씬 객체의 컴포넌트 소유 및 생명주기 관리
    │   │   ├── Scene.hpp / .cpp                    # 씬 객체·카메라·조명 관리 및 갱신·렌더링
    │   │   ├── SceneSubsystem.hpp / .cpp           # 활성 씬 생명주기 및 전환 관리
    │   │   ├── SphereCollider.hpp / .cpp           # 구형 충돌체 및 디버그 기즈모 표시
    │   │   ├── Terrain.hpp / .cpp                  # 지형 에셋 연결 및 월드 높이·법선 조회 컴포넌트
    │   │   ├── TerrainCollider.hpp / .cpp          # 지형 삼각형 표면 충돌 질의 컴포넌트
    │   │   └── Transform.hpp / .cpp                # 부모·자식 계층 기반 로컬·월드 변환
    │   ├── Platform/                               # Win32 디스플레이, 이벤트, 입력, 시간 서브시스템
    │   │   ├── Display.hpp / .cpp                  # Win32 창 핸들·크기·위치·스타일 관리
    │   │   ├── DisplayEvents.hpp                   # 창 생성·닫힘·포커스 디스플레이 이벤트 정의
    │   │   ├── DisplayOptions.hpp                  # 초기 창 제목·위치·크기·스타일 옵션 구조체
    │   │   ├── DisplaySubsystem.hpp / .cpp         # Win32 창 클래스 등록·생성·정리 서브시스템
    │   │   ├── Event.hpp                           # 이벤트 페이로드 공통 기반 및 타입 제약
    │   │   ├── EventSubsystem.hpp / .cpp           # 플랫폼 메시지·지연 이벤트 구독 브로드캐스트
    │   │   ├── InputAction.hpp                     # 입력 액션 바인딩 및 시작·수행·해제 콜백
    │   │   ├── InputEvents.hpp                     # 입력 활성 상태 변경 이벤트 정의
    │   │   ├── InputProvider.hpp                   # 현재·이전 프레임 키·마우스 상태 조회 인터페이스
    │   │   ├── InputStates.hpp                     # 키보드·마우스 코드 및 입력 상태 정의
    │   │   ├── InputSubsystem.hpp / .cpp           # 플랫폼 입력 수집, 포커스·액션·커서 제어
    │   │   └── TimeSubsystem.hpp / .cpp            # 프레임 시간, 시간 배율 및 고정 스텝 누적 관리
    │   ├── Resources/                              # 에셋 서브시스템 및 타입별 에셋·임포터/로더
    │   │   ├── Editor/                             # Unity 커스텀 에디터 바이너리(.tuk*) 익스포터
    │   │   │   ├── TUKAnimationExporter.cs         # 애니메이션 클립 바이너리 직렬화기
    │   │   │   ├── TUKAnimationExporterWindow.cs   # Unity 에디터 애니메이션 익스포터 창
    │   │   │   ├── TUKBinaryWriter.cs              # 런타임 공용 바이너리 라이터
    │   │   │   ├── TUKCubemapExporter.cs           # 큐브맵 바이너리 직렬화기
    │   │   │   ├── TUKCubemapExporterWindow.cs     # Unity 에디터 큐브맵 익스포터 창
    │   │   │   ├── TUKExporter.cs                  # 에셋 익스포터 파일 기록·경로 공통 기반
    │   │   │   ├── TUKExporterWindow.cs            # Unity 에디터 익스포터 창 공통 기반
    │   │   │   ├── TUKFontExporter.cs              # TMP 비트맵 글꼴 아틀라스 직렬화기
    │   │   │   ├── TUKFontExporterWindow.cs        # Unity 에디터 글꼴 익스포터 창
    │   │   │   ├── TUKMaterialExporter.cs          # 머티리얼·텍스처 참조 바이너리 직렬화기
    │   │   │   ├── TUKMaterialExporterWindow.cs    # Unity 에디터 머티리얼 익스포터 창
    │   │   │   ├── TUKMeshExporter.cs              # 메시 정점·인덱스 바이너리 직렬화기
    │   │   │   ├── TUKMeshExporterWindow.cs        # Unity 에디터 메시 익스포터 창
    │   │   │   ├── TUKModelExporter.cs             # 계층 모델 바이너리 직렬화기
    │   │   │   └── TUKModelExporterWindow.cs       # Unity 에디터 모델 익스포터 창
    │   │   ├── AnimationAsset.hpp                  # 키프레임 TRS 애니메이션 에셋
    │   │   ├── AnimationAssetImporter.hpp / .cpp   # 바이너리 애니메이션 파일 임포터
    │   │   ├── Asset.hpp                           # 로드된 에셋 원본 경로·이름 기반
    │   │   ├── AssetImporter.hpp                   # 에셋 타입별 파일 임포터 공통 계약
    │   │   ├── AssetSubsystem.hpp / .cpp           # 타입별 임포터 등록 및 경로별 캐시 관리
    │   │   ├── BitmapFontAsset.hpp                 # 비트맵 글꼴 아틀라스·글리프 메트릭 에셋
    │   │   ├── BitmapFontAssetImporter.hpp / .cpp  # 비트맵 글꼴 파일(.tukfont) 임포터
    │   │   ├── CubemapAsset.hpp                    # 스카이박스용 큐브맵 텍스처 에셋
    │   │   ├── CubemapAssetImporter.hpp / .cpp     # 큐브맵 이미지·밉 레벨 임포터
    │   │   ├── MaterialAsset.hpp / .cpp            # 파이프라인·셰이더·텍스처·표면 속성 머티리얼 에셋
    │   │   ├── MaterialAssetImporter.hpp / .cpp    # 머티리얼 종속성 해석 및 파이프라인 생성 임포터
    │   │   ├── MeshAsset.hpp / .cpp                # GPU 메시 래퍼 보관 에셋
    │   │   ├── MeshAssetImporter.hpp / .cpp        # 바이너리 메시 정점·인덱스 임포터
    │   │   ├── ModelAsset.hpp / .cpp               # 노드 계층·메시·머티리얼 참조 모델 에셋
    │   │   ├── ModelAssetImporter.hpp / .cpp       # 바이너리 모델 계층 임포터
    │   │   ├── ResourcePath.hpp                    # 리소스 경로 해석 유틸리티
    │   │   ├── ShaderAsset.hpp / .cpp              # 컴파일된 셰이더 및 파이프라인 메타데이터 에셋
    │   │   ├── ShaderAssetImporter.hpp / .cpp      # 사전 컴파일 셰이더(.cso)·리플렉션 메타 임포터
    │   │   ├── TerrainAsset.hpp / .cpp             # 높이맵 샘플·간격 기반 지형 에셋
    │   │   ├── TerrainAssetImporter.hpp / .cpp     # 높이맵 지형 데이터·메시 생성 임포터
    │   │   ├── TextureAsset.hpp / .cpp             # 2차원 GPU 텍스처 에셋
    │   │   └── TextureAssetImporter.hpp / .cpp     # .dds 이미지 서브리소스 GPU 텍스처 임포터
    │   ├── UI/                                     # 버튼·이미지·텍스트 UI 컴포넌트
    │   │   ├── ButtonUI.hpp / .cpp                 # 히트 테스트·호버·클릭 이벤트 버튼 UI 컴포넌트
    │   │   ├── ImageView.hpp / .cpp                # 2D 텍스처 이미지 UI 렌더링 컴포넌트
    │   │   └── TextView.hpp / .cpp                 # 비트맵 글꼴 텍스트·정렬 UI 렌더링 컴포넌트
    │   ├── Core.hpp                                # Core 모듈 대표 헤더
    │   ├── Graphics.hpp                            # Graphics 모듈 대표 헤더
    │   ├── Math.hpp                                # Math 모듈 대표 헤더
    │   ├── Objects.hpp                             # Objects 모듈 대표 헤더
    │   ├── Platform.hpp                            # Platform 모듈 대표 헤더
    │   ├── Resources.hpp                           # Resources 모듈 대표 헤더
    │   └── UI.hpp                                  # UI 모듈 대표 헤더
    ├── Game/                                       # 탱크·제트기 3D 슈팅 게임 구현
    │   ├── Components/                             # 플레이어·적군·카메라·투사체·연출 게임 컴포넌트
    │   │   ├── EnemyJetController.hpp / .cpp       # 적 제트기 공중 이동·추적·사격 AI
    │   │   ├── EnemyTankController.hpp / .cpp      # 적 전차 지형 이동·조준·사격 AI
    │   │   ├── PlayerCameraController.hpp / .cpp   # 1·3인칭 카메라 전환 및 조준점 UI 제어
    │   │   ├── PlayerJetController.hpp / .cpp      # 플레이어 제트기 비행·회전·사격 제어
    │   │   ├── PlayerTankController.hpp / .cpp     # 플레이어 전차 이동·조준·사격 제어
    │   │   ├── ProjectileController.hpp / .cpp     # 발사체 이동·명중 판정·폭발 이펙트 연결
    │   │   ├── TerrainAlignment.hpp                # 지형 높이·법선 기반 전차 자세 정렬 유틸리티
    │   │   └── TitleAnimationSequence.hpp / .cpp   # 타이틀 카메라 공전 및 낮·밤 스카이박스 전환 연출
    │   ├── Core/                                   # 게임 전용 엔진·앱 구성 및 시스템 연결
    │   │   ├── Assets.hpp / .cpp                   # 공용 에셋 서브시스템 접근 래퍼
    │   │   ├── Input.hpp / .cpp                    # 입력 액션 등록 및 커서 제어 래퍼
    │   │   ├── MyEngine.hpp / .cpp                 # 엔진 서브시스템/플러그인 초기화 구성
    │   │   ├── MyGame.hpp / .cpp                   # 앱 서브시스템/플러그인·입력 액션·월드·창 구성
    │   │   ├── SceneManager.hpp / .cpp             # 씬 교체 시점 및 전환 연출 관리
    │   │   └── Time.hpp / .cpp                     # 프레임 시간 정보 접근 래퍼
    │   ├── Scenes/                                 # 타이틀·탱크·제트기·클리어·실패 씬 구현
    │   │   ├── Scene_LevelClear.hpp / .cpp         # 스테이지 클리어 결과 화면 씬
    │   │   ├── Scene_LevelFail.hpp / .cpp          # 게임 오버 결과 화면 씬
    │   │   ├── Scene_LevelJet.hpp / .cpp           # 밤·험준한 지형 제트기 전투 씬
    │   │   ├── Scene_LevelTank.hpp / .cpp          # 낮·완만한 지형 탱크 전투 씬
    │   │   └── Scene_Title.hpp / .cpp              # 메인 타이틀 및 스테이지 선택 메뉴 씬
    │   ├── UI/                                     # 화면 전환(페이드) UI 연출
    │   │   ├── BaseTransition.hpp / .cpp           # 화면 전환 열기·닫기 공통 상태 기반
    │   │   ├── SceneTransition.hpp / .cpp          # 씬 교체 전후 암전 전환 연출
    │   │   └── Transition.hpp / .cpp               # 경과 시간 기반 전환 진행률·이벤트 관리
    │   └── Main.cpp                                # Win32 애플리케이션 진입점 및 실행 루프
    ├── Precompiled.hpp / .cpp                      # 미리 컴파일된 헤더(PCH)
    └── Resource.hpp                                # Visual Studio 리소스 식별자
```

## 종속성

- **Windows SDK**
  - `DirectX 12` (`d3d12.lib`) / `DXGI` (`dxgi.lib`): GPU 렌더링 파이프라인 및 스왑 체인
  - `OLE32` (`ole32.lib`) / `WIC` (`windowscodecs.lib`): COM 초기화 및 이미지 코덱 지원
- **외부 라이브러리 (`External/`)**
  - `DirectX-Headers` / `DirectX-Guids`: DirectX 12 헬퍼(`d3dx12`) 및 GUID 정의
  - `DirectXMath`: SIMD 기반 3D 수학 연산
  - `DirectXTK12` / `DirectXTex` / `DirectXMesh`: DirectX 12 유틸리티, `.dds` 텍스처 로딩, 메시 처리
  - `DXC` (`dxcompiler.lib`, `dxcompiler.dll`, `dxil.dll`): HLSL 사전 컴파일 및 런타임 셰이더 리플렉션
  - `GameInput` (`gameinput.lib`): 키보드·마우스 입력 수집
  - `XAudio2 Redist` (`xaudio2_9redist.lib`, `xapobaseredist*.lib`): 오디오 런타임 링크 기반
