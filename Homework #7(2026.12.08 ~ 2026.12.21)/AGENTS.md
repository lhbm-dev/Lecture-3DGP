# Homework #7(2026.12.08 ~ 2026.12.21) 지침

이 폴더와 모든 하위 경로에 적용합니다. 저장소 루트의 `AGENTS.md`를 기본으로 따르되, 아래에 명시된 과제별 규칙과 예외가 공통 지침과 충돌하면 이 문서를 우선합니다.

* **Framework와 게임:** Framework는 `TUK` 네임스페이스의 기존 공개 API를 유지합니다. 게임 코드는 세부 헤더 대신 `Framework/Core.hpp`, `Framework/Graphics.hpp`, `Framework/Platform.hpp` 등 실제 모듈 대표 헤더를 포함합니다.
* **콘텐츠 경로:** 에셋과 셰이더는 `Content/` 및 `Content/Shaders/`에서 관리합니다. 이전 과제의 `Resources/`를 전제로 경로를 바꾸지 않습니다.
* **에셋 내보내기 코드:** `Sources/Framework/Content/Editor/*.cs`의 바이너리 형식을 바꿀 때만 대응하는 C++ 임포터와 함께 확인합니다. C++ 서식 규칙을 C# 파일에 적용하지 않습니다.
* **빌드 및 생성 파일:** `Precompiled.hpp`, 기존 `External/`, 디버깅 작업 디렉터리 `$(OutDir)`를 유지합니다. Visual Studio가 생성한 `Sources/Resources.hpp`는 일반 주석·서식 정리 대상에서 제외합니다.
* **별칭 및 진단 매크로 위치:** 기본 자료형 별칭(`I8`~`I64`, `U8`~`U64`, `F32`, `F64`, `USize`, `ISize`, `Byte`)은 `Sources/Framework/Core/Types.hpp`, `Action`·`Predicate`·`Func`는 `Sources/Framework/Core/Delegate.hpp`, `ASSERT`·`ABORT`는 `Sources/Framework/Core/Assert.hpp`에 두고, 게임 코드에서는 이를 제공하는 `Framework/Core.hpp`를 포함합니다.
