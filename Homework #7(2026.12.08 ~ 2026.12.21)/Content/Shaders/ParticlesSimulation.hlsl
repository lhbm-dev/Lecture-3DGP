/**
 * @file
 * @brief GPU 컴퓨트 단계에서 파티클의 위치, 속도, 수명을 시뮬레이션합니다.
 */

#pragma compute CSMain

#pragma pack_matrix(row_major)

#include "ParticlesCommon.hlsli"

cbuffer SimulationConstants : register(b0, space1)
{
	float  deltaTime;
	uint   particleCount;
	uint   initialize;
	float  burstElapsed;
	float3 launchDirection;
	uint   effect;
	float2 lifetimeRange;
	float  primaryLifetime;
	float  gravity;
	float2 spreadSpeedRange;
	float2 riseSpeedRange;
	float  primaryRiseSpeed;
	float  fountainInitialAgeSpread;
	float  smokeMaxSpawnDelay;
	float  smokeForwardDamping;
	float2 smokeForwardDistanceRange;
	float  explosionSequenceDuration;
	float  explosionMaxSpawnJitter;
	float2 explosionInitialRadiusRange;
	float2 padding;
};

RWStructuredBuffer<ParticleState> writableParticles : register(u0);

static const uint DEBRIS_EFFECT = 1u;
static const uint SMOKE_EFFECT = 2u;
static const uint EXPLOSION_EFFECT = 3u;

void AdvanceParticle(inout ParticleState particle, float elapsed)
{
	const float3 acceleration = float3(0.0f, gravity, 0.0f);
	particle.positionAge.xyz += (particle.velocityLifetime.xyz + 0.5f * elapsed * acceleration) * elapsed;
	particle.positionAge.w += elapsed;
	particle.velocityLifetime.xyz += acceleration * elapsed;
}

ParticleState SpawnParticle(uint index, bool stagger)
{
	const uint  seed = index * 5u;
	const float angle = RandomParticle01(seed + 1u) * 6.2831853f;
	const float speed = lerp(spreadSpeedRange.x, spreadSpeedRange.y, RandomParticle01(seed + 2u));
	const float rise = lerp(riseSpeedRange.x, riseSpeedRange.y, RandomParticle01(seed + 3u));
	const float lifetime = lerp(lifetimeRange.x, lifetimeRange.y, RandomParticle01(seed + 4u));

	ParticleState particle;
	particle.positionAge = float4(0.0f, 0.0f, 0.0f, 0.0f);
	particle.velocityLifetime = float4(speed * cos(angle), rise, speed * sin(angle), lifetime);
	if (stagger)
	{
		AdvanceParticle(particle, lifetime * RandomParticle01(seed + 5u) * saturate(fountainInitialAgeSpread));
	}

	return particle;
}

ParticleState UpdateDebris(uint index, float elapsed)
{
	const uint   seed = index * 5u + 113u;
	const float  angle = RandomParticle01(seed + 1u) * 6.2831853f;
	const float  speed = lerp(spreadSpeedRange.x, spreadSpeedRange.y, RandomParticle01(seed + 2u));
	const float  rise = lerp(riseSpeedRange.x, riseSpeedRange.y, RandomParticle01(seed + 3u));
	const float  lifetime = lerp(lifetimeRange.x, lifetimeRange.y, RandomParticle01(seed + 4u));
	const float3 velocity = float3(speed * cos(angle), rise, speed * sin(angle));
	const float3 acceleration = float3(0.0f, gravity, 0.0f);

	ParticleState particle;
	particle.positionAge = float4((velocity + 0.5f * acceleration * elapsed) * elapsed, elapsed);
	particle.velocityLifetime = float4(velocity + acceleration * elapsed, lifetime);
	return particle;
}

