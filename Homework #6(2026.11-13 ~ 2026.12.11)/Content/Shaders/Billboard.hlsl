/**
 * @file
 * @brief 카메라를 향하는 빌보드와 해당 텍스처를 렌더링합니다.
 */

#pragma vertex VSMain
#pragma geometry GSMain
#pragma pixel PSMain

// @cull None
// @depth LessEqual
// @depthWrite Off
// @blend Alpha
// @topology PointList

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
	 * @brief 월드 공간에서의 빌보드 중심 위치.
	 */
	float3 centerWorld : POSITION;
};

/**
 * @struct GSOutput
 * @brief 빌보드 지오메트리 셰이더가 픽셀 단계로 전달하는 정점 데이터를 정의합니다.
 */
struct GSOutput
{
	/**
	 * @brief 클립 공간의 정점 위치.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 텍스처 샘플링 좌표.
	 */
	float2 uv : TEXCOORD0;

	/**
	 * @brief 빌보드에 곱할 정점 색상.
	 */
	float4 color : COLOR0;
};

VSOutput VSMain()
{
	VSOutput output;
	output.centerWorld = world[3].xyz;
	return output;
}

[maxvertexcount(4)] void GSMain(point VSOutput input[1], inout TriangleStream<GSOutput> outputStream)
{
	const uint validColumns = max(1u, columns);
	const uint validRows = max(1u, rows);

	const uint col = frameIndex % validColumns;
	const uint row = frameIndex / validColumns;

	const float2 frameSize = float2(1.0f / float(validColumns), 1.0f / float(validRows));
	const float2 frameOrigin = float2(col, row) * frameSize;

	const float4 viewCenter = mul(float4(input[0].centerWorld, 1.0f), view);

	[unroll] for (uint cornerIndex = 0u; cornerIndex < 4u; ++cornerIndex)
	{
		const float2 quadUV = float2(cornerIndex & 1u, cornerIndex >> 1u);
		const float2 localOffset = float2(quadUV.x - 0.5f, 0.5f - quadUV.y) * billboardSize;

		float4 viewPosition = viewCenter;
		viewPosition.xy += localOffset;

		GSOutput output;
		output.position = mul(viewPosition, projection);
		output.uv = frameOrigin + quadUV * frameSize;
		output.color = billboardColor;
		outputStream.Append(output);
	}

	outputStream.RestartStrip();
}

float4 PSMain(GSOutput input)
	: SV_TARGET
{
	float4 texColor = billboardTexture.Sample(linearClamp, input.uv);
	float4 finalColor = texColor * input.color;
	clip(finalColor.a - 0.01f);

	return finalColor;
}
