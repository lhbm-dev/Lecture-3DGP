/**
 * @file
 * @brief 표준 표면의 정점 입출력과 화면 좌표 변환을 정의합니다.
 */

#pragma pack_matrix(row_major)

// LightingConstants::MAX_POINT_LIGHT_COUNT와 같은 배열 길이를 사용합니다.
static const uint MAX_POINT_LIGHT_COUNT = 16u;

/**
 * @struct PointLightConstants
 * @brief 점광원의 뷰 공간 위치, 범위 및 유효 색상을 정의합니다.
 */
struct PointLightConstants
{
	float3 position;
	float  range;
	float4 color;
};

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
};

cbuffer LightingConstants : register(b4)
{
	float3   lightDirection;
	float    lightIntensity;
	float4   lightColor;
	float4   ambientLightColor;
	PointLightConstants pointLights[MAX_POINT_LIGHT_COUNT];
	uint     pointLightCount;
};

cbuffer ObjectConstants : register(b1)
{
	float4x4 world;
	float4   textureScrollBands;
	float    textureScrollOffset;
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
	float4   position = mul(float4(input.position, 1.0f), world);
	position = mul(position, view);
	output.position = mul(position, projection);
	float3 worldNormal = mul(float4(input.normal, 0.0f), world).xyz;
	output.normal = mul(float4(worldNormal, 0.0f), view).xyz;
	output.uv0 = input.uv0;
	output.textureScrollMask = GetTextureScrollMask(input.uv0);

	output.viewPosition = position.xyz;
	output.lightDirection = normalize(mul(float4(-lightDirection, 0.0f), view).xyz);
	return output;
}
