/**
 * @file
 * @brief 카메라를 향하는 무텍스처 원형 파티클 인스턴스를 가산 블렌딩으로 그립니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth LessEqual
// @depthWrite Off
// @blend Additive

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
	const float2        corner = GetParticleBillboardCorner(vertexID);
	const ParticleState particle = particles[instanceID];
	const float         age = saturate(particle.positionAge.w / particle.velocityLifetime.w);
	const float         halfSize = lerp(sizeRange.x, sizeRange.y, RandomParticle01(instanceID + 1u)) * lerp(1.0f, endScale, age);
	const float4        centerWorld = mul(float4(particle.positionAge.xyz, 1.0f), world);

	float4 vertexView = mul(centerWorld, view);
	vertexView.xy += corner * halfSize;

	ParticleVertex output;
	output.position = mul(vertexView, projection);
	output.corner = corner;
	output.age = age;
	return output;
}

float4 PSMain(ParticleVertex input) : SV_TARGET
{
	const float  radial = saturate(1.0f - dot(input.corner, input.corner));
	const float4 color = lerp(particleStartColor, particleEndColor, input.age);
	const float  alpha = radial * radial * (1.0f - GetParticleFadeProgress(input.age)) * saturate(color.a);
	return float4(color.rgb, alpha);
}
