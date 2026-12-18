/**
 * @file
 * @brief 지형 표면 삼각형을 이용한 충돌 범위 질의와 디버그 표시 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TerrainCollider.hpp"

#include <array>
#include <limits>

#include "../Content/TerrainAsset.hpp"

#include "../Core/Assert.hpp"

#ifdef _DEBUG
	#include "../Core/Logger.hpp"
	#include "../Core/SystemContext.hpp"

	#include "../Graphics/GPUCommandBuffer.hpp"
	#include "../Graphics/RenderSubsystem.hpp"
#endif

#include "../Actors/Actor.hpp"
#include "../Actors/Terrain.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 지정한 월드 영역과 겹칠 수 있는 지형 격자의 삼각형을 방문합니다.
		 * @tparam TCallback 월드 좌표의 정점 세 개를 받아 탐색 중단 여부를 반환하는 호출 가능 형식
		 * @param[in] asset 높이와 격자 간격을 읽을 지형 에셋
		 * @param[in] world 지형의 로컬 좌표를 월드 좌표로 변환할 행렬
		 * @param[in] worldRegion 방문할 격자 범위를 고르는 월드 경계 상자
		 * @param[in] callback 삼각형마다 호출하며 참을 반환하면 탐색 종료
		 * @return 삼각형을 방문하는 중 콜백 요청으로 탐색을 끝냈는지 여부
		 */
		template <class TCallback>
		bool VisitTerrainTriangles(
			const TerrainAsset*   asset,
			const Matrix4x4<F32>& world,
			const BoundingBox&    worldRegion,
			TCallback&&           callback) noexcept
		{
			Matrix4x4<F32> inverse{};
			if (!world.TryGetInverse(inverse))
			{
				return false;
			}

			const auto region = worldRegion.GetTransformed(inverse);
			const auto min = region.GetMin();
			const auto max = region.GetMax();

			const F32 halfWidth = asset->GetLocalWidth() * 0.5f;
			const F32 halfDepth = asset->GetLocalDepth() * 0.5f;
			if (max.GetX() < -halfWidth || min.GetX() > halfWidth || max.GetZ() < -halfDepth || min.GetZ() > halfDepth)
			{
				return false;
			}

			const F32  cellSize = asset->GetCellSize();
			const auto cellIndex = [](F32 coordinate, F32 halfSize, F32 spacing, U32 maxCell, bool lower) -> U32
			{
				const F32 grid = (coordinate + halfSize) / spacing;
				const F32 index = lower ? std::floor(grid) - 1.0f : std::floor(grid) + 1.0f;
				return static_cast<U32>(std::clamp(index, 0.0f, static_cast<F32>(maxCell)));
			};

			const U32 minX = cellIndex(min.GetX(), halfWidth, cellSize, asset->GetWidth() - 2, true);
			const U32 maxX = cellIndex(max.GetX(), halfWidth, cellSize, asset->GetWidth() - 2, false);
			const U32 minZ = cellIndex(min.GetZ(), halfDepth, cellSize, asset->GetHeight() - 2, true);
			const U32 maxZ = cellIndex(max.GetZ(), halfDepth, cellSize, asset->GetHeight() - 2, false);

			const auto vertex = [&](U32 x, U32 z) -> Vector3D<F32>
			{
				return world.MultiplyPoint3x4(
					Vector3D<F32>{ static_cast<F32>(x) * cellSize - halfWidth,
								   asset->GetNormalizedHeightAt(x, z) * asset->GetHeightScale(),
								   static_cast<F32>(z) * cellSize - halfDepth });
			};

			for (U32 z = minZ; z <= maxZ; ++z)
			{
				for (U32 x = minX; x <= maxX; ++x)
				{
					const auto topLeft = vertex(x, z);
					const auto topRight = vertex(x + 1, z);
					const auto bottomLeft = vertex(x, z + 1);
					const auto bottomRight = vertex(x + 1, z + 1);

					if (callback(topLeft, bottomLeft, topRight) || callback(topRight, bottomLeft, bottomRight))
					{
						return true;
					}
				}
			}

			return false;
		}
	}

