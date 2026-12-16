/**
 * @file
 * @brief 피격 위치의 메시 표면에 그을음 텍스처를 합성합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @depth LessEqual
// @depthWrite Off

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

struct ScorchMark
{
	float4 center;
	float4 horizontal;
	float4 vertical;
	float4 normalDepth;
};

static const uint MAX_MARKS = 4u;

cbuffer ScorchConstants : register(b2)
{
	ScorchMark marks[MAX_MARKS];
};

Texture2D<float4> scorchTexture : register(t0);
SamplerState linearClamp : register(s1);

struct ScorchVertex
{
	float4 position : SV_POSITION;
	float3 localPosition : TEXCOORD0;
	float3 localNormal : NORMAL;
};

ScorchVertex VSMain(float3 position : POSITION, float3 normal : NORMAL)
{
	float4 worldPosition = mul(float4(position, 1.0f), world);
	float4 viewPosition = mul(worldPosition, view);

	ScorchVertex output;
	output.position = mul(viewPosition, projection);
	output.localPosition = position;
	output.localNormal = normal;
	return output;
}

float4 PSMain(ScorchVertex input) : SV_TARGET
{
	const float3 localDx = ddx(input.localPosition);
	const float3 localDy = ddy(input.localPosition);
	const float3 normal = input.localNormal * rsqrt(max(dot(input.localNormal, input.localNormal), 1.0e-6f));
	float3 multiplier = float3(1.0f, 1.0f, 1.0f);

	for (uint index = 0u; index < MAX_MARKS; ++index)
	{
		const ScorchMark mark = marks[index];
		const float3 offset = input.localPosition - mark.center.xyz;
		const float depth = abs(dot(offset, mark.normalDepth.xyz));
		if (depth >= mark.normalDepth.w || dot(normal, mark.normalDepth.xyz) <= 0.15f)
		{
			continue;
		}

		const float3 horizontal = mark.horizontal.xyz * mark.horizontal.w;
		const float3 vertical = -mark.vertical.xyz * mark.vertical.w;
		const float2 uv = float2(dot(offset, horizontal), dot(offset, vertical)) + 0.5f;
		if (any(uv < 0.0f) || any(uv > 1.0f))
		{
			continue;
		}

		const float2 uvDx = float2(dot(localDx, horizontal), dot(localDx, vertical));
		const float2 uvDy = float2(dot(localDy, horizontal), dot(localDy, vertical));
		const float4 scorch = scorchTexture.SampleGrad(linearClamp, uv, uvDx, uvDy);
		const float opacity = scorch.a * (1.0f - smoothstep(mark.normalDepth.w * 0.5f, mark.normalDepth.w, depth));
		multiplier = min(multiplier, lerp(1.0f, scorch.rgb, opacity));
	}

	clip(0.999f - min(multiplier.r, min(multiplier.g, multiplier.b)));
	return float4(multiplier, 1.0f);
}
