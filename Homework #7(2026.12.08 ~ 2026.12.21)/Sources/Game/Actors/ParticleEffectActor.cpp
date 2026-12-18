/**
 * @file
 * @brief GPU 파티클 시뮬레이터와 렌더러를 내장해 연기 등 파티클 이펙트를 재생하는 파생 액터 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ParticleEffectActor.hpp"

#include <array>
#include <utility>

#include "Framework/Content.hpp"
#include "Framework/Graphics.hpp"

#include "../Components/ExplosionEffect.hpp"

using namespace TUK;

void ParticleEffectActor::OnStart(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	const ShaderAsset* compute = assets->LoadAsset<ShaderAsset>("Content/Shaders/ParticlesSimulation.comp.cso");
	bool               started = false;

	if (compute)
	{
		switch (mode)
		{
		case ParticleMode::DEBRIS:
			started = StartDebris(assets, compute);
			break;
		case ParticleMode::EXPLOSION:
			started = StartExplosion(assets, compute);
			break;
		default:
			started = StartSmoke(assets, compute);
			break;
		}
	}

	if (!started)
	{
		Destroy();
		if (onComplete)
		{
			Action<> callback = std::move(onComplete);
			callback();
		}

		return;
	}

	GetComponent<ParticleSimulator>()->SetOnComplete(std::move(onComplete));
}

bool ParticleEffectActor::StartSmoke(AssetSubsystem* assets, const ShaderAsset* compute)
{
	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>("Content/Materials/SmokeParticle.tukmat");
	if (!material)
	{
		return false;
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
	return true;
}

void ParticleEffectActor::SetSmokePreset(SmokeEffectPreset value) noexcept
{
	mode = ParticleMode::SMOKE;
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

void ParticleEffectActor::SetDebris(USize variant, bool playerDebris) noexcept
{
	mode = ParticleMode::DEBRIS;
	debrisVariant = variant;
	isPlayerDebris = playerDebris;
}

void ParticleEffectActor::SetExplosion(F32 lightRangeBonus) noexcept
{
	mode = ParticleMode::EXPLOSION;
	explosionLightRangeBonus = lightRangeBonus;
}

void ParticleEffectActor::SetOnComplete(Action<> callback) noexcept
{
	onComplete = std::move(callback);
}

bool ParticleEffectActor::StartDebris(AssetSubsystem* assets, const ShaderAsset* compute)
{
	static constexpr std::array ENEMY_MESH_PATHS{
		"Content/Meshes/EnemyArmorShard_01.tukmesh",
		"Content/Meshes/EnemyArmorShard_02.tukmesh",
		"Content/Meshes/EnemyArmorShard_03.tukmesh"
	};
	static constexpr std::array PLAYER_MESH_PATHS{
		"Content/Meshes/PlayerArmorShard_01.tukmesh",
		"Content/Meshes/PlayerArmorShard_02.tukmesh",
		"Content/Meshes/PlayerArmorShard_03.tukmesh"
	};

	const auto&          meshPaths = isPlayerDebris ? PLAYER_MESH_PATHS : ENEMY_MESH_PATHS;
	const MeshAsset*     mesh = assets->LoadAsset<MeshAsset>(meshPaths[debrisVariant % meshPaths.size()]);
	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>(
		isPlayerDebris
			? "Content/Materials/PlayerArmorDebrisParticle.tukmat"
			: "Content/Materials/EnemyArmorDebrisParticle.tukmat");
	if (!mesh || !material)
	{
		return false;
	}

	SetName("Destruction Debris");

	ParticleSimulator* simulator = AddComponent<ParticleSimulator>();
	simulator->SetComputeShader(compute);
	simulator->SetMode(ParticleMode::DEBRIS);
	simulator->SetEmissionSettings({
		.particleCount = 112,
		.minLifetime = 0.80f,
		.maxLifetime = 1.65f,
		.burstDuration = 1.65f
	});
	simulator->SetMotionSettings({
		.minSpreadSpeed = 7.0f,
		.maxSpreadSpeed = 28.0f,
		.minRiseSpeed = 5.0f,
		.maxRiseSpeed = 18.0f,
		.gravity = -18.0f
	});

	ParticleRenderer* renderer = AddComponent<ParticleRenderer>();
	renderer->SetMaterial(material);
	renderer->SetMesh(mesh);
	renderer->SetSizeSettings({
		.minSize = 0.20f,
		.maxSize = 0.95f
	});
	renderer->SetAppearanceSettings({
		.startColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.endColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.fadeStart = 1.0f,
		.fadeEnd = 1.0f,
		.shrinkDuration = 0.22f
	});
	renderer->SetDebrisSettings({
		.baseSpinSpeed = 5.0f,
		.spinSpeedStep = 1.0f,
		.spinVariants = 7,
		.spinPhaseStep = 2.39996f,
		.secondarySpinScale = 0.71f,
		.ambientLight = 0.95f,
		.diffuseLight = 0.45f,
		.smoothShininess = 32.0f,
		.roughShininess = 4.0f,
		.smoothSpecular = 0.18f,
		.roughSpecular = 0.025f,
		.lightDirection = { 0.36f, 0.8f, -0.48f }
	});

	return true;
}

bool ParticleEffectActor::StartExplosion(AssetSubsystem* assets, const ShaderAsset* compute)
{
	constexpr F32 EXPLOSION_LIGHT_RANGE = 28.0f;

	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>("Content/Materials/ExplosionParticle.tukmat");
	if (!material)
	{
		return false;
	}

	SetName("Destruction Explosion");

	ParticleSimulator* simulator = AddComponent<ParticleSimulator>();
	simulator->SetComputeShader(compute);
	simulator->SetMode(ParticleMode::EXPLOSION);
	simulator->SetEmissionSettings({
		.particleCount = 14,
		.minLifetime = 0.60f,
		.maxLifetime = 0.95f,
		.burstDuration = 1.45f,
		.primaryLifetime = 1.15f
	});
	simulator->SetMotionSettings({
		.minSpreadSpeed = 4.0f,
		.maxSpreadSpeed = 8.5f,
		.minRiseSpeed = 2.0f,
		.maxRiseSpeed = 5.5f,
		.gravity = 0.0f,
		.primaryRiseSpeed = 1.8f
	});
	simulator->SetExplosionSettings({
		.sequenceDuration = 0.42f,
		.maxSpawnJitter = 0.05f,
		.minInitialRadius = 2.0f,
		.maxInitialRadius = 5.5f
	});

	ParticleRenderer* renderer = AddComponent<ParticleRenderer>();
	renderer->SetMaterial(material);
	renderer->SetSizeSettings({
		.minSize = 2.8f,
		.maxSize = 6.5f,
		.minInstanceScale = 0.9f,
		.maxInstanceScale = 1.5f,
		.primaryScale = 2.4f
	});
	renderer->SetAppearanceSettings({
		.startColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.endColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.fadeStart = 0.76f,
		.fadeEnd = 1.0f
	});
	renderer->SetAnimationSettings({ .smokeFrameEase = 0.0f, .explosionGrowthEnd = 0.75f });

	AttachExplosionLight(this, EXPLOSION_LIGHT_RANGE + explosionLightRangeBonus);
	return true;
}
