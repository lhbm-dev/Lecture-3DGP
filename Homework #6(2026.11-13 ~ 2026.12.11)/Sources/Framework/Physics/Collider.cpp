/**
 * @file
 * @brief 충돌체의 레이어 설정, 물리 서브시스템 등록과 충돌 이벤트 처리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Collider.hpp"

#ifdef _DEBUG
	#include "../Content/AssetSubsystem.hpp"
	#include "../Content/MaterialAsset.hpp"

	#include "../Core/App.hpp"
	#include "../Core/Logger.hpp"
#endif

#include "../Core/Assert.hpp"
#include "../Core/SystemContext.hpp"

#ifdef _DEBUG
	#include "../Graphics/GPUCommandBuffer.hpp"
	#include "../Graphics/GPUConstants.hpp"
#endif

#include "../Actors/Actor.hpp"
#include "../Actors/Transform.hpp"
#include "../Actors/WorldBase.hpp"

#include "BoxCollider.hpp"
#include "PhysicsSubsystem.hpp"
#include "SphereCollider.hpp"

namespace TUK
{
#ifdef _DEBUG
	void Collider::OnAwake(SystemContext& context)
	{
		LoadDebugMaterial(context, "Content/Materials/DebugCollider.tukmat");
	}
#endif

	void Collider::OnEnable(SystemContext& context)
	{
		if (PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>())
		{
			physics->AddCollider(this);
		}
	}

	void Collider::OnDestroy(SystemContext& context)
	{
		if (PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>())
		{
			physics->RemoveCollider(this);
		}
	}

#ifdef _DEBUG

	void Collider::LoadDebugMaterial(SystemContext& context, const std::filesystem::path& path)
	{
		if (AssetSubsystem* assetSubsystem = context.GetAppSubsystem<AssetSubsystem>())
		{
			debugMaterial = assetSubsystem->LoadAsset<MaterialAsset>(path);
		}
	}

	bool Collider::PrepareDebugRender(GPUCommandBuffer& commandBuffer, const Matrix4x4<F32>& world) const
	{
		if (!debugGizmosEnabled || !IsQueryEnabled() || !debugMaterial ||
			debugMaterial->GetTargetFormat() != commandBuffer.GetActiveTargetFormat())
		{
			return false;
		}

		const ObjectConstants constants{ .world = world };
		const auto            result = commandBuffer.SetGraphicsConstants(constants);
		if (!result)
		{
			LOG_ERROR("콜라이더 기즈모 변환을 업로드하지 못했습니다: {}", result.error());
			return false;
		}

		commandBuffer.SetGPUGraphicsPipeline(debugMaterial->GetGPUGraphicsPipeline());
		commandBuffer.SetPrimitiveTopology(debugMaterial->GetPrimitive());
		return true;
	}

	void Collider::DrawDebugLines(GPUCommandBuffer& commandBuffer, std::span<const Vector3D<F32>> vertices) const
	{
		/**
		 * @struct DebugLineConstants
		 * @brief 충돌 디버그 렌더링에서 사용하는 선 색상과 정점 위치 상수 데이터를 정의합니다.
		 */
		struct alignas(16) DebugLineConstants final
		{
			/**
			 * @brief 디버그 선분 렌더링에 적용할 색상.
			 */
			ColorRGBA<F32> color{};

			/**
			 * @brief 디버그 선분 정점 위치 배열.
			 */
			std::array<DirectX::XMFLOAT4, 192> positions{};
		};

		ASSERT_FMT(vertices.size() <= 192, "콜라이더 기즈모 정점 수가 너무 많습니다.");
		ASSERT_FMT(vertices.size() % 2 == 0, "콜라이더 기즈모 선분은 짝수 개의 정점이 필요합니다.");

		if (!PrepareDebugRender(commandBuffer, Matrix4x4<F32>::GetIdentity()))
		{
			return;
		}

		DebugLineConstants constants{ .color = debugColor };
		for (USize index = 0; index < vertices.size(); ++index)
		{
			const auto& point = vertices[index];
			constants.positions[index] = DirectX::XMFLOAT4{ point.GetX(), point.GetY(), point.GetZ(), 1.0f };
		}

		const auto result = commandBuffer.SetGraphicsConstants(2, constants);
		if (!result)
		{
			LOG_ERROR("콜라이더 기즈모 정점을 업로드하지 못했습니다: {}", result.error());
			return;
		}

		commandBuffer.Draw(static_cast<U32>(vertices.size()));
	}
#endif

	bool Collider::IsQueryEnabled() const noexcept
	{
		const Actor* owner = GetOwner();
		return IsEnabled() && !IsDestroyed() && owner->IsEnabled() && !owner->IsDestroyed() &&
			   owner->GetWorld()->IsEntered() && IsValid();
	}

	bool Collider::Intersects(const Collider* other) const noexcept
	{
		if (!other || other == this || !IsQueryEnabled() || !other->IsQueryEnabled())
		{
			return false;
		}

		if (!GetWorldBounds().Intersects(other->GetWorldBounds()))
		{
			return false;
		}

		if (const auto* sphere = dynamic_cast<const SphereCollider*>(other))
		{
			return Intersects(sphere->GetWorldSphere());
		}

		if (const auto* box = dynamic_cast<const BoxCollider*>(other))
		{
			return Intersects(box->GetWorldBox());
		}

		if (const auto* sphere = dynamic_cast<const SphereCollider*>(this))
		{
			return other->Intersects(sphere->GetWorldSphere());
		}

		if (const auto* box = dynamic_cast<const BoxCollider*>(this))
		{
			return other->Intersects(box->GetWorldBox());
		}

		return false;
	}

	Matrix4x4<F32> Collider::GetWorldMatrix() const noexcept
	{
		return GetTransform()->GetWorldMatrix();
	}

	bool Collider::HasValidTransform() const noexcept
	{
		const auto     world = GetWorldMatrix();
		Matrix4x4<F32> inverse{};
		return world[3] == 0.0f && world[7] == 0.0f && world[11] == 0.0f && world[15] == 1.0f &&
			   world.TryGetInverse(inverse);
	}

	bool Collider::TryNormalizeRay(
		const Vector3D<F32>& origin,
		const Vector3D<F32>& direction,
		F32                  maxDistance,
		Vector3D<F32>&       normalizedDirection) noexcept
	{
		const F32 lengthSquared = direction.GetSqrMagnitude();
		if (!origin.IsFinite() || !direction.IsFinite() || !std::isfinite(lengthSquared) || lengthSquared <= 0.0f ||
			!std::isfinite(maxDistance) || maxDistance < 0.0f)
		{
			return false;
		}

		normalizedDirection = direction / std::sqrt(lengthSquared);
		return true;
	}
}
