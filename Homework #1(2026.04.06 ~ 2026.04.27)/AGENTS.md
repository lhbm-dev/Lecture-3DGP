# Homework #1(2026.04.06 ~ 2026.04.27) 지침

이 폴더와 모든 하위 경로에 적용합니다. 저장소 루트의 `AGENTS.md`를 기본으로 따르되, 아래에 명시된 과제별 규칙과 예외가 공통 지침과 충돌하면 이 문서를 우선합니다.

* **기술 및 진입점:** `Sources/Game/Main.cpp`, `Sources/Framework/Window.*`, `Sources/Framework/Renderer.*`를 기준으로 확인합니다. 이 과제는 Win32/GDI 렌더러를 사용하므로 DirectX 12나 셰이더 도입을 전제로 수정하지 않습니다.
* **Framework와 게임:** `Sources/Framework`는 `TUK` 네임스페이스를 사용하며 게임 코드는 세부 헤더 대신 대표 헤더 `Framework/Framework.hpp`를 포함합니다. `Object`와 `Scene` 등 이 과제의 공개 이름을 유지하고, 공통 자료형·콜백 별칭이나 `ASSERT`·`ABORT` 매크로가 이 과제에 있다고 가정하지 않습니다.
* **빌드 및 경로:** `.vcxproj`의 C++20(`stdcpp20`) 설정과 `Precompiled.hpp`를 유지합니다. 리소스는 `Resources/`에 두고, 디버깅 작업 디렉터리는 `$(ProjectDir)`입니다.
