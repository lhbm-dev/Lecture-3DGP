/**
 * @file
 * @brief 표준 메시의 정점 위치와 법선을 클립·월드 공간으로 변환합니다.
 */

#pragma pack_matrix(row_major)

cbuffer CameraConstants : register(b0, space0)
{
    float4x4 view;
    float4x4 projection;
};

cbuffer ObjectConstants : register(b1, space0)
{
    float4x4 world;
};

/**
 * @struct VSInput
 * @brief 정점 셰이더가 읽는 정점 속성을 정의합니다.
 */
struct VSInput
{
    /**
     * @brief 정점의 로컬 공간 위치.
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
     * @brief 클립 공간 정점 위치.
     */
    float4 position : SV_POSITION;

    /**
     * @brief 표면의 법선 벡터.
     */
    float3 normal : NORMAL;
};

VSOutput main(VSInput input)
{
    VSOutput output;
    float4 position = mul(float4(input.position, 1.0f), world);
    position = mul(position, view);
    output.position = mul(position, projection);
    const float3 axisX = world[0].xyz;
    const float3 axisY = world[1].xyz;
    const float3 axisZ = world[2].xyz;
    const float3 cofactorX = cross(axisY, axisZ);
    const float orientation = dot(axisX, cofactorX) < 0.0f ? -1.0f : 1.0f;
    output.normal = orientation * (input.normal.x * cofactorX +
        input.normal.y * cross(axisZ, axisX) + input.normal.z * cross(axisX, axisY));
    return output;
}
