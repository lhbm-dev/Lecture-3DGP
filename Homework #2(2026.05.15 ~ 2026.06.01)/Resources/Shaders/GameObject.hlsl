/**
 * @file
 * @brief 객체의 머티리얼과 기하 속성을 G-버퍼에 기록합니다.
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

	/**
	 * @brief 인스턴스 월드 0.
	 */
	float4 instanceWorld0 : INSTANCE_WORLD0;

	/**
	 * @brief 인스턴스 월드 1.
	 */
	float4 instanceWorld1 : INSTANCE_WORLD1;

	/**
	 * @brief 인스턴스 월드 2.
	 */
	float4 instanceWorld2 : INSTANCE_WORLD2;

	/**
	 * @brief 인스턴스 월드 3.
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
	 * @brief 클립 공간 위치.
	 */
	float4 positionCS : SV_POSITION;

	/**
	 * @brief 월드 공간 표면 법선 벡터.
	 */
	float3 normalWS : NORMAL;
};

/**
 * @struct GBufferOutput
 * @brief 지연 렌더링 G-버퍼에 기록할 렌더 타깃 출력을 정의합니다.
 */
struct GBufferOutput
{
	/**
	 * @brief 표면의 기본 알베도 색상.
	 */
	float4 albedo : SV_TARGET0;

	/**
	 * @brief 표면의 법선 벡터.
	 */
	float4 normal : SV_TARGET1;
};

cbuffer CameraConstants : register(b0)
{
	matrix View;
	matrix Projection;
};

cbuffer LightConstants : register(b1)
{
	float4 AmbientColor;
	float4 Lights[8];
	float4 LightDirs[8];
	float3 CameraPosition;
	uint   ActiveLightCount;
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

	const matrix instanceWorld =
		matrix(input.instanceWorld0, input.instanceWorld1, input.instanceWorld2, input.instanceWorld3);
	const matrix finalWorld = mul(instanceWorld, World);
	const float4 positionWS = mul(float4(input.position, 1.0f), finalWorld);
	output.positionCS = mul(positionWS, View);
	output.positionCS = mul(output.positionCS, Projection);

	output.normalWS = normalize(mul(float4(input.normal, 0.0f), finalWorld).xyz);
	return output;
}

GBufferOutput PSMain(VSOutput input)
{
	GBufferOutput output;
	const float3  n = normalize(input.normalWS);
	output.albedo = AlbedoColor;
	output.normal = float4(n * 0.5f + 0.5f, 1.0f);
	return output;
}
