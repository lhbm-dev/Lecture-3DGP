/**
 * @file
 * @brief 이미지 사용자 인터페이스의 텍스처를 화면에 합성합니다.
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

cbuffer ImageUIConstants : register(b2)
{
	float2 viewportSize;
	float2 padding;
	float4 color;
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
	 * @brief 클립 공간으로 변환된 UI 사각형 정점 위치.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 텍스처 샘플링 좌표.
	 */
	float2 uv : TEXCOORD0;
};

/**
 * @brief UI 이미지 사각형의 정점 좌표와 UV를 계산합니다.
 * @param[in] vertexID 사각형 스트립의 정점 인덱스
 * @return 다음 셰이더 단계로 전달할 정점 출력
 */
VSOutput VSMain(uint vertexID : SV_VertexID)
{
	VSOutput output;
	output.uv = float2(vertexID & 1u, vertexID >> 1u);

	const float2 localPosition = output.uv - float2(0.5f, 0.5f);
	const float2 pixelPosition = mul(float4(localPosition, 0.0f, 1.0f), world).xy;
	const float2 clipPosition = pixelPosition / viewportSize * float2(2.0f, -2.0f);
	output.position = float4(clipPosition, 0.0f, 1.0f);

	return output;
}

/**
 * @brief UI 텍스처 샘플에 상수 색상을 곱해 반환합니다.
 * @param[in] input 정점 셰이더에서 보간된 UI 픽셀 입력
 * @return 렌더 타깃에 출력할 최종 색상
 */
float4 PSMain(VSOutput input)
	: SV_TARGET
{
	return imageTexture.Sample(linearClamp, input.uv) * color;
}