ParticleState UpdateSmoke(uint index, float elapsed)
{
	const uint   seed = 211u + index * 7u;
	const float  age = elapsed - RandomParticle01(seed + 1u) * smokeMaxSpawnDelay;
	const float  lifetime = lerp(lifetimeRange.x, lifetimeRange.y, RandomParticle01(seed + 2u));
	const float  time = clamp(age, 0.0f, lifetime);
	const float  angle = RandomParticle01(seed + 3u) * 6.2831853f;
	const float  spread = lerp(spreadSpeedRange.x, spreadSpeedRange.y, RandomParticle01(seed + 4u));
	const float  rise = lerp(riseSpeedRange.x, riseSpeedRange.y, RandomParticle01(seed + 5u));
	const float  forwardDistance = lerp(smokeForwardDistanceRange.x, smokeForwardDistanceRange.y, RandomParticle01(seed + 6u))
		* (1.0f - exp(-smokeForwardDamping * time));
	const float3 drift = float3(cos(angle) * spread, rise, sin(angle) * spread);
	const float3 acceleration = float3(0.0f, gravity, 0.0f);
	const float3 position = launchDirection * forwardDistance + (drift + 0.5f * acceleration * time) * time;

	ParticleState particle;
	particle.positionAge = float4(position, age);
	particle.velocityLifetime = float4(drift + acceleration * time, lifetime);
	return particle;
}

ParticleState UpdateExplosion(uint index, float elapsed)
{
	const uint   seed = 593u + index * 7u;
	const bool   primary = index == 0u;
	// 입자 수가 달라져도 주변 폭발은 같은 시간 구간에 걸쳐 시작합니다.
	const float  order = float(index) / float(max(particleCount - 1u, 1u));
	const float  delay = primary ? 0.0f : (order * explosionSequenceDuration + RandomParticle01(seed + 1u) * explosionMaxSpawnJitter);
	const float  age = elapsed - delay;
	const float  lifetime = primary && primaryLifetime > 0.0f
		? primaryLifetime
		: lerp(lifetimeRange.x, lifetimeRange.y, RandomParticle01(seed + 2u));
	const float  time = clamp(age, 0.0f, lifetime);
	const float  angle = float(index) * 2.39996f + RandomParticle01(seed + 3u) * 0.5f;
	const float3 radial = float3(cos(angle), 0.0f, sin(angle));
	const float  spread = primary ? 0.0f : lerp(spreadSpeedRange.x, spreadSpeedRange.y, RandomParticle01(seed + 4u));
	const float  rise = primary ? primaryRiseSpeed : lerp(riseSpeedRange.x, riseSpeedRange.y, RandomParticle01(seed + 5u));
	const float  initialRadius = primary ? 0.0f : lerp(explosionInitialRadiusRange.x, explosionInitialRadiusRange.y, RandomParticle01(seed + 6u));

	const float3 velocity = radial * spread + float3(0.0f, rise, 0.0f);
	const float3 acceleration = float3(0.0f, gravity, 0.0f);
	const float3 position = radial * initialRadius + (velocity + 0.5f * acceleration * time) * time;

	ParticleState particle;
	particle.positionAge = float4(position, age);
	particle.velocityLifetime = float4(velocity + acceleration * time, lifetime);
	return particle;
}

[numthreads(64, 1, 1)]
void CSMain(uint3 dispatchThread : SV_DispatchThreadID)
{
	const uint index = dispatchThread.x;
	if (index >= particleCount)
	{
		return;
	}

	if (effect == SMOKE_EFFECT)
	{
		writableParticles[index] = UpdateSmoke(index, burstElapsed);
		return;
	}

	if (effect == EXPLOSION_EFFECT)
	{
		writableParticles[index] = UpdateExplosion(index, burstElapsed);
		return;
	}

	if (effect == DEBRIS_EFFECT)
	{
		writableParticles[index] = UpdateDebris(index, burstElapsed);
		return;
	}

	if (initialize != 0u)
	{
		writableParticles[index] = SpawnParticle(index, true);
		return;
	}

	ParticleState particle = writableParticles[index];
	float         elapsed = deltaTime;
	const float   remaining = particle.velocityLifetime.w - particle.positionAge.w;
	if (elapsed >= remaining)
	{
		elapsed -= remaining;
		particle = SpawnParticle(index, false);
	}

	AdvanceParticle(particle, elapsed);
	writableParticles[index] = particle;
}
