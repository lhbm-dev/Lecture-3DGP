/**
 * @file
 * @brief 카메라를 둘러싼 배경을 큐브맵에서 샘플링합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @blend Alpha
// @depth LessEqual
// @depthWrite Off

#pragma pack_matrix(row_major)

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
};

cbuffer SkyboxConstants : register(b2)
{
	float4 color;
	float4 worldToSkyRotation;
};

TextureCube<float4> skyboxTexture : register(t0);
SamplerState        pointClamp : register(s2);

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간의 전체 화면 삼각형 정점 위치.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 큐브맵 샘플링에 사용할 월드 공간 시선 방향 벡터.
	 */
	float3 direction : TEXCOORD0;
};

VSOutput VSMain(uint vertexID : SV_VertexID)
{
	const float2 ndc = float2((vertexID == 1u) ? 3.0f : -1.0f, (vertexID == 2u) ? -3.0f : 1.0f);
	float3       viewDirection = float3(0.0f, 0.0f, 1.0f);
	if (projection[2][3] != 0.0f)
	{
		viewDirection.xy = ndc / float2(projection[0][0], projection[1][1]);
	}

	VSOutput output;
	output.position = float4(ndc, 1.0f, 1.0f);
	const float3 worldDirection = mul(viewDirection, transpose((float3x3)view));
	const float3 twiceCross = 2.0f * cross(worldToSkyRotation.xyz, worldDirection);
	output.direction = worldDirection + worldToSkyRotation.w * twiceCross + cross(worldToSkyRotation.xyz, twiceCross);
	return output;
}

float4 PSMain(VSOutput input)
	: SV_TARGET
{
	return skyboxTexture.Sample(pointClamp, input.direction) * color;
}
