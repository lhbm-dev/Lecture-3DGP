# 2번 과제

DirectX 12 기반 지연 렌더링·인스턴싱 파이프라인으로 구현한 고전 3D 게임 *Wolfenstein* 모작

## 개요

1차 과제 프레임워크를 DirectX 12 기반으로 전환·확장한 고전 3D 슈팅 게임 *Wolfenstein* 모작. Unity Editor에서 제작한 맵을 바이너리 포맷으로 내보내 파싱하고, 지연 렌더링(Deferred Rendering), 인스턴싱 렌더링, 공간 분할 충돌·레이캐스팅 피킹을 결합한 낮/밤 두 가지 스테이지 구성.

## 주요 구현 기능

- **DirectX 12 지연 렌더링 및 인스턴싱 (`RenderSystem`)**
  - G-Buffer(Albedo·Normal) 기하 패스와 `DeferredLighting.hlsl` 조명 패스를 분리한 지연 렌더링 파이프라인
  - 동일 메시·머티리얼 객체(바닥·벽·계단 등)를 묶어 그리는 인스턴싱 렌더링(`DrawMeshInstanced`)
  - `alignas(256)` 상수 버퍼 구조체 및 `GameObject` / `UI` / `Lighting` 전용 PSO 분리
- **시스템 아키텍처 및 컴포넌트 생명주기 확장**
  - `Singleton` 템플릿 기반 핵심 시스템 분리(`RenderSystem`, `ResourceSystem`, `PhysicsSystem`, `InputSystem`, `SceneSystem`)
  - `ResourceSystem`의 `Resources/` 재귀 탐색 및 중앙 리소스 캐싱·수명 관리
  - 컴포넌트 생명주기 콜백 세분화(`OnAwake`, `OnStart`, `OnEnable`, `OnDisable`, `OnDestroy`)
- **공간 분할 물리·충돌 및 피킹 (`PhysicsSystem`)**
  - `1/60`초 고정 타임스텝 충돌 갱신 및 `OnCollisionEnter` / `OnCollisionStay` / `OnCollisionExit` 콜백
  - 셀(Cell) 공간 분할, 정적(Static)/동적(Dynamic) 콜라이더 분리, 충돌 쌍 중복 검사 방지
  - `CubeCollider`, `SphereCollider`, `StairCollider` 및 레이캐스팅(Raycasting) 기반 3D UI 버튼 피킹
- **Unity Editor 맵 제작 파이프라인 및 게임플레이**
  - `BinarySceneWriterWithMaterial.cs`를 통한 Unity 씬 배치·메시·머티리얼·바운딩 박스 바이너리 내보내기 및 런타임 파싱
  - 1·3인칭 시점 전환(1인칭 시 조준점 활성화), 점프, 계단 등반, 투사체 발사 및 적 파괴 폭발 파티클

## 조작 방법 및 화면 구성

### 디스플레이

- **해상도:** `800 × 600`
- **창 모드:** 테두리 있는 고정 크기 창(Windowed)

### 화면 구성

- **타이틀 씬 (`Scene_Title`):** `WOLFENSTEIN` 타이틀 및 `START GAME` 버튼 클릭 시 메뉴 씬 이동
- **메뉴 씬 (`Scene_Menu`):** `DAY`(스테이지 1) / `NIGHT`(스테이지 2) 버튼 선택으로 스테이지 진입
- **스테이지 씬 (`Scene_Stage1` / `Scene_Stage2`):** 낮/밤 시간대별 배경색·머티리얼 적용, 적군 전멸 시 `Stage Clear!` 메시지 표시 후 종료, 적군 충돌 시 `Game Over!` 메시지 표시 후 종료

### 조작키

| 입력 | 동작 |
| --- | --- |
| `W` / `S` | 플레이어 전진 / 후진 |
| `A` / `D` | 플레이어 좌 / 우 회전 |
| `Space` | 점프 |
| `마우스 좌클릭` | 투사체 발사 (타이틀/메뉴 버튼 클릭) |
| `Enter` | 1인칭 / 3인칭 시점 전환 |

## 개발 환경

| 항목 | 내용 |
| --- | --- |
| 플랫폼 | Windows (`x64` / `Win32`) |
| 빌드 환경 | Visual Studio / MSVC (`v143`) |
| 언어 표준 | C++ Latest (`/std:c++latest`), C Latest (`/std:clatest`) |
| Windows SDK | Windows 10 SDK (`10.0`) |
| 디버깅 작업 디렉터리 | `$(ProjectDir)` |
| 셰이더 | HLSL (`Resources/Shaders/*.hlsl`, 런타임 `D3DCompiler` 컴파일) |
| 솔루션 | [`Lecture-3DGP.slnx`](./Lecture-3DGP.slnx) |

## 디렉터리 및 파일 구조

