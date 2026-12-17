/**
 * @file
 * @brief 움직이는 파편 상태를 읽어 메시 인스턴스를 그립니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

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
Texture2D<float4> debrisBaseColor : register(t0);
Texture2D<float4> debrisRoughness : register(t3);
SamplerState pointWrap : register(s0);

struct DebrisVertex
{
	float4 position : SV_POSITION;
	float2 uv : TEXCOORD0;
	float3 viewNormal : NORMAL;
	float remaining : TEXCOORD1;
	float progress : TEXCOORD2;
};

float3 RotateDebris(float3 value, float spin)
{
	float sine;
	float cosine;
	sincos(spin, sine, cosine);
	value.xz = float2(cosine * value.x - sine * value.z, sine * value.x + cosine * value.z);
	sincos(spin * debrisSecondarySpinScale, sine, cosine);
	value.yz = float2(cosine * value.y - sine * value.z, sine * value.y + cosine * value.z);
	return value;
}

DebrisVertex VSMain(float3 position : POSITION, float3 normal : NORMAL, float2 uv : TEXCOORD0, uint instance : SV_InstanceID)
{
	const ParticleState particle = particles[instance];
	const float age = particle.positionAge.w;
	const float remaining = particle.velocityLifetime.w - age;
	const uint spinVariant = instance % max(debrisSpinVariants, 1u);
	const float spin = float(instance) * debrisSpinPhaseStep
		+ age * (debrisBaseSpinSpeed + float(spinVariant) * debrisSpinSpeedStep);
	const float radius = lerp(sizeRange.x, sizeRange.y, frac(float(instance) * 0.61803f));
	const float shrinkScale = shrinkDuration > 0.0f ? saturate(remaining / shrinkDuration) : 1.0f;
	const float size = radius * shrinkScale;
	const float3 local = (position - meshCenter) * (inverseRadius * size);
	const float4 worldPosition = mul(float4(RotateDebris(local, spin) + particle.positionAge.xyz, 1.0f), world);

	DebrisVertex output;
	output.position = mul(mul(worldPosition, view), projection);
	output.uv = uv;
	const float4 normalWorld = mul(float4(RotateDebris(normal, spin), 0.0f), world);
	output.viewNormal = mul(normalWorld, view).xyz;
	output.remaining = remaining;
	output.progress = saturate(age / particle.velocityLifetime.w);
	return output;
}

float4 PSMain(DebrisVertex input) : SV_TARGET
{
	clip(input.remaining);

	const float4 tint = lerp(particleStartColor, particleEndColor, input.progress);
	const float opacity = saturate(tint.a) * (1.0f - GetParticleFadeProgress(input.progress));
	if (opacity < 1.0f)
	{
		// 깊이 쓰기를 유지하면서 불투명도에 따라 일부 픽셀을 제외합니다.
		static const uint BAYER[16] = { 0u, 8u, 2u, 10u, 12u, 4u, 14u, 6u, 3u, 11u, 1u, 9u, 15u, 7u, 13u, 5u };
		const uint2 pixel = uint2(input.position.xy) % 4u;
		const float threshold = (float(BAYER[pixel.y * 4u + pixel.x]) + 0.5f) / 16.0f;
		clip(opacity - threshold);
	}

	const float3 baseColor = debrisBaseColor.Sample(pointWrap, input.uv).rgb;
	const float roughness = debrisRoughness.Sample(pointWrap, input.uv).r;
	const float3 normal = input.viewNormal * rsqrt(max(dot(input.viewNormal, input.viewNormal), 1.0e-4f));
	const float3 lightDirection = debrisLightDirection * rsqrt(max(dot(debrisLightDirection, debrisLightDirection), 1.0e-6f));
	const float3 halfVector = lightDirection + float3(0.0f, 0.0f, -1.0f);
	const float3 halfDirection = halfVector * rsqrt(max(dot(halfVector, halfVector), 1.0e-6f));
	const float diffuse = saturate(dot(normal, lightDirection));
	const float shininess = lerp(debrisSmoothShininess, debrisRoughShininess, roughness);
	const float specular = diffuse * pow(saturate(dot(normal, halfDirection)), shininess)
		* lerp(debrisSmoothSpecular, debrisRoughSpecular, roughness);

	// 회전하는 파편의 그늘에서도 기본색 텍스처의 무늬가 보이도록 밝기를 유지합니다.
	const float3 litColor = baseColor * (debrisAmbientLight + debrisDiffuseLight * diffuse) + specular;
	return float4(saturate(litColor * tint.rgb), 1.0f);
}
