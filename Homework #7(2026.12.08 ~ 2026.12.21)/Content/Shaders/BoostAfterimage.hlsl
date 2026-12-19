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

Texture2D<float4> baseColorTexture : register(t0);
SamplerState materialSampler : register(s0);

cbuffer MaterialConstants : register(b2)
{
	float4 baseColor : packoffset(c0);
	uint textureMask : packoffset(c2.z);
};

cbuffer AfterimageConstants : register(b3)
{
	float age;
};

/**
 * @struct AfterimageVertex
 * @brief 화면 위치와 원본 메시의 텍스처 좌표를 전달합니다.
 */
struct AfterimageVertex
{
	float4 position : SV_POSITION;
	float2 uv : TEXCOORD0;
};

AfterimageVertex VSMain(float3 position : POSITION, float2 uv : TEXCOORD0)
{
	AfterimageVertex output;
	output.position = mul(mul(mul(float4(position, 1.0f), world), view), projection);
	output.uv = uv;
	return output;
}

float4 PSMain(AfterimageVertex input) : SV_TARGET
{
	const float alpha = 0.20f * (1.0f - smoothstep(0.0f, 1.0f, age));
	float3 color = baseColor.rgb;
	if ((textureMask & 1u) != 0u)
	{
		color *= baseColorTexture.Sample(materialSampler, input.uv).rgb;
	}

	return float4(color, alpha);
}
