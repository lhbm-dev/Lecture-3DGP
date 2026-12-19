/**
 * @file
 * @brief 표적을 구성하는 메시의 화면 공간 마스크를 그립니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth Off
// @depthWrite Off
// @blend Opaque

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

float4 VSMain(float3 position : POSITION) : SV_POSITION
{
    const float4 worldPosition = mul(float4(position, 1.0f), world);
    return mul(mul(worldPosition, view), projection);
}

float PSMain() : SV_TARGET
{
    return 1.0f;
}
