/**
 * @file
 * @brief 화면에 걸치는 삼각 패치의 분할 계수를 계산합니다.
 */

// @fill Solid

#include "TessellationPatch.hlsli"

static const float VISIBLE_FACTOR = 4.0f;
static const float OUTSIDE_FACTOR = 1.0f;

// 분할 차이를 보기 위해 카메라 화면 중앙의 가로·세로 20%만 판정에 사용합니다.
static const float TEST_FRUSTUM_SCALE = 0.2f;

VSInput TessellationVS(VSInput input)
{
	return input;
}

uint GetClipOutcode(float3 position)
{
	float4 clip = mul(float4(position, 1.0f), world);
	clip = mul(clip, view);
	clip = mul(clip, projection);

	float sideLimit = clip.w * TEST_FRUSTUM_SCALE;
	return (clip.x < -sideLimit ? 1u : 0u)
		 | (clip.x > sideLimit ? 2u : 0u)
		 | (clip.y < -sideLimit ? 4u : 0u)
		 | (clip.y > sideLimit ? 8u : 0u)
		 | (clip.z < 0.0f ? 16u : 0u)
		 | (clip.z > clip.w ? 32u : 0u);
}

uint GetControlPointOutcode(float3 position)
{
	if (terrainGrid.z <= 0.0f)
	{
		return GetClipOutcode(position);
	}

	// DS가 복원할 높이까지 포함하는 범위가 완전히 화면 밖인지 판정합니다.
	return GetClipOutcode(float3(position.x, 0.0f, position.z))
		 & GetClipOutcode(float3(position.x, terrainGrid.w, position.z));
}

TrianglePatchFactors GetPatchFactors(InputPatch<VSInput, 3> patch)
{
	uint code0 = GetControlPointOutcode(patch[0].position);
	uint code1 = GetControlPointOutcode(patch[1].position);
	uint code2 = GetControlPointOutcode(patch[2].position);

	// 서로 이웃한 패치가 공유 변에 같은 계수를 사용하도록 두 끝점만 사용합니다.
	TrianglePatchFactors factors;
	factors.edges[0] = (code1 & code2) != 0u ? OUTSIDE_FACTOR : VISIBLE_FACTOR;
	factors.edges[1] = (code2 & code0) != 0u ? OUTSIDE_FACTOR : VISIBLE_FACTOR;
	factors.edges[2] = (code0 & code1) != 0u ? OUTSIDE_FACTOR : VISIBLE_FACTOR;
	factors.inside = (code0 & code1 & code2) != 0u ? OUTSIDE_FACTOR : VISIBLE_FACTOR;
	return factors;
}

[domain("tri")]
[partitioning("integer")]
[outputtopology("triangle_cw")]
[outputcontrolpoints(3)]
[patchconstantfunc("GetPatchFactors")]
VSInput TessellationHS(InputPatch<VSInput, 3> patch, uint pointId : SV_OutputControlPointID)
{
	return patch[pointId];
}
