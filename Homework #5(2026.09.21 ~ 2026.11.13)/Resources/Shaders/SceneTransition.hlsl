/**
 * @file
 * @brief 장면이 열리고 닫힐 때의 화면 전환 효과를 그립니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth Off
// @depthWrite Off
// @blend Alpha

#pragma pack_matrix(row_major)

cbuffer FadeConstants : register(b3)
{
	float4 fadeColor;
};

/**
 * @brief 화면 전체를 덮는 단일 삼각형 정점의 클립 좌표를 생성합니다.
 * @param[in] vertexID 전체 화면 삼각형을 이루는 정점 인덱스
 * @return 클립 공간 정점 위치
 */
float4 VSMain(uint vertexID : SV_VertexID)
	: SV_POSITION
{
	const float2 position = float2(vertexID == 1u ? 3.0f : -1.0f, vertexID == 2u ? -3.0f : 1.0f);
	return float4(position, 0.0f, 1.0f);
}

/**
 * @brief 화면 전환 오버레이의 페이드 색상을 반환합니다.
 * @return 페이드 투명도가 반영된 오버레이 색상
 */
float4 PSMain()
	: SV_TARGET
{
	return fadeColor;
}
