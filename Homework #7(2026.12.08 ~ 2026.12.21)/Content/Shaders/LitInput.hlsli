/**
 * @file
 * @brief 표준 표면의 정점 입출력과 화면 좌표 변환을 정의합니다.
 */

#pragma pack_matrix(row_major)

// LightConstants::MAX_LIGHT_COUNT와 같은 배열 길이를 사용하며 첫 슬롯은 주 방향광입니다.
static const uint MAX_LIGHT_COUNT = 17u;

/**
 * @struct LightConstants
 * @brief 광원 하나의 공통 셰이더 상수를 정의합니다.
 */
struct LightConstants
{
	/**
	 * @brief 뷰 공간으로 변환된 광원의 위치.
	 */
	float3 position;

	/**
	 * @brief 점광원의 유효 범위.
	 */
	float range;

	/**
	 * @brief 빛이 진행하는 월드 방향.
	 */
	float3 direction;

	/**
	 * @brief 광원 색상에 곱하는 밝기 배율.
	 */
	float intensity;

	/**
	 * @brief 밝기 배율을 적용하기 전의 광원 색상.
	 */
	float4 color;

	/**
	 * @brief 주 방향광과 함께 적용할 주변광 색상.
	 */
	float4 ambientColor;
};

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
};

cbuffer LightBuffer : register(b4)
{
	LightConstants lights[MAX_LIGHT_COUNT];
	uint lightCount;
	uint directionalShadowEnabled;
	float4x4 shadowViewProjection;
};

Texture2D<float> directionalShadowMap : register(t0, space2);

cbuffer ObjectConstants : register(b1)
{
	float4x4 world;
	float4   textureScrollBands;
	float    textureScrollOffset;
	float    tessellationFrustumScale;
	float4   terrainGrid;
};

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

	/**
	 * @brief 머티리얼의 반복 UV와 독립적인 지형 로컬 수평 좌표.
	 */
	float2 localXZ : TEXCOORD4;

	/**
	 * @brief 광원 클립 공간의 정점 위치.
	 */
	float4 shadowPosition : TEXCOORD5;
};

float GetTextureScrollMask(float2 uv)
{
	float sourceV = 1.0f - uv.y;
	bool inFirstBand = sourceV >= textureScrollBands.x && sourceV <= textureScrollBands.y;
	bool inSecondBand = sourceV >= textureScrollBands.z && sourceV <= textureScrollBands.w;
	return inFirstBand || inSecondBand ? 1.0f : 0.0f;
}

VSOutput BuildRasterVertex(VSInput input)
{
	VSOutput output;
	float4 worldPosition = mul(float4(input.position, 1.0f), world);
	float4 position = mul(worldPosition, view);
	output.shadowPosition = mul(worldPosition, shadowViewProjection);
	output.position = mul(position, projection);
	float3 worldNormal = mul(float4(input.normal, 0.0f), world).xyz;
	output.normal = mul(float4(worldNormal, 0.0f), view).xyz;
	output.uv0 = input.uv0;
	output.localXZ = input.position.xz;
	output.textureScrollMask = GetTextureScrollMask(input.uv0);

	output.viewPosition = position.xyz;
	output.lightDirection = normalize(mul(float4(-lights[0].direction, 0.0f), view).xyz);
	return output;
}

/**
 * @brief 지형 픽셀에 도달하는 주 방향광의 비율을 반환합니다.
 * @param[in] shadowPosition 광원 클립 공간에서 보간한 지형 위치
 * @return 깊이 비교를 통과한 표본의 비율
 */
float GetDirectionalShadowVisibility(float4 shadowPosition)
{
	if (directionalShadowEnabled == 0u || terrainGrid.z <= 0.0f)
	{
		return 1.0f;
	}

	const float3 ndc = shadowPosition.xyz / shadowPosition.w;
	const float2 uv = ndc.xy * float2(0.5f, -0.5f) + 0.5f;
	if (any(uv < 0.0f) || any(uv > 1.0f) || ndc.z < 0.0f || ndc.z > 1.0f)
	{
		return 1.0f;
	}

	uint width, height;
	directionalShadowMap.GetDimensions(width, height);
	const int2 lastTexel = int2(width, height) - 1;
	const int2 center = min(int2(uv * float2(width, height)), lastTexel);
	float visible = 0.0f;

	[unroll]
	for (int y = -1; y <= 1; ++y)
	{
		[unroll]
		for (int x = -1; x <= 1; ++x)
		{
			const int2 texel = clamp(center + int2(x, y), int2(0, 0), lastTexel);
			const float depth = directionalShadowMap.Load(int3(texel, 0));
			visible += ndc.z <= depth ? 1.0f : 0.0f;
		}
	}

	return visible / 9.0f;
}
