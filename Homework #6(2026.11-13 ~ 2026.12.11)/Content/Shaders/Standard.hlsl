/**
 * @file
 * @brief 모델 정점을 변환하고 장면 조명을 반영한 색상을 계산합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

#pragma pack_matrix(row_major)

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
	float3   lightDirection;
	float    lightIntensity;
	float4   lightColor;
	float4   ambientLightColor;
};

cbuffer ObjectConstants : register(b1)
{
	float4x4 world;
	float4   textureScrollBands;
	float    textureScrollOffset;
};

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

SamplerState materialSampler : register(s0);

static const uint BASE_COLOR_SLOT = 0u;
static const uint NORMAL_SLOT = 1u;
static const uint METALLIC_SLOT = 2u;
static const uint ROUGHNESS_SLOT = 3u;
static const uint OCCLUSION_SLOT = 4u;
static const uint EMISSIVE_SLOT = 5u;
static const uint SPECULAR_SLOT = 6u;
static const uint MASK_SLOT = 7u;

/**
 * @struct VSInput
 * @brief 정점 셰이더가 읽는 정점 속성을 정의합니다.
 */
struct VSInput
{
	/**
	 * @brief 로컬 공간의 메시 정점 위치.
	 */
	float3 position : POSITION;

	/**
	 * @brief 로컬 공간의 표면 법선 벡터.
	 */
	float3 normal : NORMAL;

	/**
	 * @brief 첫 번째 채널의 텍스처 UV 좌표.
	 */
	float2 uv0 : TEXCOORD0;
};

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간의 변환된 정점 위치.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 뷰 공간의 표면 법선 벡터.
	 */
	float3 normal : NORMAL;

	/**
	 * @brief 첫 번째 채널의 텍스처 UV 좌표.
	 */
	float2 uv0 : TEXCOORD0;

	/**
	 * @brief 뷰 공간의 정점 위치.
	 */
	float3 viewPosition : TEXCOORD1;

	/**
	 * @brief 뷰 공간에서 광원을 향하는 정규화된 방향 벡터.
	 */
	nointerpolation float3 lightDirection : TEXCOORD2;

	/**
	 * @brief 정점이 스크롤할 UV 띠에 포함되는지 나타내는 값.
	 */
	float textureScrollMask : TEXCOORD3;
};

VSOutput VSMain(VSInput input)
{
	VSOutput output;
	float4   position = mul(float4(input.position, 1.0f), world);
	position = mul(position, view);
	output.position = mul(position, projection);
	float3 worldNormal = mul(float4(input.normal, 0.0f), world).xyz;
	output.normal = mul(float4(worldNormal, 0.0f), view).xyz;
	output.uv0 = input.uv0;
	float sourceV = 1.0f - input.uv0.y;
	bool inFirstBand = sourceV >= textureScrollBands.x && sourceV <= textureScrollBands.y;
	bool inSecondBand = sourceV >= textureScrollBands.z && sourceV <= textureScrollBands.w;
	output.textureScrollMask = inFirstBand || inSecondBand ? 1.0f : 0.0f;

	output.viewPosition = position.xyz;
	output.lightDirection = normalize(mul(float4(-lightDirection, 0.0f), view).xyz);
	return output;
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
	float3 halfDirection = viewDirection + input.lightDirection;
	halfDirection *= rsqrt(max(dot(halfDirection, halfDirection), 1e-6f));

	float nDotL = saturate(dot(normal, input.lightDirection));
	float nDotH = saturate(dot(normal, halfDirection));
	float smoothness = 1.0f - surfaceRoughness;
	float shininess = lerp(4.0f, 128.0f, smoothness * smoothness);

	float3 diffuse = surfaceColor.rgb * (1.0f - metalness);
	float3 reflectance = lerp(dielectricSpecular, surfaceColor.rgb, metalness);
	float3 specular = reflectance * pow(nDotH, shininess);
	float3 ambient = surfaceColor.rgb * (ambientLightColor.rgb * ambientOcclusion);
	float3 directLight = (diffuse + specular) * (nDotL * lightColor.rgb * lightIntensity);
	float3 litColor = ambient + directLight + emissive;
	return float4(litColor, surfaceColor.a);
}
