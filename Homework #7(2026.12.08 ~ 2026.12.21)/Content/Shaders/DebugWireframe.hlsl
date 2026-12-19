/**
 * @file
 * @brief 지형 충돌 기하를 디버그 화면에 표시합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @fill Wireframe
// @depth Off
// @depthWrite Off
// @blend Opaque
// @topology TriangleList

#pragma pack_matrix(row_major)

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
};

cbuffer ObjectConstants : register(b1)
{
	float4x4 world;
};

cbuffer DebugColorConstants : register(b2)
{
	float4 color;
};

/**
 * @struct VSInput
 * @brief 정점 셰이더가 읽는 정점 속성을 정의합니다.
 */
struct VSInput
{
	/**
	 * @brief 로컬 공간의 지형 충돌 정점 위치.
	 */
	float3 position : POSITION;
  float3 normal : NORMAL;
};

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간의 정점 위치.
	 */
	float4 position : SV_POSITION;
  float3 viewPosition : TEXCOORD0;
	float3 viewNormal : NORMAL;
};

VSOutput VSMain(VSInput input)
{
	VSOutput output;
 const float4 worldPosition = mul(float4(input.position, 1.0f), world);
	const float4 viewPosition = mul(worldPosition, view);
	output.position = mul(viewPosition, projection);
	output.viewPosition = viewPosition.xyz;
	output.viewNormal = normalize(mul(mul(float4(input.normal, 0.0f), world), view).xyz);
	return output;
}

float4 PSMain(VSOutput input)
	: SV_TARGET
{
   if (color.a < 0.75f)
	{
		const float facing = abs(dot(normalize(input.viewNormal), normalize(-input.viewPosition)));
		clip(0.32f - facing);
		return float4(color.rgb, 1.0f);
	}

	return color;
}
