/**
 * @file
 * @brief 비트맵 폰트의 글리프를 화면에 합성합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth Off
// @depthWrite Off
// @blend Alpha
// @topology TriangleStrip

#pragma pack_matrix(row_major)

cbuffer ObjectConstants : register(b1)
{
	float4x4 world;
};

cbuffer TextUIConstants : register(b2)
{
	float2 viewportSize;
	float2 padding;
	float4 glyphRect;
	float4 glyphUV;
	float4 textColor;
};

Texture2D<float4> imageTexture : register(t0);
SamplerState      linearClamp : register(s1);

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간으로 변환된 글리프 사각형 정점 위치.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 텍스처 샘플링 좌표.
	 */
	float2 uv : TEXCOORD0;
};

/**
 * @brief 글리프 사각형의 화면 위치와 폰트 아틀라스 UV 좌표를 계산합니다.
 * @param[in] vertexID 글리프 사각형 스트립의 정점 인덱스
 * @return 다음 셰이더 단계로 전달할 정점 출력
 */
VSOutput VSMain(uint vertexID : SV_VertexID)
{
	VSOutput     output;
	const float2 corner = float2(vertexID & 1u, vertexID >> 1u);
	output.uv = lerp(glyphUV.xy, glyphUV.zw, corner);

	const float2 localPosition = glyphRect.xy + corner * glyphRect.zw;
	const float2 pixelPosition = mul(float4(localPosition, 0.0f, 1.0f), world).xy;
	const float2 clipPosition = pixelPosition / viewportSize * float2(2.0f, -2.0f);
	output.position = float4(clipPosition, 0.0f, 1.0f);

	return output;
}

/**
 * @brief 폰트 아틀라스에서 글리프를 샘플링해 텍스트 색상을 곱해 반환합니다.
 * @param[in] input 정점 셰이더에서 보간된 글리프 픽셀 입력
 * @return 렌더 타깃에 출력할 최종 텍스트 색상
 */
float4 PSMain(VSOutput input)
	: SV_TARGET
{
	return imageTexture.Sample(linearClamp, input.uv) * textColor;
}
