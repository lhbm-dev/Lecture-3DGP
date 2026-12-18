/**
 * @file
 * @brief 카메라를 향하는 스프라이트 시트 파티클 인스턴스를 그립니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth LessEqual
// @depthWrite Off
// @blend Alpha

#pragma pack_matrix(row_major)

#include "ParticlesCommon.hlsli"

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
};

cbuffer ObjectConstants : register(b1)
{
	float4x4 world;
};

StructuredBuffer<ParticleState> particles : register(t0, space1);
Texture2D<float4>               spriteTexture : register(t0);
SamplerState                    pointClamp : register(s2);

struct SpriteParticleVertex
{
	float4                position : SV_POSITION;
	float2                corner : TEXCOORD0;
	nointerpolation float animationProgress : TEXCOORD1;
	float4                tint : TEXCOORD2;
};

SpriteParticleVertex VSMain(uint vertexID : SV_VertexID, uint instanceID : SV_InstanceID)
{
	const ParticleState particle = particles[instanceID];
	const float         age = particle.positionAge.w;
	const float         progress = saturate(age / particle.velocityLifetime.w);
	const float2        corner = GetParticleBillboardCorner(vertexID);
	const float         scale = (instanceID == 0u && primaryScale != 1.0f)
		? primaryScale
		: lerp(instanceScaleRange.x, instanceScaleRange.y, frac(float(instanceID) * 0.61803f));
	const float         growth = explosionGrowthEnd > 0.0f ? smoothstep(0.0f, explosionGrowthEnd, progress) : progress;
	const float         halfSize = scale * lerp(sizeRange.x, sizeRange.y, growth);

	const float4 centerWorld = float4(world[3].xyz + particle.positionAge.xyz, 1.0f);
	float4       vertexView = mul(centerWorld, view);
	vertexView.xy += corner * halfSize;

	SpriteParticleVertex output;
	output.position = mul(vertexView, projection);
	output.corner = corner;
	output.animationProgress = lerp(progress, progress * progress, saturate(smokeFrameEase));
	output.tint = lerp(particleStartColor, particleEndColor, progress);
	output.tint.a = saturate(output.tint.a) * step(0.0f, age)
		* (1.0f - smoothstep(0.0f, 1.0f, GetParticleFadeProgress(progress)));
	return output;
}

float4 PSMain(SpriteParticleVertex input) : SV_TARGET
{
	uint textureWidth = 0u;
	uint textureHeight = 0u;
	spriteTexture.GetDimensions(textureWidth, textureHeight);
	const float  tilePixels = max(1.0f, float(textureWidth) / 8.0f);
	const float2 uv = GetParticleSpriteUV(input.corner, input.animationProgress, tilePixels);
	const float4 sprite = spriteTexture.Sample(pointClamp, uv);
	return sprite * input.tint;
}
