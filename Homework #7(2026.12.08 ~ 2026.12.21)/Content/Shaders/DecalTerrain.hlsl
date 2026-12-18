/**
 * @file
 * @brief 새 지형 자국을 지형 UV 공간의 누적 텍스처에 합성합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth Off
// @depthWrite Off
// @blend Alpha
// @topology TriangleList

#pragma pack_matrix(row_major)

Texture2D<float4> decalTexture : register(t0);
SamplerState      pointClamp : register(s2);

struct DecalRasterVertex
{
	float4 position : SV_POSITION;
	float2 uv : TEXCOORD0;
};

DecalRasterVertex VSMain(float3 terrainUV : POSITION, float2 uv : TEXCOORD0)
{
	DecalRasterVertex output;
	output.position = float4(terrainUV.x * 2.0f - 1.0f, 1.0f - terrainUV.y * 2.0f, 0.0f, 1.0f);
	output.uv = uv;
	return output;
}

float4 PSMain(DecalRasterVertex input) : SV_TARGET
{
	const float2 uvDx = ddx(input.uv);
	const float2 uvDy = ddy(input.uv);
	return decalTexture.SampleGrad(pointClamp, input.uv, uvDx, uvDy);
}
