/**
 * @file
 * @brief 모델 정점을 변환하고 장면 조명을 반영한 색상을 계산합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

#include "LitInput.hlsli"

cbuffer MaterialConstants : register(b2)
{
	float4 baseColor;
	float4 emissiveColor;
	float  metallic;
	float  roughness;
	uint   textureMask;
	float  materialPadding;
	float4 specularColor;
};

Texture2D<float4> baseColorTexture : register(t0);
Texture2D<float4> normalTexture : register(t1);
Texture2D<float4> metallicTexture : register(t2);
Texture2D<float4> roughnessTexture : register(t3);
Texture2D<float4> occlusionTexture : register(t4);
Texture2D<float4> emissiveTexture : register(t5);
Texture2D<float4> specularTexture : register(t6);
Texture2D<float4> maskTexture : register(t7);

// TerrainDecalResources 및 TerrainDecalRenderer의 타일 레이아웃과 일치합니다.
static const uint  DECAL_TILES_PER_AXIS = 48u;
static const uint  DECAL_TILES_PER_GROUP = 32u;
static const float DECAL_TILE_SIZE = 128.0f;
static const float DECAL_TILE_GUTTER = 1.0f;
static const uint  DECAL_GROUP_COUNT =
	(DECAL_TILES_PER_AXIS * DECAL_TILES_PER_AXIS + DECAL_TILES_PER_GROUP - 1u) / DECAL_TILES_PER_GROUP;

StructuredBuffer<uint> terrainDecalLookup : register(t9);
Texture2DArray<float4>  terrainDecalGroups[DECAL_GROUP_COUNT] : register(t10);

SamplerState materialSampler : register(s0);
SamplerState decalSampler : register(s2);

static const uint BASE_COLOR_SLOT = 0u;
static const uint NORMAL_SLOT = 1u;
static const uint METALLIC_SLOT = 2u;
static const uint ROUGHNESS_SLOT = 3u;
static const uint OCCLUSION_SLOT = 4u;
static const uint EMISSIVE_SLOT = 5u;
static const uint SPECULAR_SLOT = 6u;
static const uint MASK_SLOT = 7u;
static const uint TERRAIN_DECAL_SLOT = 8u;

VSOutput VSMain(VSInput input)
{
	return BuildRasterVertex(input);
}

bool HasTexture(uint slot)
{
	return (textureMask & (1u << slot)) != 0u;
}

float3 GetSurfaceNormal(VSOutput input, float2 sampleUV)
{
	float3 normal = normalize(input.normal);
	if (!HasTexture(NORMAL_SLOT))
	{
		return normal;
	}

	float3 tangentNormal = normalTexture.Sample(materialSampler, sampleUV).xyz * 2.0f - 1.0f;
	float3 positionDx = ddx(input.viewPosition);
	float3 positionDy = ddy(input.viewPosition);

	float2 sourceUV = float2(input.uv0.x, 1.0f - input.uv0.y);
	float2 uvDx = ddx(sourceUV);
	float2 uvDy = ddy(sourceUV);
	float  determinant = uvDx.x * uvDy.y - uvDx.y * uvDy.x;
	if (abs(determinant) <= 1e-10f)
	{
		return normal;
	}

	float  orientation = sign(determinant);
	float3 tangent = (positionDx * uvDy.y - positionDy * uvDx.y) * orientation;
	float3 referenceBitangent = (positionDy * uvDx.x - positionDx * uvDy.x) * orientation;
	tangent -= normal * dot(normal, tangent);
	float tangentLengthSquared = dot(tangent, tangent);
	if (tangentLengthSquared <= 1e-20f)
	{
		return normal;
	}

	tangent *= rsqrt(tangentLengthSquared);
	float3 bitangent = cross(normal, tangent);
	if (dot(bitangent, referenceBitangent) < 0.0f)
	{
		bitangent = -bitangent;
	}

	return normalize(tangent * tangentNormal.x + bitangent * tangentNormal.y + normal * tangentNormal.z);
}

float3 EvaluateDirectLight(
	float3 normal,
	float3 viewDirection,
	float3 toLight,
	float3 diffuse,
	float3 reflectance,
	float shininess,
	float3 radiance)
{
	float3 halfDirection = viewDirection + toLight;
	halfDirection *= rsqrt(max(dot(halfDirection, halfDirection), 1e-6f));

	float nDotL = saturate(dot(normal, toLight));
	float nDotH = saturate(dot(normal, halfDirection));
	float3 specular = reflectance * pow(nDotH, shininess);
	return (diffuse + specular) * (nDotL * radiance);
}

float3 EvaluateDirectionalLight(
	LightConstants light,
	float3 toLight,
	float3 normal,
	float3 viewDirection,
	float3 diffuse,
	float3 reflectance,
	float shininess)
{
	return EvaluateDirectLight(
		normal,
		viewDirection,
		toLight,
		diffuse,
		reflectance,
		shininess,
		light.color.rgb * light.intensity);
}

float3 EvaluatePointLight(
	LightConstants light,
	float3 viewPosition,
	float3 normal,
	float3 viewDirection,
	float3 diffuse,
	float3 reflectance,
	float shininess)
{
	float3 offset = light.position - viewPosition;
	float distanceToLight = length(offset);
	if (distanceToLight <= 0.0f || distanceToLight >= light.range)
	{
		return 0.0f;
	}

	float falloff = 1.0f - distanceToLight / light.range;
	float attenuation = falloff * falloff;
	return EvaluateDirectLight(
		normal,
		viewDirection,
		offset / distanceToLight,
		diffuse,
		reflectance,
		shininess,
		(light.color.rgb * light.intensity) * attenuation);
}

float4 PSMain(VSOutput input)
	: SV_TARGET
{
	float2 sampleUV = input.uv0;
	sampleUV.x += textureScrollOffset * step(0.999f, input.textureScrollMask);
	float4 surfaceColor = baseColor;
	if (HasTexture(BASE_COLOR_SLOT))
	{
		surfaceColor *= baseColorTexture.Sample(materialSampler, sampleUV);
	}

	float metalness = saturate(metallic);
	float surfaceRoughness = saturate(roughness);
	float ambientOcclusion = 1.0f;
	if (HasTexture(MASK_SLOT))
	{
		float4 mask = maskTexture.Sample(materialSampler, sampleUV);
		metalness = mask.r;
		ambientOcclusion = mask.g;
		surfaceRoughness = 1.0f - mask.a;
	}
	if (HasTexture(METALLIC_SLOT))
	{
		float4 metallicGloss = metallicTexture.Sample(materialSampler, sampleUV);
		metalness = metallicGloss.r;
		surfaceRoughness = 1.0f - metallicGloss.a;
	}
	if (HasTexture(ROUGHNESS_SLOT))
	{
		surfaceRoughness = roughnessTexture.Sample(materialSampler, sampleUV).r;
	}
	if (HasTexture(OCCLUSION_SLOT))
	{
		ambientOcclusion = occlusionTexture.Sample(materialSampler, sampleUV).r;
	}

	float3 dielectricSpecular = specularColor.rgb * 0.04f;
	if (HasTexture(SPECULAR_SLOT))
	{
		dielectricSpecular = specularColor.rgb * specularTexture.Sample(materialSampler, sampleUV).rgb;
	}

	float3 emissive = emissiveColor.rgb;
	if (HasTexture(EMISSIVE_SLOT))
	{
		emissive *= emissiveTexture.Sample(materialSampler, sampleUV).rgb;
	}

	float3 normal = GetSurfaceNormal(input, sampleUV);
	float3 viewDirection = projection._44 == 1.0f ? float3(0.0f, 0.0f, -1.0f) : normalize(-input.viewPosition);
	float smoothness = 1.0f - surfaceRoughness;
	float shininess = lerp(4.0f, 128.0f, smoothness * smoothness);

	float3 diffuse = surfaceColor.rgb * (1.0f - metalness);
	float3 reflectance = lerp(dielectricSpecular, surfaceColor.rgb, metalness);
	LightConstants mainLight = lights[0];
	float3 ambient = surfaceColor.rgb * (mainLight.ambientColor.rgb * ambientOcclusion);
	float3 directLight = EvaluateDirectionalLight(
		mainLight,
		input.lightDirection,
		normal,
		viewDirection,
		diffuse,
		reflectance,
		shininess);
	directLight *= GetDirectionalShadowVisibility(input.shadowPosition);

	for (uint index = 1u; index < lightCount; ++index)
	{
		directLight += EvaluatePointLight(
			lights[index],
			input.viewPosition,
			normal,
			viewDirection,
			diffuse,
			reflectance,
			shininess);
	}

	float3 litColor = ambient + directLight + emissive;
	if (HasTexture(TERRAIN_DECAL_SLOT))
	{
		const float2 terrainSize = (terrainGrid.xy - 1.0f) * terrainGrid.z;
		const float2 terrainUV = saturate(input.localXZ / terrainSize + 0.5f);
		const float2 texel = terrainUV * (DECAL_TILES_PER_AXIS * DECAL_TILE_SIZE);
		const uint2  tile = min(uint2(texel / DECAL_TILE_SIZE), DECAL_TILES_PER_AXIS - 1u);
		const uint   entry = terrainDecalLookup[tile.y * DECAL_TILES_PER_AXIS + tile.x];
		if (entry != 0u)
		{
			const uint   index = entry - 1u;
			const uint   group = index / DECAL_TILES_PER_GROUP;
			const uint   layer = index % DECAL_TILES_PER_GROUP;
			const float2 tileUV = (texel - float2(tile) * DECAL_TILE_SIZE + DECAL_TILE_GUTTER) /
								  (DECAL_TILE_SIZE + 2.0f * DECAL_TILE_GUTTER);
			const float4 decal = terrainDecalGroups[NonUniformResourceIndex(group)].SampleLevel(
				decalSampler, float3(tileUV, layer), 0.0f);
			litColor = decal.rgb + litColor * (1.0f - decal.a);
		}
	}
	return float4(litColor, surfaceColor.a);
}
