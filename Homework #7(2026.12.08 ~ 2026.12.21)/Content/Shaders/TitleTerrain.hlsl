/**
 * @file
 * @brief 타이틀 장면이 전환되는 동안 전체 지면의 색상 텍스처를 교차 블렌딩합니다.
 */

#pragma pixel PSMain

#include "LitInput.hlsli"

cbuffer MaterialConstants : register(b2)
{
	// 타이틀 월드에서 기본 색상의 알파를 지면 전환 진행도로 사용합니다.
	float4 baseColor;
};

Texture2D<float4> rockyGroundTexture : register(t0);
Texture2D<float4> grasslandTexture : register(t7);
SamplerState materialSampler : register(s0);

float4 PSMain(VSOutput input)
	: SV_TARGET
{
	const float grassWeight = saturate(baseColor.a);
	const float3 rock = rockyGroundTexture.Sample(materialSampler, input.uv0).rgb;
	const float3 grass = grasslandTexture.Sample(materialSampler, input.uv0).rgb;
	const float3 albedo = lerp(rock, grass, grassWeight);

	const LightConstants mainLight = lights[0];
	const float diffuse = saturate(dot(normalize(input.normal), input.lightDirection));
	const float visibility = GetDirectionalShadowVisibility(input.shadowPosition);
	const float3 lighting = mainLight.ambientColor.rgb + mainLight.color.rgb * mainLight.intensity * diffuse * visibility;
	return float4(albedo * lighting, 1.0f);
}
