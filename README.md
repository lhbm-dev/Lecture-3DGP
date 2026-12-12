# 4번 과제

프레임워크를 서브시스템·RHI 구조로 재설계하고 3인칭 탱크 플레이어와 멀티 레벨 구성을 추가한 3D 슈팅 게임

## 개요

3차 과제(헬리콥터 슈팅·지형·텍스처 없는 3D 객체 및 글씨)를 업그레이드하고 3인칭 탱크 레벨을 추가한 멀티 레벨 3D 슈팅 게임. 엔진 코어를 `Engine`/`App` 서브시스템과 초기 RHI(Rendering Hardware Interface) 아키텍처로 전면 개편하고, `DXCompiler` 기반 셰이더 로딩 및 모듈별 대표 헤더 체계 구축.

## 주요 구현 기능

- **서브시스템 기반 모듈 아키텍처 (`TUK`)**
  - `Engine` / `App` 계층과 모듈형 서브시스템(`DisplaySubsystem`, `EventSubsystem`, `RenderSubsystem`, `WorldSubsystem`, `InputSubsystem`, `AssetSubsystem`) 도입
  - `Entity`–`Component`–`Transform`–`World` 구조 전환 및 모듈별 대표 헤더(`Core`, `Entities`, `Graphics`, `Math`, `Platform`, `Resources`, `Utilities`) 체계 구축
- **초기 RHI 추상화 및 DXC 셰이더 파이프라인**
  - `GPUDevice`, `GPUCommandBuffer`, `GPUBuffer`, `GPUTexture`, `GPUGraphicsPipelineState`, `GPUMesh`, `GPUShader`, `GPUSwapChain`, `GPUTarget`, `GPUFence`로 DirectX 12 자원·명령 추상화
  - `D3DCompiler`에서 `DXCompiler`(`dxcompiler.lib`) 기반 셰이더 로딩(`Standard.vert/frag.hlsl`, `Text.vert/frag.hlsl`) 전환
- **에셋 로더 파이프라인**
  - `AssetSubsystem` 및 타입별 로더(`ModelAssetLoader`, `MaterialAssetLoader`, `ShaderAssetLoader`) 도입
- **3인칭 탱크 및 멀티 레벨 추가 (`World_Stage`)**
  - `Level-1` 헬리콥터 목표 지점 도달 또는 `N` 키 입력 시 `Level-2` 전환
  - `Level-2` 3인칭 탱크(`M26`) 플레이어, 적 탱크 12대, 지상 장애물 50개 이상 배치, 우클릭 타깃 선택 자동 공격(`A` 토글), 보호막(`S` 토글), 전멸 또는 `W` 키 `You Win!` 표시
  - `Level-3` 지형·적 탱크 상대 헬리콥터 전투 및 `V` 키 1·3인칭 시점 전환

## 조작 방법 및 화면 구성

### 디스플레이

- **해상도:** `1280 × 960`
- **창 모드:** 테두리 있는 고정 크기 창(Windowed)

### 화면 구성

- **시작 화면 (`TITLE`):** 회전하는 3D 타이틀·제작자 이름 클릭 시 폭발 이펙트 후 메뉴 화면 전환
- **메뉴 화면 (`MENU`):** `Tutorial`, `Level-1`, `Level-2`, `Level-3`, `Start`, `End` 3D 항목 선택·실행
- **플레이 레벨 (`TUTORIAL`, `LEVEL_1`, `LEVEL_2`, `LEVEL_3`):** 레벨별 지형 위 헬리콥터·탱크 전투 수행, `ESC` 키로 메뉴 화면 복귀

### 조작키

