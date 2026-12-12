# Homework #2(2026.05.15 ~ 2026.06.01) 지침

이 폴더와 모든 하위 경로에 적용합니다. 저장소 루트의 `AGENTS.md`를 기본으로 따르되, 아래에 명시된 과제별 규칙과 예외가 공통 지침과 충돌하면 이 문서를 우선합니다.

* **기술 및 구조:** DirectX 12와 기존 `GameObject`·`Scene` 구조를 사용합니다. `Sources/Framework`는 `TUK` 네임스페이스로 `RenderSystem`, `SceneSystem`, `ResourceSystem` 등 현재 공개 이름을 유지하며, 게임 코드는 세부 헤더 대신 대표 헤더 `Framework/Framework.hpp`를 포함합니다. 다른 과제의 모듈 구조를 임의로 들여오지 않습니다.
* **빌드 및 경로:** PCH `Precompiled.hpp`, 디버깅 작업 디렉터리 `$(ProjectDir)`를 유지합니다. 셰이더 진입점과 리소스 경로는 `Resources/Shaders/`와 실제 로딩 코드를 함께 확인합니다.
* **에셋 호환성:** `Sources/BinarySceneWriterWithMaterial.cs`가 생성하는 에셋 형식을 바꿀 때만 C# 내보내기 코드와 C++ 로딩 경로를 함께 확인합니다. C++ 서식 규칙을 C# 파일에 적용하지 않습니다.
* **별칭 및 진단 매크로:** `Types.hpp`, `Delegate.hpp`, 공통 자료형·콜백 별칭 및 `ASSERT`·`ABORT` 매크로를 전제로 수정하지 않습니다.
