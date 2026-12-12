# Homework #5(2026.09.21 ~ 2026.11.13) 지침

이 폴더와 모든 하위 경로에 적용합니다. 저장소 루트의 `AGENTS.md`를 기본으로 따르되, 아래에 명시된 과제별 규칙과 예외가 공통 지침과 충돌하면 이 문서를 우선합니다.

* **Framework와 게임:** Framework는 `TUK` 네임스페이스의 기존 공개 API를 유지하며, 게임 코드는 모듈 대표 헤더(`Framework/Core.hpp`, `Framework/Graphics.hpp`, `Framework/Math.hpp`, `Framework/Objects.hpp`, `Framework/Platform.hpp`, `Framework/Resources.hpp`, `Framework/UI.hpp`)를 포함합니다.
* **별칭과 공개 헤더:** 기본 자료형 별칭(`I8`~`I64`, `U8`~`U64`, `F32`, `F64`, `USize`, `ISize`, `Byte`), `Action`·`Predicate`·`Func`, `ASSERT`·`ABORT`는 `Sources/Framework/Core/Common.hpp`에 있습니다. 게임 코드에서는 `Framework/Core.hpp`를 포함하고 6번 과제의 세부 헤더를 가져오지 않습니다.
* **렌더링 및 에셋:** 텍스처와 비트맵 글꼴의 기존 로딩 경로를 유지합니다. 셰이더는 `Resources/Shaders/`, 글꼴 로딩은 `BitmapFontAssetImporter`를 확인합니다. 4번 과제의 텍스처 제외 규칙을 가져오지 않습니다.
* **에셋 내보내기 코드:** `Sources/Framework/Resources/Editor/*.cs`의 바이너리 형식을 바꿀 때만 대응하는 C++ 임포터와 함께 확인합니다. C++ 서식 규칙을 C# 파일에 적용하지 않습니다.
* **빌드 및 생성 파일:** `Precompiled.hpp`, 기존 `External/`, 디버깅 작업 디렉터리 `$(OutDir)`를 유지합니다. Visual Studio가 생성한 `Sources/Resource.hpp`는 일반 주석·서식 정리 대상에서 제외합니다.
