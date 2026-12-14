/**
 * @file
 * @brief 장면 교체 시 페이드 오버레이와 입력 차단을 처리하는 전환 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Resources.hpp"

#include "Transition.hpp"

/**
 * @class SceneTransition
 * @brief 장면 교체 전후에 사용하는 전환 동작을 제공합니다.
 */
class SceneTransition : public Transition
{
public:
	using Transition::Transition;

	/**
	 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
	 */
	void OnAwake() override;

	/**
	 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
	 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
	 */
	void OnPostRender(TUK::GPUCommandBuffer& commandBuffer) override;

	/**
	 * @brief 해당 컴포넌트를 제거할 때 호출됩니다.
	 */
	void OnDestroy() override;

	/**
	 * @brief 재생 상태를 초기화하고 예약한 대상 장면을 비웁니다.
	 */
	void Reset() noexcept override;

	/**
	 * @brief 화면 덮기가 끝나면 예약한 대상 장면으로의 전환을 요청합니다.
	 */
	void OpenComplete() override;

	/**
	 * @brief 전환 효과가 사라지면 이전 입력 상태를 복원하고 대상 장면을 비웁니다.
	 */
	void CloseComplete() override;

	/**
	 * @brief 유효한 대상 장면과 재생 시간을 받아 전환을 시작하고 전환 동안 입력을 막습니다.
	 * @param[in,out] scene 전환 효과 뒤에 진입할 대상 장면
	 * @param[in] duration 열기 및 닫기 전환에 적용할 지속 시간
	 * @return 전환 시작 여부(이미 진행 중이거나 대상 또는 시간이 유효하지 않으면 시작하지 않음)
	 */
	[[nodiscard]] bool Go(TUK::Scene* scene, TUK::F32 duration = 0.35f);

	/**
	 * @brief 닫기를 시작하고 예약된 대상 장면으로의 교체를 장면 관리 기능에 요청합니다.
	 */
	virtual void NextScene();

	/**
	 * @brief 활성 상태에 해당하는지 확인합니다.
	 * @return 해당 전환의 진행 여부
	 */
	[[nodiscard]] bool IsActive() const noexcept;

	/**
	 * @brief 전환 효과 뒤에 진입할 장면을 반환합니다.
	 * @return 전환 대상으로 설정한 장면
	 * @retval nullptr 예약된 대상 장면이 없는 경우
	 */
	[[nodiscard]] TUK::Scene* GetTargetScene() const noexcept;

	/**
	 * @brief 지정한 장면을 전환 대상으로 설정합니다.
	 * @param[in,out] scene 전환 효과 뒤에 진입할 장면
	 */
	void SetTargetScene(TUK::Scene* scene) noexcept;

	/**
	 * @brief 해당 장면 전환 효과에 사용하는 머티리얼을 반환합니다.
	 * @return 해당 장면 전환 효과에 사용하는 머티리얼을 가리키는 포인터
	 * @retval nullptr 머티리얼이 설정되지 않은 경우
	 */
	[[nodiscard]] const TUK::MaterialAsset* GetMaterial() const noexcept;

	/**
	 * @brief 머티리얼을 지정합니다.
	 * @param[in] value 새로 설정할 머티리얼
	 */
	void SetMaterial(const TUK::MaterialAsset* value) noexcept;

	/**
	 * @brief 페이드 색상을 반환합니다.
	 * @return 페이드 색상 참조
	 */
	[[nodiscard]] const TUK::ColorRGBA<TUK::F32>& GetFadeColor() const noexcept;

	/**
	 * @brief 지정한 색으로 장면 전환 중 화면을 가릴 색을 설정합니다.
	 * @param[in] value 장면 전환 중 화면을 덮을 색
	 */
	void SetFadeColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept;

	/**
	 * @brief 다음 장면으로 넘어갈 때의 이벤트를 반환합니다.
	 * @return 다음 장면 전환을 구독할 델리게이트 참조
	 */
	[[nodiscard]] TUK::Delegate<>& OnNextScene() noexcept;

private:
	/**
	 * @brief 장면 전환 요청을 전달할 장면 서브시스템.
	 */
	TUK::SceneSubsystem* scenes = nullptr;

	/**
	 * @brief 입력.
	 */
	TUK::InputSubsystem* input = nullptr;

	/**
	 * @brief 해당 장면 전환 효과에 사용하는 머티리얼.
	 */
	const TUK::MaterialAsset* material = nullptr;

	/**
	 * @brief 머티리얼 경로.
	 */
	std::filesystem::path materialPath = "Resources/Materials/SceneTransition.tukmat";

	/**
	 * @brief 장면 전환 중 화면을 가릴 색상.
	 */
	TUK::ColorRGBA<TUK::F32> fadeColor{ 0.0f, 0.0f, 0.0f, 1.0f };

	/**
	 * @brief 전환 효과 뒤에 진입할 장면.
	 */
	TUK::Scene* targetScene = nullptr;

	/**
	 * @brief 전환 효과가 시작되기 전의 입력 활성 상태.
	 */
	bool wasInputEnabled = true;

	/**
	 * @brief 장면 퇴장 리스너 식별자.
	 */
	TUK::Delegate<TUK::Scene*>::ListenerId exitSceneListenerId = 0;

	/**
	 * @brief 다음 장면 전환 요청 직전에 호출되는 델리게이트.
	 */
	TUK::Delegate<> onNextScene;
};

inline bool SceneTransition::IsActive() const noexcept
{
	return GetState() != TransitionState::IDLE && GetState() != TransitionState::CLOSE_COMPLETE;
}

inline TUK::Scene* SceneTransition::GetTargetScene() const noexcept
{
	return targetScene;
}

inline void SceneTransition::SetTargetScene(TUK::Scene* scene) noexcept
{
	targetScene = scene;
}

inline const TUK::MaterialAsset* SceneTransition::GetMaterial() const noexcept
{
	return material;
}

inline void SceneTransition::SetMaterial(const TUK::MaterialAsset* value) noexcept
{
	material = value;
	if (material)
	{
		materialPath = material->GetPath();
	}
}

inline const TUK::ColorRGBA<TUK::F32>& SceneTransition::GetFadeColor() const noexcept
{
	return fadeColor;
}

inline void SceneTransition::SetFadeColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept
{
	fadeColor = value;
}

inline TUK::Delegate<>& SceneTransition::OnNextScene() noexcept
{
	return onNextScene;
}
