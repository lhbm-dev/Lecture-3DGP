/**
 * @file
 * @brief 전차 캐릭터의 공통 애니메이션 구성을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TankCharacter.hpp"

#include <format>

#include "Framework/Core.hpp"

using namespace TUK;

void TankCharacter::InitializeTankAnimator(AssetSubsystem* assets, std::string_view assetStem)
{
	const AnimationClip* idleClip =
		assets->LoadAsset<AnimationClip>(std::format("Content/Animations/{}_Idle.tukanim", assetStem));
	const AnimationClip* driveClip =
		assets->LoadAsset<AnimationClip>(std::format("Content/Animations/{}_TrackDrive.tukanim", assetStem));
	const AnimationClip* fireClip =
		assets->LoadAsset<AnimationClip>(std::format("Content/Animations/{}_FireRecoil.tukanim", assetStem));
	const bool hasRequiredClips = idleClip && driveClip && fireClip;
	ASSERT_FMT(hasRequiredClips, "전차 애니메이션 클립을 불러오지 못했습니다: {}", assetStem);

	animatorController.AddBoolParameter("IsMoving", false);
	animatorController.AddFloatParameter("DriveSpeed", 1.0f);
	animatorController.AddTriggerParameter("Fire");

	animatorController.AddState("Idle", idleClip, EAnimationLoopMode::LOOP, 1.0f);
	if (AnimatorState* driveState = animatorController.AddState("Drive", driveClip, EAnimationLoopMode::LOOP, 1.0f))
	{
		driveState->speedParameter = "DriveSpeed";
	}

	animatorController.AddState("Fire", fireClip, EAnimationLoopMode::ONCE, 1.0f);
	animatorController.AddTransition(
		"Idle",
		AnimatorTransition{
			.targetState = "Drive",
			.conditions = { AnimatorCondition::BoolTrue("IsMoving") },
			.transitionDuration = 0.08f });
	animatorController.AddTransition(
		"Drive",
		AnimatorTransition{
			.targetState = "Idle",
			.conditions = { AnimatorCondition::BoolFalse("IsMoving") },
			.transitionDuration = 0.12f });
	animatorController.AddAnyStateTransition(
		AnimatorTransition{
			.targetState = "Fire",
			.conditions = { AnimatorCondition::Trigger("Fire") },
			.transitionDuration = 0.02f,
			.canTransitionToSelf = true });
	animatorController.AddTransition(
		"Fire",
		AnimatorTransition{
			.targetState = "Drive",
			.conditions = { AnimatorCondition::BoolTrue("IsMoving") },
			.hasExitTime = true,
			.exitTime = 1.0f,
			.transitionDuration = 0.08f });
	animatorController.AddTransition(
		"Fire",
		AnimatorTransition{
			.targetState = "Idle",
			.conditions = { AnimatorCondition::BoolFalse("IsMoving") },
			.hasExitTime = true,
			.exitTime = 1.0f,
			.transitionDuration = 0.10f });

	Animator* animator = AddComponent<Animator>();
	animator->SetController(&animatorController);
}