```text
Homework #2(2026.05.15 ~ 2026.06.01)/
├── Resources/                               # 바이너리 메시·머티리얼·씬 및 HLSL 셰이더
└── Sources/                                 # C++ 소스 및 에셋 익스포터 코드
    ├── Framework/                           # DirectX 12 렌더러 및 엔진 프레임워크
    │   ├── Camera.hpp / .cpp                # 카메라 뷰·투영 변환 컴포넌트
    │   ├── Collider.hpp / .cpp              # 충돌체 공통 인터페이스
    │   ├── ColorRGB.hpp / .cpp              # RGB 색상 연산 및 변환
    │   ├── ColorRGBA.hpp / .cpp             # RGBA 색상 연산 및 변환
    │   ├── Component.hpp / .cpp             # 객체 부착 컴포넌트 기본 생명주기 인터페이스
    │   ├── CubeCollider.hpp / .cpp          # 박스형 충돌체 컴포넌트
    │   ├── Framework.hpp                    # 프레임워크 대표 공개 헤더
    │   ├── GameObject.hpp / .cpp            # 씬 객체의 컴포넌트 소유 및 생명주기 관리
    │   ├── InputSystem.hpp / .cpp           # 키보드·마우스 입력 수집 및 상태 조회 시스템
    │   ├── Light.hpp / .cpp                 # 장면 방향광·조명 상수 컴포넌트
    │   ├── Logger.hpp                       # 심각도별 진단 콘솔 로거
    │   ├── Material.hpp / .cpp              # 셰이더·표면 속성 머티리얼 리소스
    │   ├── MathF.hpp                        # 부동소수점 비교·보간 수학 유틸리티
    │   ├── Matrix4x4.hpp / .cpp             # 4x4 변환 행렬 연산 래퍼
    │   ├── Mesh.hpp / .cpp                  # 정점·인덱스 메시 리소스 및 로더
    │   ├── MeshRenderer.hpp / .cpp          # 메시 렌더링 컴포넌트
    │   ├── PhysicsSystem.hpp / .cpp         # 공간 분할 충돌 검사·콜백·레이캐스팅 물리 시스템
    │   ├── Quaternion.hpp / .cpp            # 회전 쿼터니언 연산·보간 래퍼
    │   ├── RenderSystem.hpp / .cpp          # DirectX 12 지연 렌더링·인스턴싱 렌더링 시스템
    │   ├── Resource.hpp / .cpp              # 리소스 경로·로드 공통 기반 인터페이스
    │   ├── ResourceSystem.hpp / .cpp        # 리소스 자동 탐색·캐싱·수명 관리 시스템
    │   ├── Scene.hpp / .cpp                 # 게임 객체 관리 및 갱신·렌더링 조율
    │   ├── SceneSystem.hpp / .cpp           # 활성 씬 전환 및 프레임 갱신 관리 시스템
    │   ├── Shader.hpp / .cpp                # HLSL 셰이더 컴파일 및 PSO 관리
    │   ├── Singleton.hpp                    # 시스템용 싱글톤 템플릿 기반
    │   ├── SphereCollider.hpp / .cpp        # 구형 충돌체 컴포넌트
    │   ├── StairCollider.hpp / .cpp         # 계단 경사면 충돌체 컴포넌트
    │   ├── Transform.hpp / .cpp             # 위치·회전·스케일 변환 행렬 및 계층 관리
    │   ├── Vector2D.hpp / .cpp              # 2차원 벡터 연산 래퍼
    │   ├── Vector3D.hpp / .cpp              # 3차원 벡터 연산 래퍼
    │   └── Vector4D.hpp / .cpp              # 4차원 벡터 연산 래퍼
    ├── Game/                                # Wolfenstein 모작 게임 로직 및 씬 구현
    │   ├── CameraController.hpp / .cpp      # 1·3인칭 추적 카메라 제어
    │   ├── EnemyController.hpp / .cpp       # 적군 탐색·이동·공격 AI 제어
    │   ├── ExplodeParticle.hpp / .cpp       # 파괴 폭발 파티클 연출
    │   ├── Main.cpp                         # Win32 애플리케이션 진입점 및 실행 루프
    │   ├── MenuSceneController.hpp / .cpp   # 메뉴 버튼 선택 및 스테이지 전환 처리
    │   ├── PlayerController.hpp / .cpp      # 플레이어 기체/캐릭터 이동·회전·사격 제어
    │   ├── PlayerProjectile.hpp / .cpp      # 플레이어 투사체 이동 및 충돌 처리
    │   ├── Scene_Menu.hpp / .cpp            # 스테이지 선택 메뉴 씬 (DAY/NIGHT)
    │   ├── Scene_Stage1.hpp / .cpp          # 낮 시간대 스테이지 1 씬
    │   ├── Scene_Stage2.hpp / .cpp          # 밤 시간대 스테이지 2 씬
    │   ├── Scene_Title.hpp / .cpp           # 타이틀 화면 씬 구성
    │   ├── StageSceneController.hpp / .cpp  # 스테이지 클리어 조건 감시 및 종료 처리
    │   └── TitleSceneController.hpp / .cpp  # 타이틀 화면 버튼 입력 및 메뉴 씬 전환 처리
    ├── BinarySceneWriterWithMaterial.cs     # Unity 씬 객체 계층·머티리얼 바이너리 익스포터
    └── Precompiled.hpp / .cpp               # 미리 컴파일된 헤더(PCH)
```

## 종속성

- **Windows SDK**
  - `DirectX 12` (`d3d12.lib`): GPU 장치·커맨드 리스트·파이프라인·G-Buffer 렌더링
  - `DXGI` (`dxgi.lib`): 스왑 체인 및 디스플레이 출력
  - `D3DCompiler` (`d3dcompiler.lib`): HLSL 셰이더 런타임 컴파일
  - `Win32 API` / `DirectXMath` / `DirectXCollision`: 창·입력 처리, 3D 수학 및 충돌 연산