| 입력 | 대상 레벨 | 동작 |
| --- | --- | --- |
| `방향키` | 공통 | 전·후·좌·우 이동 |
| `W` / `A` / `S` / `D` | 헬리콥터 (`Tutorial`, `Level-1`, `Level-3`) | 전·후·좌·우 이동 |
| `Space` / `Ctrl` | 헬리콥터 (`Tutorial`, `Level-1`, `Level-3`) | 고도 상승 / 하락 |
| `마우스 좌클릭 + 드래그` | 공통 | 좌/우 회전(Yaw) |
| `마우스 좌클릭` | 타이틀·메뉴 / 헬리콥터 | 메뉴 선택 / 투사체 발사 |
| `마우스 우클릭` | 탱크 (`Level-2`) | 자동 공격 대상 적 탱크 선택 |
| `A` | 탱크 (`Level-2`) | 선택 적 탱크 자동 공격 토글 |
| `S` | 탱크 (`Level-2`) | 보호막(Shield) 토글 |
| `W` | 탱크 (`Level-2`) | 즉시 클리어 (`You Win!`) |
| `N` | `Level-1` | `Level-2` 즉시 이동 |
| `V` | `Level-3` | 1인칭 / 3인칭 시점 전환 |
| `ESC` | 플레이 레벨 | 메뉴 화면 전환 |

## 개발 환경

| 항목 | 내용 |
| --- | --- |
| 플랫폼 | Windows (`x64` / `Win32`) |
| 빌드 환경 | Visual Studio / MSVC (`v143`) |
| 언어 표준 | C++ Latest (`/std:c++latest`), C Latest (`/std:clatest`) |
| Windows SDK | Windows 10 SDK (`10.0`) |
| 디버깅 작업 디렉터리 | `$(OutDir)` (빌드 시 `Resources/` 및 런타임 DLL 자동 복사) |
| 셰이더 | HLSL (`Resources/Shaders/*.hlsl`, DXC 런타임 컴파일) |
| 솔루션 | [`Lecture_3DGP.slnx`](./Lecture_3DGP.slnx) |

## 디렉터리 및 파일 구조

