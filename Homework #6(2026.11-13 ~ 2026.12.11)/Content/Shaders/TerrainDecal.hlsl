/**
 * @file
 * @brief 새 지형 자국을 지형 UV 공간의 누적 텍스처에 합성합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depthWrite Off
// @blend Alpha
// @topology TriangleList

#pragma pack_matrix(row_major)

Texture2D<float4> treadTexture : register(t0);
Texture2D<float4> scorchTexture : register(t1);
SamplerState      linearClamp : register(s1);

struct DecalRasterVertex
{
	float4 position : SV_POSITION;
	float2 uv : TEXCOORD0;
	nointerpolation uint textureIndex : COLOR0;
};

DecalRasterVertex VSMain(float2 terrainUV : POSITION, float2 uv : TEXCOORD0, uint textureIndex : COLOR0)
{
	DecalRasterVertex output;
	output.position = float4(terrainUV.x * 2.0f - 1.0f, 1.0f - terrainUV.y * 2.0f, 0.0f, 1.0f);
	output.uv = uv;
	output.textureIndex = textureIndex;
	return output;
}

float4 PSMain(DecalRasterVertex input) : SV_TARGET
{
	const float2 uvDx = ddx(input.uv);
	const float2 uvDy = ddy(input.uv);
	if (input.textureIndex == 0u)
	{
		return treadTexture.SampleGrad(linearClamp, input.uv, uvDx, uvDy);
	}

	return scorchTexture.SampleGrad(linearClamp, input.uv, uvDx, uvDy);
}
