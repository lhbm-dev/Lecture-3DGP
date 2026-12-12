/**
 * @file
 * @brief 화면 공간 사용자 인터페이스 기하와 색상을 그립니다.
 */

#pragma pack_matrix(row_major)

/**
 * @struct VSInput
 * @brief 정점 셰이더가 읽는 정점 속성을 정의합니다.
 */
struct VSInput
{
	/**
	 * @brief 위치.
	 */
	float3 position : POSITION;

	/**
	 * @brief 표면의 법선 벡터.
	 */
	float3 normal : NORMAL;
};

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 클립 공간 위치.
	 */
	float4 positionCS : SV_POSITION;
};

cbuffer CameraConstants : register(b0)
{
	matrix View;
	matrix Projection;
};

cbuffer ObjectConstants : register(b2)
{
	matrix World;
};

cbuffer MaterialConstants : register(b3)
{
	float4 AlbedoColor;
};

VSOutput VSMain(VSInput input)
{
	VSOutput output;

	const float4 positionWS = mul(float4(input.position, 1.0f), World);
	output.positionCS = mul(positionWS, View);
	output.positionCS = mul(output.positionCS, Projection);

	return output;
}

float4 PSMain(VSOutput input)
	: SV_TARGET
{
	return AlbedoColor;
}
