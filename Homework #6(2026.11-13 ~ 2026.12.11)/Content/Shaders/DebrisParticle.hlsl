/**
 * @file
 * @brief 움직이는 파편 상태를 읽어 메시 인스턴스를 그립니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

#pragma pack_matrix(row_major)

#include "ParticleState.hlsli"

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
};

cbuffer ObjectConstants : register(b1)
{
	float4x4 world;
};

cbuffer DebrisConstants : register(b2)
{
	float3 meshCenter;
	float inverseRadius;
};

StructuredBuffer<ParticleState> particles : register(t0, space1);
Texture2D<float4> debrisBaseColor : register(t0);
Texture2D<float4> debrisRoughness : register(t1);
SamplerState linearWrap : register(s0);

struct DebrisVertex
{
	float4 position : SV_POSITION;
	float2 uv : TEXCOORD0;
	float3 viewNormal : NORMAL;
	float remaining : TEXCOORD1;
};

float3 RotateDebris(float3 value, float spin)
{
	float sine;
	float cosine;
	sincos(spin, sine, cosine);
	value.xz = float2(cosine * value.x - sine * value.z, sine * value.x + cosine * value.z);
	sincos(spin * 0.71f, sine, cosine);
	value.yz = float2(cosine * value.y - sine * value.z, sine * value.y + cosine * value.z);
	return value;
}

DebrisVertex VSMain(float3 position : POSITION, float3 normal : NORMAL, float2 uv : TEXCOORD0, uint instance : SV_InstanceID)
{
	const ParticleState particle = particles[instance];
	const float age = particle.positionAge.w;
	const float remaining = particle.velocityLifetime.w - age;
	const float spin = float(instance) * 2.39996f + age * (5.0f + float(instance % 7u));
	const float radius = lerp(0.12f, 0.57f, frac(float(instance) * 0.61803f));
	const float size = radius * saturate(remaining / 0.22f);
	const float3 local = (position - meshCenter) * (inverseRadius * size);
	const float4 worldPosition = mul(float4(RotateDebris(local, spin) + particle.positionAge.xyz, 1.0f), world);

	DebrisVertex output;
	output.position = mul(mul(worldPosition, view), projection);
	output.uv = uv;
	const float4 normalWorld = mul(float4(RotateDebris(normal, spin), 0.0f), world);
	output.viewNormal = mul(normalWorld, view).xyz;
	output.remaining = remaining;
	return output;
}

float4 PSMain(DebrisVertex input) : SV_TARGET
{
	clip(input.remaining);
	const float3 baseColor = debrisBaseColor.Sample(linearWrap, input.uv).rgb;
	const float roughness = debrisRoughness.Sample(linearWrap, input.uv).r;
	const float3 normal = input.viewNormal * rsqrt(max(dot(input.viewNormal, input.viewNormal), 1.0e-4f));
	const float3 lightDirection = normalize(float3(0.36f, 0.8f, -0.48f));
	const float3 halfDirection = normalize(lightDirection + float3(0.0f, 0.0f, -1.0f));
	const float diffuse = saturate(dot(normal, lightDirection));
	const float specular = diffuse * pow(saturate(dot(normal, halfDirection)), lerp(32.0f, 4.0f, roughness))
		* lerp(0.18f, 0.025f, roughness);

	// 회전하는 파편의 그늘에서도 기본색 텍스처의 무늬가 보이도록 밝기를 유지합니다.
	return float4(saturate(baseColor * (0.95f + 0.45f * diffuse) + specular), 1.0f);
}