```text
Homework #4(2026.05.18 ~ 2026.06.17)/
├── External/                                        # 내장 외부 라이브러리 (Headers, Binaries, Libraries)
├── Resources/                                       # 바이너리 메시·모델·머티리얼, 아이콘, HLSL 셰이더
└── Sources/                                         # C++ 소스 코드
    ├── Framework/                                   # 모듈형 서브시스템·RHI 프레임워크
    │   ├── Core/                                    # 엔진·앱 생명주기, 서브시스템, 공통 유틸리티
    │   │   ├── App.hpp / .cpp                       # 앱 측 서브시스템 관리 및 프레임 갱신 루프
    │   │   ├── AppSubsystem.hpp                     # 앱 서브시스템 생명주기 콜백 인터페이스
    │   │   ├── Common.hpp                           # 고정 폭 자료형 별칭 및 엔진 공통 선언
    │   │   ├── Engine.hpp / .cpp                    # 엔진 초기화·메인 루프·종료 제어
    │   │   ├── EngineSubsystem.hpp                  # 엔진 서브시스템 틱 콜백 인터페이스
    │   │   ├── Subsystem.hpp                        # 서브시스템 시작·종료 계약 및 실행 우선순위
    │   │   ├── System.hpp / .cpp                    # 타입별 서브시스템 소유 및 우선순위 생명주기 처리
    │   │   └── SystemStatus.hpp                     # 시스템 실행·종료·오류 상태 열거형
    │   ├── Entities/                                # 월드·엔티티·컴포넌트·변환 계층
    │   │   ├── Component.hpp                        # 엔티티 부착 컴포넌트 생명주기·렌더 콜백
    │   │   ├── Entity.hpp / .cpp                    # 컴포넌트 소유 및 갱신·제거 관리 엔티티
    │   │   ├── Transform.hpp / .cpp                 # 부모·자식 계층 기반 로컬·월드 변환
    │   │   ├── World.hpp / .cpp                     # 엔티티·카메라·광원 관리 및 프레임 갱신·렌더링
    │   │   └── WorldSubsystem.hpp / .cpp            # 월드 등록·전환 및 현재 월드 실행 관리
    │   ├── Graphics/                                # DirectX 12 RHI 래퍼 및 렌더 서브시스템·렌더러 컴포넌트
    │   │   ├── Camera.hpp / .cpp                    # 원근·직교 투영 카메라 컴포넌트
    │   │   ├── GPUBuffer.hpp / .cpp                 # DirectX 12 버퍼 리소스 래퍼
    │   │   ├── GPUCommandBuffer.hpp / .cpp          # GPU 명령 기록·리소스 바인딩·제출 래퍼
    │   │   ├── GPUDevice.hpp / .cpp                 # DirectX 12 장치 및 GPU 리소스·파이프라인 생성 래퍼
    │   │   ├── GPUFence.hpp / .cpp                  # CPU–GPU 동기화용 DirectX 12 펜스 래퍼
    │   │   ├── GPUGraphicsPipelineState.hpp / .cpp  # 셰이더·고정 기능 상태 그래픽 PSO 래퍼
    │   │   ├── GPUMesh.hpp / .cpp                   # GPU 정점·인덱스 버퍼 및 토폴로지 래퍼
    │   │   ├── GPUShader.hpp / .cpp                 # DXC 컴파일 셰이더 바이트코드 래퍼
    │   │   ├── GPUSwapChain.hpp / .cpp              # 스왑 체인·백버퍼·깊이 버퍼 관리 래퍼
    │   │   ├── GPUTarget.hpp                        # 렌더 타깃 및 깊이 뷰 바인딩 구조체
    │   │   ├── GPUTexture.hpp                       # GPU 텍스처 리소스 래퍼
    │   │   ├── MeshRenderer.hpp / .cpp              # 월드 변환·머티리얼 기반 메시 렌더링 컴포넌트
    │   │   └── RenderSubsystem.hpp / .cpp           # 스왑 체인 관리 및 프레임 렌더링 명령 조율
    │   ├── Math/                                    # 벡터·행렬·쿼터니언·색상·경계 볼륨 수학 라이브러리
    │   │   ├── ColorRGB.hpp / .cpp                  # RGB 색상 연산 및 변환
    │   │   ├── ColorRGBA.hpp / .cpp                 # RGBA 색상 연산 및 변환
    │   │   ├── Mathf.hpp                            # 스칼라 수학 함수 및 상수 유틸리티
    │   │   ├── Matrix4x4.hpp / .cpp                 # 4x4 변환 행렬 연산
    │   │   ├── Quaternion.hpp / .cpp                # 회전 쿼터니언 합성·보간·변환
    │   │   ├── Vector2D.hpp / .cpp                  # 2차원 벡터 연산
    │   │   ├── Vector3D.hpp / .cpp                  # 3차원 벡터 연산(내적·외적 등)
    │   │   └── Vector4D.hpp / .cpp                  # 4차원 벡터 연산
    │   ├── Platform/                                # Win32 디스플레이, 이벤트, 입력, 시간 서브시스템
    │   │   ├── Display.hpp / .cpp                   # Win32 창 핸들·크기·위치·스타일 관리
    │   │   ├── DisplayEvents.hpp                    # 창 생성·닫힘·포커스 디스플레이 이벤트 정의
    │   │   ├── DisplayOptions.hpp                   # 초기 창 제목·위치·크기·스타일 옵션 구조체
    │   │   ├── DisplaySubsystem.hpp / .cpp          # Win32 창 클래스 등록·생성·정리 서브시스템
    │   │   ├── Event.hpp                            # 이벤트 페이로드 공통 기반 및 타입 제약
    │   │   ├── EventSubsystem.hpp / .cpp            # 플랫폼 메시지·지연 이벤트 구독 브로드캐스트
    │   │   ├── InputEvents.hpp                      # 입력 활성 상태 변경 이벤트 정의
    │   │   ├── InputProvider.hpp                    # 현재·이전 프레임 키·마우스 상태 조회 인터페이스
    │   │   ├── InputStates.hpp                      # 키보드·마우스 코드 및 입력 상태 정의
    │   │   └── InputSubsystem.hpp / .cpp            # 플랫폼 입력 수집, 포커스·액션·커서 제어
    │   ├── Resources/                               # 에셋 서브시스템 및 타입별 에셋·임포터/로더
    │   │   ├── Asset.hpp                            # 로드된 에셋 원본 경로·이름 기반
    │   │   ├── AssetLoader.hpp                      # 파일 런타임 에셋 로더 공통 계약
    │   │   ├── AssetSubsystem.hpp / .cpp            # 타입별 임포터 등록 및 경로별 캐시 관리
    │   │   ├── MaterialAsset.hpp / .cpp             # 파이프라인·셰이더·텍스처·표면 속성 머티리얼 에셋
    │   │   ├── MaterialAssetLoader.hpp / .cpp       # 바이너리 머티리얼 파일 로더
    │   │   ├── MeshAsset.hpp / .cpp                 # GPU 메시 래퍼 보관 에셋
    │   │   ├── ModelAsset.hpp / .cpp                # 노드 계층·메시·머티리얼 참조 모델 에셋
    │   │   ├── ModelAssetLoader.hpp / .cpp          # 바이너리 모델 계층 로더
    │   │   ├── ShaderAsset.hpp / .cpp               # 컴파일된 셰이더 및 파이프라인 메타데이터 에셋
    │   │   └── ShaderAssetLoader.hpp / .cpp         # HLSL 셰이더 DXC 런타임 컴파일 로더
    │   ├── Utilities/                               # 바이너리·옵션·난수 등 공용 유틸리티
    │   │   └── BinaryUtility.hpp                    # 바이너리 기본 값·문자열 읽기 유틸리티
    │   ├── Core.hpp                                 # Core 모듈 대표 헤더
    │   ├── Entities.hpp                             # Entities 모듈 대표 헤더
    │   ├── Graphics.hpp                             # Graphics 모듈 대표 헤더
    │   ├── Math.hpp                                 # Math 모듈 대표 헤더
    │   ├── Platform.hpp                             # Platform 모듈 대표 헤더
    │   ├── Resources.hpp                            # Resources 모듈 대표 헤더
    │   └── Utilities.hpp                            # Utilities 모듈 대표 헤더
    ├── Game/                                        # 멀티 레벨 헬리콥터·탱크 슈팅 게임 구현
    │   ├── Worlds/                                  # 타이틀·전투 레벨·클리어·실패 월드 구현
    │   │   ├── World_Stage.hpp / .cpp               # 타이틀·메뉴·튜토리얼·레벨 1~3 통합 월드 및 규칙
    │   │   └── World_Title.hpp                      # 예비 타이틀 월드 헤더 (미사용)
    │   ├── Main.cpp                                 # Win32 애플리케이션 진입점 및 실행 루프
    │   ├── MyEngine.hpp / .cpp                      # 엔진 초기화 및 엔진 서브시스템 구성
    │   └── MyGame.hpp / .cpp                        # 앱 서브시스템·월드·디스플레이 초기 구성
    ├── Precompiled.hpp / .cpp                       # 미리 컴파일된 헤더(PCH)
    └── Resource.hpp                                 # Visual Studio 리소스 식별자
```

## 종속성

- **Windows SDK**
  - `DirectX 12` (`d3d12.lib`) / `DXGI` (`dxgi.lib`): GPU 파이프라인 및 스왑 체인 렌더링
  - `DXC` (`dxcompiler.lib`, `dxcompiler.dll`, `dxil.dll`): HLSL 셰이더 컴파일
- **외부 라이브러리 (`External/`)**
  - `DirectX-Headers` / `DirectX-Guids`: DirectX 12 헬퍼(`d3dx12`) 및 GUID 정의
  - `DirectXMath`: SIMD 기반 3D 수학 연산
  - `DirectXTK12` (`DirectXTK12.lib` / `.dll`): DirectX 12 유틸리티 지원
