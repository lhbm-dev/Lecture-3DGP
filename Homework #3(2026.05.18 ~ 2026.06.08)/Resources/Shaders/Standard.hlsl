/**
 * @file
 * @brief 모델 정점을 변환하고 장면 조명을 반영한 색상을 계산합니다.
 */

#pragma pack_matrix(row_major)

cbuffer cbCameraInfo : register(b1)
{
	float4x4 gViewMatrix;
	float4x4 gProjectionMatrix;
	float4x4 gViewProjectionMatrix;
};

cbuffer cbMaterialInfo : register(b3)
{
	float4 gBaseColor;
	float4 gEmissiveColor;
	float  gMetallic;
	float  gRoughness;
	float2 gMaterialPadding;
};

cbuffer cbLightInfo : register(b4)
{
	float4 gLightDirection;
	float4 gLightColor;
};

/**
 * @struct VSInput
 * @brief 정점 셰이더가 읽는 정점 속성을 정의합니다.
 */
struct VSInput
{
	/**
	 * @brief 정점의 로컬 공간 위치 좌표.
	 */
	float3 position : POSITION;

	/**
	 * @brief 표면의 법선 벡터.
	 */
	float3 normal : NORMAL;

	/**
	 * @brief 인스턴스 월드 변환 행렬의 0행 성분.
	 */
	float4 instanceWorld0 : INSTANCE_WORLD0;

	/**
	 * @brief 인스턴스 월드 변환 행렬의 1행 성분.
	 */
	float4 instanceWorld1 : INSTANCE_WORLD1;

	/**
	 * @brief 인스턴스 월드 변환 행렬의 2행 성분.
	 */
	float4 instanceWorld2 : INSTANCE_WORLD2;

	/**
	 * @brief 인스턴스 월드 변환 행렬의 3행 성분.
	 */
	float4 instanceWorld3 : INSTANCE_WORLD3;
};

/**
 * @struct VSOutput
 * @brief 정점 셰이더가 다음 단계로 전달할 보간 데이터를 정의합니다.
 */
struct VSOutput
{
	/**
	 * @brief 래스터라이저용 클립 공간 정점 위치 좌표.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 표면의 법선 벡터.
	 */
	float3 normal : NORMAL;
};

VSOutput VSMain(VSInput input)
{
	VSOutput       output;
	const float4x4 worldMatrix =
		float4x4(input.instanceWorld0, input.instanceWorld1, input.instanceWorld2, input.instanceWorld3);

	const float4 worldPosition = mul(float4(input.position, 1.0f), worldMatrix);
	output.position = mul(worldPosition, gViewProjectionMatrix);
	output.normal = normalize(mul(float4(input.normal, 0.0f), worldMatrix).xyz);

	return output;
}

float4 PSMain(VSOutput input)
	: SV_TARGET
{
	const float3 lightDirection = normalize(-gLightDirection.xyz);
	const float  diffuse = saturate(dot(normalize(input.normal), lightDirection));
	const float  shapedDiffuse = pow(diffuse, 1.15f);
	const float  roughAmbient = lerp(0.03f, 0.10f, saturate(gRoughness));
	const float  metallicAttenuation = lerp(1.0f, 0.6f, saturate(gMetallic));
	const float3 ambient = gBaseColor.rgb * roughAmbient;
	const float3 direct = gBaseColor.rgb * gLightColor.rgb * shapedDiffuse * 1.35f * metallicAttenuation;
	const float3 lit = ambient + direct + gEmissiveColor.rgb;

	return float4(lit, gBaseColor.a);
}
