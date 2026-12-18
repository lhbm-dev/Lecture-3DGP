/**
 * @file
 * @brief 월드 공간 경로를 카메라를 향하는 리본으로 그립니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth LessEqual
// @depthWrite Off
// @blend Additive
// @topology TriangleStrip

#pragma pack_matrix(row_major)

cbuffer CameraConstants : register(b0)
{
	float4x4 view;
	float4x4 projection;
};

cbuffer TrailConstants : register(b2)
{
	uint pointCount;
	float startWidth;
	float endWidth;
	float padding;
	float4 startColor;
	float4 endColor;
	float4 points[129];
};

/**
 * @struct RibbonVertex
 * @brief 리본의 위치와 경계 페이드에 사용할 보간 데이터를 정의합니다.
 */
struct RibbonVertex
{
	/**
	 * @brief 클립 공간의 리본 정점 위치.
	 */
	float4 position : SV_POSITION;

	/**
	 * @brief 왼쪽 경계에서 오른쪽 경계까지의 좌표.
	 */
	float across : TEXCOORD0;

	/**
	 * @brief 끝부분과 수명에 따른 불투명도.
	 */
	float strength : TEXCOORD1;

	/**
	 * @brief 꼬리에서 최신 위치까지의 정규화된 좌표.
	 */
	float along : TEXCOORD2;
};

RibbonVertex VSMain(uint vertexID : SV_VertexID)
{
	const uint index = vertexID / 2u;
	const uint previous = index > 0u ? index - 1u : index;
	const uint next = min(index + 1u, pointCount - 1u);
	const float3 tangentWorld = points[next].xyz - points[previous].xyz;
	const float3 tangent = mul(float4(tangentWorld, 0.0f), view).xyz;
	float4 center = mul(float4(points[index].xyz, 1.0f), view);

	const float3 viewRay = projection[3][3] > 0.5f ? float3(0.0f, 0.0f, 1.0f) : center.xyz;
	const float3 side = cross(tangent, viewRay);
	const float sideLengthSqr = dot(side, side);
	const float3 lateral = sideLengthSqr > 1.0e-8f ? side * rsqrt(sideLengthSqr) : float3(1.0f, 0.0f, 0.0f);
	const float across = (vertexID % 2u) == 0u ? -1.0f : 1.0f;
	const float along = (float)index / (float)(pointCount - 1u);
	const float strength = points[index].w;
	const float halfWidth = 0.5f * lerp(endWidth, startWidth, along);
	center.xyz += lateral * (across * halfWidth * sqrt(strength));

	RibbonVertex output;
	output.position = mul(center, projection);
	output.across = across;
	output.strength = strength;
	output.along = along;
	return output;
}

float4 PSMain(RibbonVertex input) : SV_TARGET
{
	const float core = saturate(1.0f - abs(input.across));
	const float4 color = lerp(endColor, startColor, input.along);
	return float4(color.rgb, core * input.strength * color.a);
}
