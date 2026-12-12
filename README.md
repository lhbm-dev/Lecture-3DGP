# 3번 과제

높이맵 지형(Terrain), 모델 계층 구조, 키프레임 애니메이션을 추가한 DirectX 12 기반 3인칭 헬리콥터 슈팅 게임

## 개요

2차 과제 DirectX 12 프레임워크 위에 8/16비트 RAW 높이맵 지형, 계층형 모델 프리팹, TRS 키프레임 보간 애니메이션을 도입한 3인칭 헬리콥터 슈팅 게임. 모든 객체와 UI 텍스트를 3D로 렌더링하며 초원·사막·설원 테마 스테이지와 튜토리얼 구성.

## 주요 구현 기능

- **높이맵 지형 (`Terrain`, `TerrainRenderer`)**
  - 정사각형 8비트·16비트 `.raw` 높이맵 자동 판별 및 격자 삼각형 메시·법선 생성
  - `SampleHeightAtLocalPosition()` 쌍선형 보간(Bilinear Interpolation) 기반 스폰 높이 보정 및 지형 충돌 판정
- **계층형 모델 및 키프레임 애니메이션 (`Model`, `AnimationClip`, `Animator`)**
  - 부모–자식 로컬 변환과 메시·머티리얼을 묶은 프리팹 형태 모델 리소스 및 `Scene::Instantiate` 생성
  - Unity `AnimationClip`에서 추출한 TRS 키프레임 선형·구면선형 보간(`Quaternion::Slerp`) 기반 로터 회전 등 계층 애니메이션 재생
  - `ModelExporter.cs`를 통한 메시·머티리얼·모델 계층·애니메이션 바이너리 추출
- **프레임워크 및 렌더링 구조 개선**
  - 갱신 중 컨테이너 무효화 방지를 위한 `GameObject` 추가/삭제 지연 큐잉(`FixedUpdate` 시작 시 일괄 반영)
  - 렌더링 요청 정렬 기반 인스턴싱 배칭 단순화(`RenderSystem::SubmitRenderRequest`)
  - PSO 소유 책임을 `RenderSystem`에서 각 `Shader`로 이동 및 `TimeSystem` 추가
- **적군 AI 및 게임플레이 (`EnemyController`)**
  - 레이캐스팅 시야 검사 기반 FSM(랜덤 배회 → 시야 확보 시 추적 → 사정거리 정지 후 사격)
  - 3D 타이틀 로고 회전·클릭 폭발 전환, 지형·적군·적 투사체 충돌 시 원인 메시지와 함께 게임 오버 처리

## 조작 방법 및 화면 구성

### 디스플레이

- **해상도:** `800 × 600`
- **창 모드:** 테두리 있는 고정 크기 창(Windowed)

### 화면 구성

- **시작 화면 (`Scene_Title`):** Y축 회전 3D 로고(`3D GAME PROGRAMMING 1`) 및 제작자 이름 클릭 시 폭발 파티클과 함께 메뉴 전환
- **메뉴 화면 (`Scene_Title` 내 메뉴):** `TUTORIAL`, `LEVEL 1`, `LEVEL 2`, `LEVEL 3`, `START`, `END` 3D 버튼 선택·실행
- **스테이지 (`Scene_Level0`~`Scene_Level3`, 기반 `Scene_Stage`):** 튜토리얼(초원·아침, 적군 없음), Level 1(초원·아침), Level 2(사막·낮), Level 3(설원·밤) 구성, 적군 전멸 시 `Game Clear!` 및 충돌 시 게임 오버 후 타이틀 복귀

### 조작키

| 입력 | 동작 |
| --- | --- |
| `W` / `S` | 헬리콥터 전진 / 후진 |
| `A` / `D` | 헬리콥터 좌 / 우 회전 |
| `Space` | 고도 상승 |
| `Left Shift` | 고도 하락 |
| `마우스 좌클릭` | 투사체 발사 (타이틀/메뉴 3D 버튼 클릭) |
| `Enter` | 1인칭 / 3인칭 시점 전환 |
| `ESC` | 타이틀(메뉴) 화면 복귀 |

