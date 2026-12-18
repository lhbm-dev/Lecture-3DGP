/**
 * @file
 * @brief 파티클 상태와 인스턴스 렌더링 상수를 선언합니다.
 */

/**
 * @struct ParticleState
 * @brief 컴퓨트와 정점 단계에서 공유하는 파티클 상태를 정의합니다.
 */
struct ParticleState
{
	/**
	 * @brief 방출기 기준 위치와 생성 후 경과 시간.
	 */
	float4 positionAge;

	/**
	 * @brief 현재 속도와 전체 수명.
	 */
	float4 velocityLifetime;
};

cbuffer ParticleRenderConstants : register(b2)
{
	float3 meshCenter;
	float inverseRadius;
	float2 sizeRange;
	float2 instanceScaleRange;
	float endScale;
	float primaryScale;
	float2 particleRenderPadding;
	float4 particleStartColor;
	float4 particleEndColor;
	float fadeStart;
	float fadeEnd;
	float shrinkDuration;
	float particleAppearancePadding;
	float smokeFrameEase;
	float explosionGrowthEnd;
	float debrisBaseSpinSpeed;
	float debrisSpinSpeedStep;
	uint debrisSpinVariants;
	float debrisSpinPhaseStep;
	float debrisSecondarySpinScale;
	float debrisAmbientLight;
	float debrisDiffuseLight;
	float debrisSmoothShininess;
	float debrisRoughShininess;
	float debrisSmoothSpecular;
	float debrisRoughSpecular;
	float3 debrisLightDirection;
};

float GetParticleFadeProgress(float progress)
{
	if (fadeEnd <= fadeStart)
	{
		return step(fadeStart, progress);
	}

	return saturate((progress - fadeStart) / (fadeEnd - fadeStart));
}

float2 GetParticleBillboardCorner(uint vertexID)
{
	static const float2 CORNERS[6] =
	{
		float2(-1.0f, -1.0f), float2(-1.0f, 1.0f), float2(1.0f, 1.0f),
		float2(-1.0f, -1.0f), float2(1.0f, 1.0f), float2(1.0f, -1.0f)
	};
	return CORNERS[vertexID];
}

float2 GetParticleSpriteUV(float2 corner, float progress, float tilePixels)
{
	static const uint COLUMNS = 8u;
	static const uint FRAME_COUNT = COLUMNS * COLUMNS;

	const uint frame = min(uint(progress * float(FRAME_COUNT)), FRAME_COUNT - 1u);
	const float2 tile = float2(frame % COLUMNS, frame / COLUMNS);
	const float2 uv = corner * float2(0.5f, -0.5f) + 0.5f;
	const float inset = 0.5f / tilePixels;
	return (tile + lerp(inset, 1.0f - inset, uv)) / float(COLUMNS);
}

uint HashParticleSeed(uint value)
{
	value ^= value >> 16;
	value *= 0x7feb352du;
	value ^= value >> 15;
	value *= 0x846ca68bu;
	return value ^ (value >> 16);
}

float RandomParticle01(uint seed)
{
	return float(HashParticleSeed(seed) & 0x00ffffffu) / 16777216.0f;
}
