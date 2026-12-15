# 1번 과제

Win32 GDI 기반 소프트웨어 렌더러와 컴포넌트 기반 프레임워크를 설계해 구현한 3D 슈팅 게임

## 개요

3D 그래픽스 변환 파이프라인과 렌더링 원리 학습을 목표로 Win32 GDI(`BITMAP` 버퍼) 기반 3D 소프트웨어 렌더러 제작. Unity 엔진 생명주기를 모방한 `Object`–`Component`–`Scene` 프레임워크 위에 플레이어 기체 조종·사격, 회전 장애물 생성·파괴, 폭발 파티클, 점수 HUD를 갖춘 3D 슈팅 게임 구현.

## 주요 구현 기능

- **Win32 GDI 소프트웨어 렌더러 (`Renderer`)**
  - 메모리 `BITMAP` 백버퍼 기반 3D 메시 소프트웨어 래스터라이징
  - 커맨드 큐 구조를 모방한 `MeshCommand` / `TextCommand` 분리로 3D 메시와 텍스트 HUD 렌더링 순서 제어
  - Debug 빌드 솔리드(`SOLID`) / 와이어프레임(`WIRE`) 폴리곤 모드 실시간 전환
- **컴포넌트 기반 프레임워크 (`TUK`)**
  - `Object`, `Component`, `Transform`, `Scene`으로 구성된 Unity 스타일 생명주기 구조
  - `Window`, `Input`, `Timer`, `Logger`로 Win32 플랫폼 계층 책임 분리
  - `DirectXMath` 래퍼(`Vector2D/3D/4D`, `Quaternion`, `Matrix4x4`, `ColorRGB/RGBA`) 및 `OBJ` 메시 로더(`Mesh`)
- **카메라 및 충돌 처리**
  - 원근 투영(`PerspectiveCamera`)과 직교 투영(`OrthographicsCamera`) 실시간 전환
  - `DirectXCollision` 래퍼(`CollisionBox`, `CollisionSphere`, `CollisionFrustum`) 기반 충돌 판정 및 절두체 컬링
- **게임플레이**
  - `SmoothDamp` 기반 3인칭 추적 카메라(`CameraController`)
  - 플레이어 주변 랜덤 위치 회전 장애물 생성·유지(`ObstacleSpawner`, `RotatingObstacle`)
  - 투사체 발사(`Bullet`), 장애물 파괴 폭발 파티클(`Particle`), 우상단 점수 HUD(`TextView`)

## 조작 방법 및 화면 구성

### 디스플레이

- **해상도:** `1280 × 720`
- **창 모드:** 테두리 있는 고정 크기 창(Windowed)

### 화면 구성

- **게임 씬 (`Scene_Game`):** 3D 공간에서 플레이어 비행기(`Airplane.obj`) 조종 및 회전 장애물 격추, 우상단 `Score` HUD 표시

### 조작키

| 입력 | 동작 |
| --- | --- |
| `↑` / `↓` | 플레이어 전진 / 후진 |
| `←` / `→` | 플레이어 좌 / 우 회전 |
| `Space` | 고도 상승 |
| `Ctrl` | 고도 하락 |
| `Z` | 투사체 발사 |
| `R` | 카메라 투영 방식 전환 (원근 ↔ 직교) |
| `Enter` *(Debug 빌드)* | 폴리곤 렌더링 모드 전환 (솔리드 ↔ 와이어프레임) |
| `ESC` | 프로그램 종료 |

## 개발 환경

| 항목 | 내용 |
| --- | --- |
| 플랫폼 | Windows (`x64` / `Win32`) |
| 빌드 환경 | Visual Studio / MSVC (`v143`) |
| 언어 표준 | C++20 (`/std:c++20`), C17 (`/std:c17`) |
| Windows SDK | Windows 10 SDK (`10.0`) |
| 디버깅 작업 디렉터리 | `$(ProjectDir)` |
| 솔루션 | [`Lecture-3DGP.slnx`](./Lecture-3DGP.slnx) |

## 디렉터리 및 파일 구조

