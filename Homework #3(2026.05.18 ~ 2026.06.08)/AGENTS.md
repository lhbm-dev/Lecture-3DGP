# Homework #3(2026.05.18 ~ 2026.06.08) 지침

이 폴더와 모든 하위 경로에 적용합니다. 저장소 루트의 `AGENTS.md`를 기본으로 따르되, 아래에 명시된 과제별 규칙과 예외가 공통 지침과 충돌하면 이 문서를 우선합니다.

* **기술 및 구조:** DirectX 12와 기존 `GameObject`·`Scene` 구조를 사용합니다. `Sources/Framework`는 `TUK` 네임스페이스를 유지하며 게임 코드는 세부 헤더 대신 대표 헤더 `Framework/Framework.hpp`를 포함합니다. 지형·모델·애니메이션 변경은 `Terrain`, `Model`, `Animator`, `AnimationClip`과 해당 로딩 경로를 기준으로 확인합니다.
* **빌드 및 경로:** PCH `Precompiled.hpp`, 디버깅 작업 디렉터리 `$(ProjectDir)`를 유지합니다. `Resources/Shaders/Standard.hlsl` 변경 시 해당 렌더링 경로와 함께 확인합니다.
* **에셋 호환성:** 모델 형식을 바꿀 때는 `Sources/ModelExporter.cs`의 내보내기 형식과 C++ `Model` 로딩 형식을 함께 확인합니다. C++ 서식 규칙을 C# 파일에 적용하지 않습니다.
* **별칭 및 진단 매크로:** `Types.hpp`, `Delegate.hpp`, 공통 자료형·콜백 별칭 및 `ASSERT`·`ABORT` 매크로를 전제로 수정하지 않습니다.
