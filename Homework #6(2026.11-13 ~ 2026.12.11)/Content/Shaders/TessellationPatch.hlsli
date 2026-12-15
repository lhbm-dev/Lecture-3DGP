/**
 * @file
 * @brief 삼각형 테셀레이션의 패치 상수와 제어점 보간을 정의합니다.
 */

#include "StandardVertex.hlsli"

struct TrianglePatchFactors
{
	float edges[3] : SV_TessFactor;
	float inside : SV_InsideTessFactor;
};

VSInput InterpolateVertex(VSInput first, VSInput second, VSInput third, float3 barycentric)
{
	VSInput vertex;
	vertex.position = first.position * barycentric.x
					+ second.position * barycentric.y
					+ third.position * barycentric.z;
	vertex.normal = first.normal * barycentric.x
				  + second.normal * barycentric.y
				  + third.normal * barycentric.z;
	vertex.uv0 = first.uv0 * barycentric.x
			   + second.uv0 * barycentric.y
			   + third.uv0 * barycentric.z;
	return vertex;
}
