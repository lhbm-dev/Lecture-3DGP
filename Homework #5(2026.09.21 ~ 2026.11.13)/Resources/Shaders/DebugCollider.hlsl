/**
 * @file
 * @brief 충돌 경계를 진단용 선으로 표시합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth Off
// @depthWrite Off
// @blend Opaque
// @topology LineList

#pragma pack_matrix(row_major)

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
};

cbuffer DebugLineConstants : register(b2)
{
	float4 color;
	float4 positions[192];
};

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간으로 변환된 디버그 선분 정점 위치.
	 */
	float4 position : SV_POSITION;
};

/**
 * @brief 상수 버퍼에 담긴 선분 정점을 클립 공간으로 변환합니다.
 * @param[in] vertexID 선분 정점 배열을 조회할 정점 인덱스
 * @return 클립 공간 정점 위치
 */
VSOutput VSMain(uint vertexID : SV_VertexID)
{
	VSOutput output;
	output.position = mul(mul(positions[vertexID], view), projection);
	return output;
}

/**
 * @brief 충돌 범위 디버그 선분의 단색 색상을 반환합니다.
 * @return 디버그 선분에 적용할 색상
 */
float4 PSMain()
	: SV_TARGET
{
	return color;
}
