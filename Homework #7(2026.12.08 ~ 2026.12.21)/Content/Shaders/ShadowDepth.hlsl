/**
 * @file
 * @brief 주 방향광의 깊이 텍스처에 기록할 메시 정점의 위치를 계산합니다.
 */

#include "LitInput.hlsli"

float4 VSMain(float3 position : POSITION) : SV_POSITION
{
	float4 worldPosition = mul(float4(position, 1.0f), world);
	return mul(mul(worldPosition, view), projection);
}
