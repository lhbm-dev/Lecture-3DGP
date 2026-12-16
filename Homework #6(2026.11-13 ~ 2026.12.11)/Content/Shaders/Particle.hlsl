/**
 * @file
 * @brief 파티클의 위치와 수명을 갱신하고 카메라를 향하는 사각형 인스턴스를 그립니다.
 */

#pragma compute CSMain
#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth LessEqual
// @depthWrite Off
// @blend Alpha

#pragma pack_matrix(row_major)

#include "ParticleState.hlsli"

cbuffer SimulationConstants : register(b0, space1)
{
	float deltaTime;
	uint particleCount;
	uint initialize;
	float burstElapsed;
};

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
};

cbuffer ObjectConstants : register(b1)
{
	float4x4 world;
};

RWStructuredBuffer<ParticleState> writableParticles : register(u0);
StructuredBuffer<ParticleState> particles : register(t0, space1);

static const float3 GRAVITY = float3(0.0f, -4.5f, 0.0f);

uint Hash(uint value)
{
	value ^= value >> 16;
	value *= 0x7feb352du;
	value ^= value >> 15;
	value *= 0x846ca68bu;
	return value ^ (value >> 16);
}

float Random01(uint seed)
{
	return float(Hash(seed) & 0x00ffffffu) / 16777216.0f;
}

void AdvanceParticle(inout ParticleState particle, float elapsed)
{
	particle.positionAge.xyz += (particle.velocityLifetime.xyz + 0.5f * elapsed * GRAVITY) * elapsed;
	particle.positionAge.w += elapsed;
	particle.velocityLifetime.xyz += GRAVITY * elapsed;
}

ParticleState SpawnParticle(uint index, bool stagger)
{
	const uint seed = index * 5u;
	const float angle = Random01(seed + 1u) * 6.2831853f;
	const float speed = lerp(0.35f, 2.1f, Random01(seed + 2u));
	const float rise = lerp(4.8f, 6.4f, Random01(seed + 3u));
	const float lifetime = lerp(1.15f, 1.8f, Random01(seed + 4u));

	ParticleState particle;
	particle.positionAge = float4(0.0f, 0.0f, 0.0f, 0.0f);
	particle.velocityLifetime = float4(speed * cos(angle), rise, speed * sin(angle), lifetime);
	if (stagger)
	{
		AdvanceParticle(particle, lifetime * Random01(seed + 5u));
	}

	return particle;
}

ParticleState UpdateDebris(uint index, float elapsed)
{
	const uint seed = index * 5u + 113u;
	const float angle = Random01(seed + 1u) * 6.2831853f;
	const float speed = lerp(4.0f, 16.0f, Random01(seed + 2u));
	const float rise = lerp(2.5f, 10.0f, Random01(seed + 3u));
	const float lifetime = lerp(0.55f, 1.15f, Random01(seed + 4u));
	const float3 velocity = float3(speed * cos(angle), rise, speed * sin(angle));
	const float3 gravity = float3(0.0f, -18.0f, 0.0f);

	ParticleState particle;
	particle.positionAge = float4((velocity + 0.5f * gravity * elapsed) * elapsed, elapsed);
	particle.velocityLifetime = float4(velocity + gravity * elapsed, lifetime);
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

	if (burstElapsed >= 0.0f)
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
	float elapsed = deltaTime;
	const float remaining = particle.velocityLifetime.w - particle.positionAge.w;
	if (elapsed >= remaining)
	{
		elapsed -= remaining;
		particle = SpawnParticle(index, false);
	}

	AdvanceParticle(particle, elapsed);
	writableParticles[index] = particle;
}

/**
 * @struct ParticleVertex
 * @brief 파티클의 사각형 위치와 색상 계산에 사용할 보간 데이터를 정의합니다.
 */
struct ParticleVertex
{
	/**
	 * @brief 클립 공간의 정점 위치.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 사각형 중심 기준 좌표.
	 */
	float2 corner : TEXCOORD0;

	/**
	 * @brief 전체 수명에 대한 경과 시간의 비율.
	 */
	float age : TEXCOORD1;
};

ParticleVertex VSMain(uint vertexID : SV_VertexID, uint instanceID : SV_InstanceID)
{
	static const float2 CORNERS[6] =
	{
		float2(-1.0f, -1.0f), float2(-1.0f, 1.0f), float2(1.0f, 1.0f),
		float2(-1.0f, -1.0f), float2(1.0f, 1.0f), float2(1.0f, -1.0f)
	};

	const ParticleState particle = particles[instanceID];
	const float age = saturate(particle.positionAge.w / particle.velocityLifetime.w);
	const float halfSize = lerp(0.055f, 0.12f, Random01(instanceID + 1u)) * lerp(1.0f, 0.4f, age);
	const float4 centerWorld = mul(float4(particle.positionAge.xyz, 1.0f), world);

	float4 vertexView = mul(centerWorld, view);
	vertexView.xy += CORNERS[vertexID] * halfSize;

	ParticleVertex output;
	output.position = mul(vertexView, projection);
	output.corner = CORNERS[vertexID];
	output.age = age;
	return output;
}

float4 PSMain(ParticleVertex input) : SV_TARGET
{
	const float radial = saturate(1.0f - dot(input.corner, input.corner));
	const float alpha = radial * radial * (1.0f - input.age);
	const float3 color = lerp(float3(1.0f, 0.88f, 0.32f), float3(1.0f, 0.28f, 0.04f), input.age);
	return float4(color, alpha);
}