```text
Homework #1(2026.04.06 ~ 2026.04.27)/
├── Resources/                              # OBJ 메시 리소스 (Airplane, Cube, Sphere)
└── Sources/                                # C++ 소스 코드
    ├── Framework/                          # Win32/GDI 소프트웨어 렌더러 및 코어 프레임워크
    │   ├── Camera.hpp / .cpp               # 카메라 뷰·투영 변환 컴포넌트
    │   ├── Collider.hpp / .cpp             # 충돌체 공통 인터페이스
    │   ├── CollisionBox.hpp / .cpp         # 박스(OBB/AABB) 충돌체
    │   ├── CollisionFrustum.hpp / .cpp     # 절두체 컬링·교차 검사 충돌체
    │   ├── CollisionSphere.hpp / .cpp      # 구형 충돌체
    │   ├── ColorRGB.hpp / .cpp             # RGB 색상 연산 및 변환
    │   ├── ColorRGBA.hpp / .cpp            # RGBA 색상 연산 및 변환
    │   ├── Component.hpp / .cpp            # 객체 부착 컴포넌트 기본 생명주기 인터페이스
    │   ├── Framework.hpp                   # 프레임워크 대표 공개 헤더
    │   ├── Input.hpp / .cpp                # 키보드·마우스 입력 상태 및 전이 관리
    │   ├── Logger.hpp / .cpp               # 심각도별 진단 콘솔 로거
    │   ├── Math.hpp                        # 수학 유틸리티·상수 및 수학 래퍼 모음
    │   ├── Matrix4x4.hpp / .cpp            # 4x4 변환 행렬 연산 래퍼
    │   ├── Mesh.hpp / .cpp                 # 정점·인덱스 메시 리소스 및 로더
    │   ├── MeshRenderer.hpp / .cpp         # 메시 렌더링 컴포넌트
    │   ├── Object.hpp / .cpp               # 게임 객체 및 컴포넌트 컨테이너
    │   ├── OrthographicsCamera.hpp / .cpp  # 직교 투영 카메라 컴포넌트
    │   ├── PerspectiveCamera.hpp / .cpp    # 원근 투영 카메라 컴포넌트
    │   ├── Quaternion.hpp / .cpp           # 회전 쿼터니언 연산·보간 래퍼
    │   ├── Renderer.hpp / .cpp             # Win32 GDI BITMAP 버퍼 소프트웨어 렌더러
    │   ├── Scene.hpp / .cpp                # 게임 객체 관리 및 갱신·렌더링 조율
    │   ├── TextView.hpp / .cpp             # Win32 GDI 텍스트 HUD 렌더링 컴포넌트
    │   ├── Timer.hpp / .cpp                # 프레임 경과 시간 및 FPS 측정
    │   ├── Transform.hpp / .cpp            # 위치·회전·스케일 변환 행렬 및 계층 관리
    │   ├── Vector2D.hpp / .cpp             # 2차원 벡터 연산 래퍼
    │   ├── Vector3D.hpp / .cpp             # 3차원 벡터 연산 래퍼
    │   ├── Vector4D.hpp / .cpp             # 4차원 벡터 연산 래퍼
    │   └── Window.hpp / .cpp               # Win32 창 생성 및 메시지 루프 래퍼
    ├── Game/                               # 3D 슈팅 게임 로직 및 씬 구현
    │   ├── Bullet.hpp / .cpp               # 플레이어 탄환 이동 및 수명 관리
    │   ├── CameraController.hpp / .cpp     # SmoothDamp 기반 3인칭 추적 카메라 제어
    │   ├── Main.cpp                        # Win32 애플리케이션 진입점 및 실행 루프
    │   ├── ObstacleSpawner.hpp / .cpp      # 플레이어 주변 회전 장애물 생성 관리
    │   ├── Particle.hpp / .cpp             # 장애물 파괴 폭발 파티클 연출
    │   ├── PlayerMovement.hpp / .cpp       # 플레이어 기체 이동·고도·사격 제어
    │   ├── RotatingObstacle.hpp / .cpp     # 회전 장애물 동작 및 충돌 처리
    │   └── Scene_Game.hpp / .cpp           # 메인 슈팅 게임 씬 및 HUD 구성
    └── Precompiled.hpp / .cpp              # 미리 컴파일된 헤더(PCH)
```

## 종속성

- **Windows SDK**
  - `Win32 API / GDI`: 창 생성·메시지 루프, `BITMAP` 백버퍼 렌더링, HUD 텍스트 출력
  - `DirectXMath` / `DirectXCollision`: 3D 벡터·행렬·쿼터니언 연산 및 바운딩 볼륨 충돌 검사
