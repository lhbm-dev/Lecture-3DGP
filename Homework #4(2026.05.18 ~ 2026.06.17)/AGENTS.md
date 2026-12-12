# Homework #4(2026.05.18 ~ 2026.06.17) 지침

이 폴더와 모든 하위 경로에 적용합니다. 저장소 루트의 `AGENTS.md`를 기본으로 따르되, 아래에 명시된 과제별 규칙과 예외가 공통 지침과 충돌하면 이 문서를 우선합니다.

* **Framework와 게임:** Framework는 `TUK` 네임스페이스의 기존 공개 API를 유지하며, 게임 코드는 공통 4.2절·5.10절에 따라 모듈 대표 헤더(`Framework/Core.hpp`, `Framework/Entities.hpp`, `Framework/Graphics.hpp`, `Framework/Math.hpp`, `Framework/Platform.hpp`, `Framework/Resources.hpp`, `Framework/Utilities.hpp`)를 사용합니다.
* **별칭과 진단 매크로:** 기본 자료형 별칭(`I8`~`I64`, `U8`~`U64`, `F32`, `F64`, `USize`, `ISize`, `Byte`)은 `Sources/Framework/Core/Common.hpp`에 있으며, 게임 코드에서는 대표 헤더 `Framework/Core.hpp`를 포함합니다. `Delegate.hpp`, 5번 과제의 콜백 별칭 체계, `ASSERT`·`ABORT` 매크로를 전제로 변경하지 않습니다.
* **렌더링 및 셰이더 예외:** 과제용 글씨는 3D 메쉬로 렌더링하며, 5번 과제의 텍스처 매핑이나 비트맵 글꼴에 의존하지 않습니다. 리소스와 셰이더는 `Resources/`와 `Resources/Shaders/`에서 관리하며, `Resources/Shaders/.editorconfig`의 `*.hlsl` `CRLF` 줄바꿈 설정을 유지합니다.
* **빌드 및 생성 파일:** `Precompiled.hpp`, 기존 `External/`, 디버깅 작업 디렉터리 `$(OutDir)`를 유지합니다. Visual Studio가 생성한 `Sources/Resource.hpp`는 일반 주석·서식 정리 대상에서 제외합니다.
