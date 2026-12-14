/**
 * @file
 * @brief 머티리얼 표면 속성과 조명으로 표준 메시의 픽셀 색상을 계산합니다.
 */

cbuffer MaterialConstants : register(b2, space0)
{
    float4 baseColor;
    float4 emissiveColor;
    float metallic;
    float roughness;
    float2 materialPadding;
};

/**
 * @struct FragmentInput
 * @brief 픽셀 셰이더가 읽는 보간 속성을 정의합니다.
 */
struct FragmentInput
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

float4 main(FragmentInput input) : SV_TARGET
{
    const float3 normal = normalize(input.normal);
    const float3 lightDirection = normalize(float3(0.50f, 1.0f, -0.65f));
    const float diffuse = pow(saturate(dot(normal, lightDirection)), 1.15f);
    const float ambient = lerp(0.12f, 0.22f, saturate(roughness));
    const float direct = 1.20f * diffuse * lerp(1.0f, 0.6f, saturate(metallic));
    const float fill = 0.12f * saturate(dot(normal, normalize(float3(-0.7f, 0.22f, 0.5f))));
    const float3 lit = baseColor.rgb * (ambient + fill + direct * float3(1.0f, 0.95f, 0.86f)) + emissiveColor.rgb;
    return float4(lit, baseColor.a);
}
