/**
 * @file
 * @brief 장면 색상의 화면 가장자리에 방사형 블러를 합성합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth Off
// @depthWrite Off

Texture2D<float4> sceneColor : register(t0);
SamplerState linearClamp : register(s1);

cbuffer EdgeBlurConstants : register(b3)
{
	float2 regionSize;
	float strength;
};

struct VertexOutput
{
	float4 position : SV_POSITION;
	float2 uv : TEXCOORD0;
};

VertexOutput VSMain(uint vertexID : SV_VertexID)
{
	VertexOutput output;
	output.uv = float2((vertexID << 1u) & 2u, vertexID & 2u);
	output.position = float4(output.uv * float2(2.0f, -2.0f) + float2(-1.0f, 1.0f), 0.0f, 1.0f);
	return output;
}

float4 PSMain(VertexOutput input) : SV_TARGET
{
	uint width;
	uint height;
	sceneColor.GetDimensions(width, height);
	const float2 texelSize = rcp(float2(width, height));
	const float2 sceneUV = input.position.xy * texelSize;
	const float4 original = sceneColor.SampleLevel(linearClamp, sceneUV, 0.0f);
	const float2 edgeDistance = min(input.uv, 1.0f - input.uv);
	const float edgeWeight = 1.0f - smoothstep(0.02f, 0.22f, min(edgeDistance.x, edgeDistance.y));
	if (edgeWeight <= 0.0f)
	{
		return original;
	}

	const float2 towardCenter = (0.5f - input.uv) * regionSize;
	const float radius = clamp(0.065f * min(regionSize.x, regionSize.y), 30.0f, 120.0f) * strength;
	const float2 offset = normalize(towardCenter) * min(radius, length(towardCenter)) * texelSize;
	static const uint tapCount = 9u;
	float3 blurred = original.rgb;
	[unroll]
	for (uint tap = 1u; tap < tapCount; ++tap)
	{
		const float fraction = float(tap) / float(tapCount - 1u);
		blurred += sceneColor.SampleLevel(linearClamp, sceneUV + fraction * offset, 0.0f).rgb;
	}
	blurred /= float(tapCount);

	return float4(lerp(original.rgb, blurred, edgeWeight * strength), original.a);
}
