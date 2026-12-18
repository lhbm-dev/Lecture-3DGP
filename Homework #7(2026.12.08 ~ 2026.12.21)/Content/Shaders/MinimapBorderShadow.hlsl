/**
 * @file
 * @brief 미니맵 뷰포트의 외곽 그림자와 내부 가장자리 음영을 합성합니다.
 */

#pragma vertex VSMain
#pragma pixel PSMain

// @cull None
// @depth Off
// @depthWrite Off
// @blend Alpha

#pragma pack_matrix(row_major)

cbuffer MinimapShadowConstants : register(b3)
{
	float4 minimapRect;
};

float4 VSMain(uint vertexID : SV_VertexID)
	: SV_POSITION
{
	const float2 position = float2(vertexID == 1u ? 3.0f : -1.0f, vertexID == 2u ? -3.0f : 1.0f);
	return float4(position, 0.0f, 1.0f);
}

float4 PSMain(float4 position : SV_POSITION)
	: SV_TARGET
{
	const float2 rectMin = minimapRect.xy;
	const float2 rectMax = minimapRect.zw;
	const float2 center = 0.5f * (rectMin + rectMax);
	const float2 halfSize = 0.5f * (rectMax - rectMin);
	const float2 local = position.xy - center;
	const float2 q = abs(local) - halfSize;

	const float outsideDistance = length(max(q, 0.0f));
	const float insideDistance = min(max(q.x, q.y), 0.0f);
	const float signedDistance = outsideDistance + insideDistance;

	float alpha = 0.0f;
	if (signedDistance > 0.0f)
	{
		const float2 shadowLocal = local - float2(2.0f, 3.0f);
		const float2 sq = abs(shadowLocal) - halfSize;
		const float  shadowDist = length(max(sq, 0.0f)) + min(max(sq.x, sq.y), 0.0f);
		const float  outerFade = 1.0f - smoothstep(0.0f, 14.0f, max(shadowDist, 0.0f));
		alpha = outerFade * outerFade * 0.46f;
	}
	else
	{
		const float  edgeDepth = -signedDistance;
		const float  innerEdgeFade = 1.0f - smoothstep(0.0f, 22.0f, edgeDepth);
		const float2 normalized = local / max(halfSize, float2(1.0f, 1.0f));
		const float  cornerBoost = smoothstep(0.65f, 1.38f, length(normalized));
		alpha = saturate(innerEdgeFade * innerEdgeFade * 0.34f + cornerBoost * 0.14f);
	}

	return float4(0.02f, 0.03f, 0.03f, alpha);
}
