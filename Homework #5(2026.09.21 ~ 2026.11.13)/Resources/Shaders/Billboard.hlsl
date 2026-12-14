/**
 * @file
 * @brief 카메라를 향하는 빌보드와 해당 텍스처를 렌더링합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth LessEqual
// @depthWrite Off
// @blend Alpha
// @topology TriangleStrip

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

cbuffer BillboardConstants : register(b2)
{
	float2 billboardSize;
	uint   frameIndex;
	uint   columns;
	uint   rows;
	float3 padding;
	float4 billboardColor;
};

Texture2D<float4> billboardTexture : register(t0);
SamplerState      linearClamp : register(s1);

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간으로 변환된 빌보드 정점 위치.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 텍스처 샘플링 좌표.
	 */
	float2 uv : TEXCOORD0;

	/**
	 * @brief 빌보드에 곱할 색상.
	 */
	float4 color : COLOR0;
};

/**
 * @brief 카메라를 마주 보도록 빌보드 사각형 정점을 생성하고 스프라이트 프레임 UV를 계산합니다.
 * @param[in] vertexID 사각형 스트립을 구성하는 정점 인덱스
 * @return 다음 셰이더 단계로 전달할 정점 출력
 */
VSOutput VSMain(uint vertexID : SV_VertexID)
{
	VSOutput output;

	const float2 quadUV = float2(vertexID & 1u, vertexID >> 1u);
	const float2 localOffset = float2(quadUV.x - 0.5f, 0.5f - quadUV.y) * billboardSize;

	const uint   validColumns = max(1u, columns);
	const uint   validRows = max(1u, rows);
	const uint   col = frameIndex % validColumns;
	const uint   row = frameIndex / validColumns;
	const float2 frameSize = float2(1.0f / float(validColumns), 1.0f / float(validRows));
	output.uv = float2(col, row) * frameSize + quadUV * frameSize;

	const float3 worldPosition = world[3].xyz;
	float4       viewPosition = mul(float4(worldPosition, 1.0f), view);
	viewPosition.xy += localOffset;

	output.position = mul(viewPosition, projection);
	output.color = billboardColor;

	return output;
}

/**
 * @brief 빌보드 텍스처를 샘플링하고 색상을 곱해 투명 임곗값 이하 픽셀을 버립니다.
 * @param[in] input 정점 셰이더에서 보간된 빌보드 픽셀 입력
 * @return 렌더 타깃에 출력할 최종 색상
 */
float4 PSMain(VSOutput input)
	: SV_TARGET
{
	float4 texColor = billboardTexture.Sample(linearClamp, input.uv);
	float4 finalColor = texColor * input.color;
	clip(finalColor.a - 0.01f);

	return finalColor;
}