#ifdef _DEBUG
	void TerrainCollider::OnAwake(SystemContext& context)
	{
		LoadDebugMaterial(context, "Content/Materials/DebugTerrainCollider.tukmat");
	}

	void TerrainCollider::OnDrawGizmos(SystemContext& context)
	{
		if (!IsDebugGizmosEnabled() || !IsQueryEnabled())
		{
			return;
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		if (!PrepareDebugRender(commandBuffer, GetWorldMatrix()))
		{
			return;
		}

		if (auto result = commandBuffer.SetGraphicsConstants(2, GetDebugColor()); !result)
		{
			LOG_ERROR("지형 콜라이더 기즈모 색상을 업로드하지 못했습니다: {}", result.error());
			return;
		}

		const auto& mesh = GetTerrain()->GetGPUMesh();
		commandBuffer.SetVertexBuffer(0, mesh.GetD3DVertexBufferView());
		commandBuffer.SetIndexBuffer(mesh.GetD3DIndexBufferView());
		commandBuffer.DrawIndexedInstanced(mesh.GetIndexCount(), 1);
	}
#endif

	const TerrainAsset* TerrainCollider::GetTerrain() const noexcept
	{
		if (asset)
		{
			return asset;
		}

		const Terrain* terrain = GetComponent<Terrain>();
		return terrain ? terrain->GetTerrain() : nullptr;
	}

	void TerrainCollider::SetTerrain(const TerrainAsset* value) noexcept
	{
		asset = value;
	}

	bool TerrainCollider::IsValid() const noexcept
	{
		const TerrainAsset* terrain = GetTerrain();
		return terrain && terrain->GetWidth() >= 2 && terrain->GetHeight() >= 2 &&
			   std::isfinite(terrain->GetCellSize()) && terrain->GetCellSize() > 0.0f &&
			   std::isfinite(terrain->GetHeightScale()) &&
			   terrain->GetNormalizedHeights().size() ==
				   static_cast<USize>(terrain->GetWidth()) * terrain->GetHeight() &&
			   HasValidTransform();
	}

	BoundingBox TerrainCollider::GetWorldBounds() const noexcept
	{
		ASSERT_FMT(IsValid(), "지형 콜라이더에는 유효한 하이트필드와 Transform이 필요합니다.");

		const TerrainAsset* terrain = GetTerrain();
		const F32           halfWidth = terrain->GetLocalWidth() * 0.5f;
		const F32           halfDepth = terrain->GetLocalDepth() * 0.5f;
		const F32           heightScale = terrain->GetHeightScale();

		return BoundingBox::CreateFromMinMax(
				   Vector3D<F32>{ -halfWidth, std::min(0.0f, heightScale), -halfDepth },
				   Vector3D<F32>{ halfWidth, std::max(0.0f, heightScale), halfDepth })
			.GetTransformed(GetWorldMatrix());
	}

	bool TerrainCollider::Intersects(const BoundingSphere& sphere) const noexcept
	{
		if (!IsQueryEnabled() || !sphere.IsValid())
		{
			return false;
		}

		return VisitTerrainTriangles(
			GetTerrain(),
			GetWorldMatrix(),
			BoundingBox::CreateFromSphere(sphere),
			[&](const auto& v0, const auto& v1, const auto& v2)
			{
				return sphere.Intersects(v0, v1, v2);
			});
	}

	bool TerrainCollider::Intersects(const BoundingOrientedBox& box) const noexcept
	{
		if (!IsQueryEnabled() || !box.IsValid())
		{
			return false;
		}

		const auto corners = box.GetCorners();
		return VisitTerrainTriangles(
			GetTerrain(),
			GetWorldMatrix(),
			BoundingBox::CreateFromPoints(corners),
			[&](const auto& v0, const auto& v1, const auto& v2)
			{
				return box.Intersects(v0, v1, v2);
			});
	}

	bool TerrainCollider::TryGetBoxContact(
		const BoundingOrientedBox& box,
		Vector3D<F32>&             point,
		Vector3D<F32>&             normal) const noexcept
	{
		if (!IsQueryEnabled() || !box.IsValid())
		{
			return false;
		}

		const Vector3D<F32> center = box.GetCenter();
		F32                closestDistance = std::numeric_limits<F32>::max();
		VisitTerrainTriangles(
			GetTerrain(),
			GetWorldMatrix(),
			BoundingBox::CreateFromPoints(box.GetCorners()),
			[&](const Vector3D<F32>& v0, const Vector3D<F32>& v1, const Vector3D<F32>& v2)
			{
				const std::array surface{ v0, v1, v2 };
				Vector3D<F32>    candidate{};
				if (!box.TryGetSurfaceContact(surface, candidate))
				{
					return false;
				}

				const F32 distance = (candidate - center).GetSqrMagnitude();
				if (distance < closestDistance)
				{
					closestDistance = distance;
					point = candidate;
					normal = Vector3D<F32>::Cross(v1 - v0, v2 - v0).GetNormalized();
				}

				return false;
			});

		return closestDistance < std::numeric_limits<F32>::max();
	}

	bool TerrainCollider::Raycast(
		const Vector3D<F32>& origin,
		const Vector3D<F32>& direction,
		F32&                 distance,
		F32                  maxDistance) const noexcept
	{
		Vector3D<F32> normalizedDirection{};
		if (!IsQueryEnabled() || !TryNormalizeRay(origin, direction, maxDistance, normalizedDirection))
		{
			return false;
		}

		const auto bounds = GetWorldBounds();
		const auto min = bounds.GetMin();
		const auto max = bounds.GetMax();

		F32 enter = 0.0f;
		F32 exit = maxDistance;
		for (USize axis = 0; axis < 3; ++axis)
		{
			if (normalizedDirection[axis] == 0.0f)
			{
				if (origin[axis] < min[axis] || origin[axis] > max[axis])
				{
					return false;
				}

				continue;
			}

			const F32 first = (min[axis] - origin[axis]) / normalizedDirection[axis];
			const F32 second = (max[axis] - origin[axis]) / normalizedDirection[axis];
			enter = std::max(enter, std::min(first, second));
			exit = std::min(exit, std::max(first, second));

			if (enter > exit)
			{
				return false;
			}
		}

		const auto region =
			BoundingBox::CreateFromPoints(origin + normalizedDirection * enter, origin + normalizedDirection * exit);

		bool hit = false;
		F32  closest = maxDistance;
		VisitTerrainTriangles(
			GetTerrain(),
			GetWorldMatrix(),
			region,
			[&](const auto& v0, const auto& v1, const auto& v2)
			{
				F32 candidate = 0.0f;
				if (DirectX::TriangleTests::Intersects(
						Vector3D<F32>::Load(origin),
						Vector3D<F32>::Load(normalizedDirection),
						Vector3D<F32>::Load(v0),
						Vector3D<F32>::Load(v1),
						Vector3D<F32>::Load(v2),
						candidate) &&
					candidate <= closest)
				{
					closest = candidate;
					hit = true;
				}

				return false;
			});

		if (hit)
		{
			distance = closest;
		}

		return hit;
	}
}
