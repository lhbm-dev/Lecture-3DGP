/**
 * @file
 * @brief 표적 마스크 바깥에 일정한 두께의 테두리를 합성합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth Off
// @depthWrite Off
// @blend Opaque

Texture2D<float> targetMask : register(t0);

float4 VSMain(uint vertexID : SV_VertexID) : SV_POSITION
{
    const float2 position = float2(vertexID == 1u ? 3.0f : -1.0f, vertexID == 2u ? -3.0f : 1.0f);
    return float4(position, 0.0f, 1.0f);
}

float4 PSMain(float4 position : SV_POSITION) : SV_TARGET
{
    const int2 pixel = int2(position.xy);
    if (targetMask.Load(int3(pixel, 0)) > 0.0f)
    {
        discard;
    }

    // Texture2D.Load는 텍스처 밖의 좌표에 대해 0을 반환합니다.
    static const int2 OFFSETS[] =
    {
        int2(-2, 0), int2(2, 0), int2(0, -2), int2(0, 2),
        int2(-1, 0), int2(1, 0), int2(0, -1), int2(0, 1),
        int2(-1, -1), int2(-1, 1), int2(1, -1), int2(1, 1)
    };

    [unroll]
    for (int index = 0; index < 12; ++index)
    {
        if (targetMask.Load(int3(pixel + OFFSETS[index], 0)) > 0.0f)
        {
            return float4(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }

    discard;
    return float4(0.0f, 0.0f, 0.0f, 0.0f);
}
