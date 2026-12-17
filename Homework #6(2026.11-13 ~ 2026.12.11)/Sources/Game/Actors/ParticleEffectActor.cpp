/**
 * @file
 * @brief GPU 파티클 시뮬레이터와 렌더러를 내장해 연기 등 파티클 이펙트를 재생하는 파생 액터 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ParticleEffectActor.hpp"

#include "Framework/Content.hpp"
#include "Framework/Graphics.hpp"

using namespace TUK;

void ParticleEffectActor::OnStart(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>("Content/Materials/SmokeParticle.tukmat");
	const ShaderAsset*   compute = assets->LoadAsset<ShaderAsset>("Content/Shaders/ParticlesSimulation.comp.cso");
	if (!material || !compute)
	{
		return;
	}

	const bool isMuzzle = preset == SmokeEffectPreset::MUZZLE;
	const bool isHeavy = preset == SmokeEffectPreset::DAMAGE_HEAVY;
	SetName(isMuzzle ? "Muzzle Smoke" : "Damage Smoke");

	ParticleSimulator* simulator = AddComponent<ParticleSimulator>();
	simulator->SetComputeShader(compute);
	simulator->SetMode(ParticleMode::SMOKE);

	if (isMuzzle)
	{
		simulator->SetEmissionSettings({
			.particleCount = 12u,
			.minLifetime = 1.15f,
			.maxLifetime = 1.55f,
			.burstDuration = 1.65f });
		simulator->SetMotionSettings({
			.minSpreadSpeed = 0.65f,
			.maxSpreadSpeed = 1.65f,
			.minRiseSpeed = 1.0f,
			.maxRiseSpeed = 1.7f,
			.gravity = 0.0f });
		simulator->SetSmokeSettings({
			.maxSpawnDelay = 0.10f,
			.minForwardDistance = 0.7f,
			.maxForwardDistance = 1.55f,
			.forwardDamping = 5.0f });
	}
	else if (isHeavy)
	{
		simulator->SetEmissionSettings({
			.particleCount = 18u,
			.minLifetime = 1.80f,
			.maxLifetime = 2.60f,
			.burstDuration = 2.70f });
		simulator->SetMotionSettings({
			.minSpreadSpeed = 0.65f * scaleFactor,
			.maxSpreadSpeed = 1.60f * scaleFactor,
			.minRiseSpeed = 3.2f * scaleFactor,
			.maxRiseSpeed = 5.2f * scaleFactor,
			.gravity = 0.0f });
		simulator->SetSmokeSettings({
			.maxSpawnDelay = 0.06f,
			.minForwardDistance = 0.0f,
			.maxForwardDistance = 0.0f,
			.forwardDamping = 5.0f });
	}
	else
	{
		simulator->SetEmissionSettings({
			.particleCount = 10u,
			.minLifetime = 1.40f,
			.maxLifetime = 2.00f,
			.burstDuration = 2.10f });
		simulator->SetMotionSettings({
			.minSpreadSpeed = 0.35f * scaleFactor,
			.maxSpreadSpeed = 0.90f * scaleFactor,
			.minRiseSpeed = 1.8f * scaleFactor,
			.maxRiseSpeed = 3.0f * scaleFactor,
			.gravity = 0.0f });
		simulator->SetSmokeSettings({
			.maxSpawnDelay = 0.10f,
			.minForwardDistance = 0.0f,
			.maxForwardDistance = 0.0f,
			.forwardDamping = 5.0f });
	}

	simulator->SetLaunchDirection(launchDirection);

	ParticleRenderer* renderer = AddComponent<ParticleRenderer>();
	renderer->SetMaterial(material);

	if (isMuzzle)
	{
		renderer->SetSizeSettings({
			.minSize = 0.714f,
			.maxSize = 2.38f,
			.minInstanceScale = 0.8f,
			.maxInstanceScale = 1.2f });
		renderer->SetAppearanceSettings({
			.startColor = ColorRGBA<F32>{ 1.0f, 1.0f, 1.0f, 0.75f },
			.endColor = ColorRGBA<F32>{ 1.0f, 1.0f, 1.0f, 0.75f },
			.fadeStart = 0.50f,
			.fadeEnd = 1.0f });
	}
	else if (isHeavy)
	{
		renderer->SetSizeSettings({
			.minSize = 1.35f * scaleFactor,
			.maxSize = 3.80f * scaleFactor,
			.minInstanceScale = 0.85f,
			.maxInstanceScale = 1.30f });
		renderer->SetAppearanceSettings({
			.startColor = ColorRGBA<F32>{ 0.16f, 0.15f, 0.15f, 0.95f },
			.endColor = ColorRGBA<F32>{ 0.24f, 0.23f, 0.22f, 0.80f },
			.fadeStart = 0.55f,
			.fadeEnd = 1.0f });
	}
	else
	{
		renderer->SetSizeSettings({
			.minSize = 0.85f * scaleFactor,
			.maxSize = 2.40f * scaleFactor,
			.minInstanceScale = 0.8f,
			.maxInstanceScale = 1.2f });
		renderer->SetAppearanceSettings({
			.startColor = ColorRGBA<F32>{ 0.48f, 0.46f, 0.45f, 0.78f },
			.endColor = ColorRGBA<F32>{ 0.36f, 0.35f, 0.34f, 0.60f },
			.fadeStart = 0.50f,
			.fadeEnd = 1.0f });
	}

	renderer->SetAnimationSettings({ .smokeFrameEase = 0.25f, .explosionGrowthEnd = 0.0f });
}

void ParticleEffectActor::SetSmokePreset(SmokeEffectPreset value) noexcept
{
	preset = value;
}

void ParticleEffectActor::SetLaunchDirection(const Vector3D<F32>& value) noexcept
{
	launchDirection = value;
}

void ParticleEffectActor::SetScaleFactor(F32 value) noexcept
{
	scaleFactor = value;
}
