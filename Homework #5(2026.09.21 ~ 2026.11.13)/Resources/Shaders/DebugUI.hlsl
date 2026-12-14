/**
 * @file
 * @brief 사용자 인터페이스 영역 확인에 사용하는 디버그 기하를 그립니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth Off
// @depthWrite Off
// @blend Alpha
// @topology LineStrip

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

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간으로 변환된 디버그 테두리 정점 위치.
	 */
	float4 position : SV_POSITION;
};

/**
 * @brief UI 요소의 사각형 모서리 정점을 화면 픽셀 기준 클립 공간으로 변환합니다.
 * @param[in] vertexID 테두리 선 스트립의 정점 인덱스
 * @return 클립 공간 정점 출력
 */
VSOutput VSMain(uint vertexID : SV_VertexID)
{
	static const float2 CORNERS[5] = { float2(-0.5f, -0.5f),
									   float2(0.5f, -0.5f),
									   float2(0.5f, 0.5f),
									   float2(-0.5f, 0.5f),
									   float2(-0.5f, -0.5f) };

	VSOutput     output;
	const float2 localPosition = CORNERS[vertexID % 5u];
	const float2 pixelPosition = mul(float4(localPosition, 0.0f, 1.0f), world).xy;
	const float2 clipPosition = pixelPosition / viewportSize * float2(2.0f, -2.0f);
	output.position = float4(clipPosition, 0.0f, 1.0f);
	return output;
}

/**
 * @brief 디버그 UI 테두리의 단색 색상을 반환합니다.
 * @return 디버그 테두리에 적용할 색상
 */
float4 PSMain()
	: SV_TARGET
{
	return color;
}
