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
	 * @brief 지형 충돌 메시 정점의 로컬 위치.
	 */
	float3 position : POSITION;
};

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간으로 변환된 디버그 와이어프레임 정점 위치.
	 */
	float4 position : SV_POSITION;
};

/**
 * @brief 지형 충돌 메시의 정점을 클립 공간으로 변환합니다.
 * @param[in] input 로컬 정점 위치를 담은 입력
 * @return 클립 공간 정점 출력
 */
VSOutput VSMain(VSInput input)
{
	VSOutput output;
	output.position = mul(mul(mul(float4(input.position, 1.0f), world), view), projection);
	return output;
}

/**
 * @brief 지형 충돌 와이어프레임의 단색 색상을 반환합니다.
 * @return 디버그 와이어프레임에 적용할 색상
 */
float4 PSMain()
	: SV_TARGET
{
	return color;
}
