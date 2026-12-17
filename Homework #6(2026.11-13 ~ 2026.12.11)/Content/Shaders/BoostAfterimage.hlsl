/**
 * @file
 * @brief 이전 월드 자세의 플레이어 메시를 그리고 수명에 따라 투명도를 줄입니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull Back
// @depth Less
// @depthWrite Off
// @blend Alpha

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

cbuffer AfterimageConstants : register(b3)
{
	float age;
};

float4 VSMain(float3 position : POSITION) : SV_POSITION
{
	return mul(mul(mul(float4(position, 1.0f), world), view), projection);
}

float4 PSMain() : SV_TARGET
{
	const float alpha = 0.20f * (1.0f - smoothstep(0.0f, 1.0f, age));
	return float4(0.45f, 0.75f, 1.0f, alpha);
}