## 개발 환경

| 항목 | 내용 |
| --- | --- |
| 플랫폼 | Windows (`x64` / `Win32`) |
| 빌드 환경 | Visual Studio / MSVC (`v143`) |
| 언어 표준 | C++ Latest (`/std:c++latest`), C Latest (`/std:clatest`) |
| Windows SDK | Windows 10 SDK (`10.0`) |
| 디버깅 작업 디렉터리 | `$(ProjectDir)` |
| 셰이더 | HLSL (`Resources/Shaders/Standard.hlsl`, 런타임 `D3DCompiler` 컴파일) |
| 솔루션 | [`Lecture_3DGP.slnx`](./Lecture_3DGP.slnx) |

## 디렉터리 및 파일 구조

```text
Homework #3(2026.05.18 ~ 2026.06.08)/
├── Resources/                           # 애니메이션·모델·메시·머티리얼·높이맵(.raw)·HLSL 셰이더
└── Sources/                             # C++ 소스 및 에셋 익스포터 코드
    ├── Framework/                       # DirectX 12 렌더러 및 지형·모델·애니메이션 프레임워크
    │   ├── AnimationClip.hpp / .cpp     # TRS 키프레임 애니메이션 클립 리소스
    │   ├── Animator.hpp / .cpp          # 계층 모델 키프레임 보간 애니메이션 재생 컴포넌트
    │   ├── Camera.hpp / .cpp            # 카메라 뷰·투영 변환 컴포넌트
    │   ├── Collider.hpp / .cpp          # 충돌체 공통 인터페이스
    │   ├── ColorRGB.hpp / .cpp          # RGB 색상 연산 및 변환
    │   ├── ColorRGBA.hpp / .cpp         # RGBA 색상 연산 및 변환
    │   ├── Component.hpp / .cpp         # 객체 부착 컴포넌트 기본 생명주기 인터페이스
    │   ├── CubeCollider.hpp / .cpp      # 박스형 충돌체 컴포넌트
    │   ├── Framework.hpp                # 프레임워크 대표 공개 헤더
    │   ├── GameObject.hpp / .cpp        # 씬 객체의 컴포넌트 소유 및 생명주기 관리
    │   ├── InputSystem.hpp / .cpp       # 키보드·마우스 입력 수집 및 상태 조회 시스템
    │   ├── Light.hpp / .cpp             # 장면 방향광·조명 상수 컴포넌트
    │   ├── Logger.hpp                   # 심각도별 진단 콘솔 로거
    │   ├── Material.hpp / .cpp          # 셰이더·표면 속성 머티리얼 리소스
    │   ├── MathF.hpp                    # 부동소수점 비교·보간 수학 유틸리티
    │   ├── Matrix4x4.hpp / .cpp         # 4x4 변환 행렬 연산 래퍼
    │   ├── Mesh.hpp / .cpp              # 정점·인덱스 메시 리소스 및 로더
    │   ├── MeshRenderer.hpp / .cpp      # 메시 렌더링 컴포넌트
    │   ├── Model.hpp / .cpp             # 계층형 모델(프리팹) 리소스
    │   ├── PhysicsSystem.hpp / .cpp     # 공간 분할 충돌 검사·콜백·레이캐스팅 물리 시스템
    │   ├── Quaternion.hpp / .cpp        # 회전 쿼터니언 연산·보간 래퍼
    │   ├── RenderSystem.hpp / .cpp      # DirectX 12 장치·명령·인스턴싱 렌더링 시스템
    │   ├── Resource.hpp / .cpp          # 리소스 경로·로드 공통 기반 인터페이스
    │   ├── ResourceSystem.hpp / .cpp    # 리소스 자동 탐색·캐싱·수명 관리 시스템
    │   ├── Scene.hpp / .cpp             # 게임 객체 관리 및 갱신·렌더링 조율
    │   ├── SceneSystem.hpp / .cpp       # 활성 씬 전환 및 프레임 갱신 관리 시스템
    │   ├── Shader.hpp / .cpp            # HLSL 셰이더 컴파일 및 PSO 관리
    │   ├── Singleton.hpp                # 시스템용 싱글톤 템플릿 기반
    │   ├── SphereCollider.hpp / .cpp    # 구형 충돌체 컴포넌트
    │   ├── Terrain.hpp / .cpp           # RAW 높이맵 지형 메시 생성 및 쌍선형 높이 샘플링
    │   ├── TerrainRenderer.hpp / .cpp   # 지형 메시 렌더링 컴포넌트
    │   ├── TimeSystem.hpp / .cpp        # 델타 타임 및 고정 타임스텝 시간 관리 시스템
    │   ├── Transform.hpp / .cpp         # 위치·회전·스케일 변환 행렬 및 계층 관리
    │   ├── Vector2D.hpp / .cpp          # 2차원 벡터 연산 래퍼
    │   ├── Vector3D.hpp / .cpp          # 3차원 벡터 연산 래퍼
    │   └── Vector4D.hpp / .cpp          # 4차원 벡터 연산 래퍼
    ├── Game/                            # 3인칭 헬리콥터 슈팅 게임 로직 및 씬 구현
    │   ├── CameraController.hpp / .cpp  # 1·3인칭 추적 카메라 제어
    │   ├── EnemyController.hpp / .cpp   # 적군 탐색·이동·공격 AI 제어
    │   ├── EnemyProjectile.hpp / .cpp   # 적 투사체 이동 및 충돌 처리
    │   ├── ExplodeParticle.hpp / .cpp   # 파괴 폭발 파티클 연출
    │   ├── Main.cpp                     # Win32 애플리케이션 진입점 및 실행 루프
    │   ├── PlayerController.hpp / .cpp  # 플레이어 기체/캐릭터 이동·회전·사격 제어
    │   ├── PlayerProjectile.hpp / .cpp  # 플레이어 투사체 이동 및 충돌 처리
    │   ├── Scene_Level0.hpp / .cpp      # 튜토리얼 스테이지 씬 (초원·아침)
    │   ├── Scene_Level1.hpp / .cpp      # 레벨 1 스테이지 씬 (초원·아침)
    │   ├── Scene_Level2.hpp / .cpp      # 레벨 2 스테이지 씬 (사막·낮)
    │   ├── Scene_Level3.hpp / .cpp      # 레벨 3 스테이지 씬 (설원·밤)
    │   ├── Scene_Stage.hpp / .cpp       # 스테이지 공통 지형·기체·클리어 규칙 기반
    │   ├── Scene_Title.hpp / .cpp       # 타이틀 화면 씬 구성
    │   └── TitleController.hpp / .cpp   # 3D 타이틀 회전·폭발 및 레벨 메뉴 선택 처리
    ├── ModelExporter.cs                 # Unity 모델 계층·메시·머티리얼·애니메이션 바이너리 익스포터
    └── Precompiled.hpp / .cpp           # 미리 컴파일된 헤더(PCH)
```

## 종속성

- **Windows SDK**
  - `DirectX 12` (`d3d12.lib`): GPU 장치·커맨드 리스트·셰이더별 PSO·인스턴싱 렌더링
  - `DXGI` (`dxgi.lib`): 스왑 체인 및 디스플레이 출력
  - `D3DCompiler` (`d3dcompiler.lib`): HLSL 셰이더 런타임 컴파일
  - `Win32 API` / `DirectXMath` / `DirectXCollision`: 창·입력 처리, 3D 수학 및 충돌·레이캐스트 연산
