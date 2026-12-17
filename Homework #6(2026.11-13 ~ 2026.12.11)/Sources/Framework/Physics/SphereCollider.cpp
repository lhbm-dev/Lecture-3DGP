/**
 * @file
 * @brief 액터의 변환을 반영한 구형 충돌 범위와 디버그 표시를 정의합니다.
 */

#include "Precompiled.hpp"
#include "SphereCollider.hpp"

#include "../Core/Assert.hpp"

#ifdef _DEBUG
	#include "../Core/SystemContext.hpp"

	#include "../Graphics/RenderSubsystem.hpp"
#endif

namespace TUK
{
#ifdef _DEBUG
	void SphereCollider::OnDrawGizmos(SystemContext& context)
	{
		if (!IsDebugGizmosEnabled() || !IsQueryEnabled())
		{
			return;
		}

		const auto worldSphere = GetWorldSphere();
		const auto center = worldSphere.GetCenter();
		const F32  radius = worldSphere.GetRadius();

		/**
		 * @brief 충돌 구의 윤곽을 그리는 원을 나누는 구간 수.
		 */
		constexpr U32                                    SEGMENT_COUNT = 32;
		std::array<Vector3D<F32>, SEGMENT_COUNT * 3 * 2> vertices{};
		for (U32 plane = 0; plane < 3; ++plane)
		{
			for (U32 segment = 0; segment < SEGMENT_COUNT; ++segment)
			{
				for (U32 end = 0; end < 2; ++end)
				{
					const F32     angle = 2.0f * std::numbers::pi_v<F32> *
										  static_cast<F32>((segment + end) % SEGMENT_COUNT) /
										  static_cast<F32>(SEGMENT_COUNT);
					const F32     x = radius * std::cos(angle);
					const F32     y = radius * std::sin(angle);
					Vector3D<F32> offset{};
					if (plane == 0)
					{
						offset = Vector3D<F32>{ x, y, 0.0f };
					}
					else if (plane == 1)
					{
						offset = Vector3D<F32>{ x, 0.0f, y };
					}
					else
					{
						offset = Vector3D<F32>{ 0.0f, x, y };
					}

					vertices[(plane * SEGMENT_COUNT + segment) * 2 + end] = center + offset;
				}
			}
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		DrawDebugLines(commandBuffer, vertices);
	}
#endif

	Vector3D<F32> SphereCollider::GetCenter() const noexcept
	{
		return sphere.GetCenter();
	}

	void SphereCollider::SetCenter(const Vector3D<F32>& value) noexcept
	{
		ASSERT_FMT(value.IsFinite(), "콜라이더 중심 좌표는 유한한 값이어야 합니다.");

		sphere.SetCenter(value);
	}

	F32 SphereCollider::GetRadius() const noexcept
	{
		return sphere.GetRadius();
	}

	void SphereCollider::SetRadius(F32 value) noexcept
	{
		ASSERT_FMT(std::isfinite(value), "구 반지름은 유한한 값이어야 합니다.");
		ASSERT_FMT(value >= 0.0f, "구 반지름은 0 이상이어야 합니다.");

		sphere.SetRadius(value);
	}

	BoundingSphere SphereCollider::GetWorldSphere() const noexcept
	{
		ASSERT_FMT(IsValid(), "콜라이더 형상 또는 Transform이 유효하지 않습니다.");

		const auto                         world = GetWorldMatrix();
		const std::array<Vector3D<F32>, 3> axes{ world.MultiplyVector(Vector3D<F32>{ 1.0f, 0.0f, 0.0f }),
												 world.MultiplyVector(Vector3D<F32>{ 0.0f, 1.0f, 0.0f }),
												 world.MultiplyVector(Vector3D<F32>{ 0.0f, 0.0f, 1.0f }) };

		F32 scaleSquared = 0.0f;
		for (const auto& axis : axes)
		{
			F32 rowSum = 0.0f;
			for (const auto& other : axes)
			{
				rowSum += std::abs(Vector3D<F32>::Dot(axis, other));
			}

			scaleSquared = std::max(scaleSquared, rowSum);
		}

		return BoundingSphere{ world.MultiplyPoint3x4(sphere.GetCenter()),
							   sphere.GetRadius() * std::sqrt(scaleSquared) };
	}

	bool SphereCollider::IsValid() const noexcept
	{
		return sphere.IsValid() && HasValidTransform();
	}

	BoundingBox SphereCollider::GetWorldBounds() const noexcept
	{
		return BoundingBox::CreateFromSphere(GetWorldSphere());
	}

	bool SphereCollider::Intersects(const BoundingSphere& other) const noexcept
	{
		return IsQueryEnabled() && other.IsValid() && GetWorldSphere().Intersects(other);
	}

	bool SphereCollider::Intersects(const BoundingOrientedBox& other) const noexcept
	{
		return IsQueryEnabled() && other.IsValid() && GetWorldSphere().Intersects(other);
	}

	bool SphereCollider::Raycast(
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

		F32 hitDistance = 0.0f;
		if (!GetWorldSphere().Intersects(origin, normalizedDirection, hitDistance) || hitDistance > maxDistance)
		{
			return false;
		}

		distance = hitDistance;
		return true;
	}
}
