/**
 * @file
 * @brief 원본 지형의 높이 표본으로 분할 정점의 높이를 복원합니다.
 */

#include "TessellationPatch.hlsli"

StructuredBuffer<float> terrainHeights : register(t8);

float GetHeight(float2 position)
{
	uint2 gridSize = uint2(terrainGrid.xy);
	uint2 last = gridSize - 1u;
	float2 grid = clamp(position / terrainGrid.z + float2(last) * 0.5f, 0.0f, float2(last));
	uint2 cell = min(uint2(grid), last - 1u);
	float2 offset = grid - float2(cell);
	uint index = cell.y * gridSize.x + cell.x;

	float topLeft = terrainHeights[index];
	float topRight = terrainHeights[index + 1u];
	float bottomLeft = terrainHeights[index + gridSize.x];
	float bottomRight = terrainHeights[index + gridSize.x + 1u];

	// 원본 지형과 충돌 메시가 사용하는 대각선에 맞춰 높이를 보간합니다.
	float height;
	if (offset.x + offset.y <= 1.0f)
	{
		height = topLeft + (topRight - topLeft) * offset.x + (bottomLeft - topLeft) * offset.y;
	}
	else
	{
		height = bottomRight + (bottomLeft - bottomRight) * (1.0f - offset.x)
							 + (topRight - bottomRight) * (1.0f - offset.y);
	}

	return height * terrainGrid.w;
}

[domain("tri")]
VSOutput TerrainDS(TrianglePatchFactors factors,
				   float3 barycentric : SV_DomainLocation,
				   const OutputPatch<VSInput, 3> patch)
{
	VSInput vertex = InterpolateVertex(patch[0], patch[1], patch[2], barycentric);
	vertex.position.y = GetHeight(vertex.position.xz);
	return BuildRasterVertex(vertex);
}
