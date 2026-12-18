/**
 * @file
 * @brief 일반 메시의 분할 정점을 기존 삼각형 표면에 배치합니다.
 */

#include "TessellationPatch.hlsli"

[domain("tri")]
VSOutput MeshDS(TrianglePatchFactors factors,
				float3 barycentric : SV_DomainLocation,
				const OutputPatch<VSInput, 3> patch)
{
	VSOutput output = BuildRasterVertex(InterpolateVertex(patch[0], patch[1], patch[2], barycentric));

	// 일반 메시와 같은 방식으로 원래 정점의 궤도 스크롤 마스크를 보간합니다.
	output.textureScrollMask = GetTextureScrollMask(patch[0].uv0) * barycentric.x
							 + GetTextureScrollMask(patch[1].uv0) * barycentric.y
							 + GetTextureScrollMask(patch[2].uv0) * barycentric.z;
	return output;
}
