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
};

TextureCube<float4> skyboxTexture : register(t0);
SamplerState        linearClamp : register(s1);

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간으로 변환된 전체 화면 삼각형 정점 위치.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 큐브맵을 샘플링할 월드 공간 시선 방향.
	 */
	float3 direction : TEXCOORD0;
};

/**
 * @brief 전체 화면 삼각형 정점을 생성하고 픽셀별 큐브맵 샘플링 방향을 계산합니다.
 * @param[in] vertexID 전체 화면 삼각형을 이루는 정점 인덱스
 * @return 다음 셰이더 단계로 전달할 정점 출력
 */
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
	output.direction = mul(viewDirection, transpose((float3x3)view));
	return output;
}

/**
 * @brief 시선 방향에 대응하는 큐브맵 색상을 샘플링해 스카이박스 색상을 곱합니다.
 * @param[in] input 정점 셰이더에서 보간된 시선 방향 입력
 * @return 렌더 타깃에 출력할 최종 하늘 색상
 */
float4 PSMain(VSOutput input)
	: SV_TARGET
{
	return float4(skyboxTexture.Sample(linearClamp, input.direction).rgb, 1.0f) * color;
}
