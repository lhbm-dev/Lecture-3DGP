/**
 * @file
 * @brief 피격 지점을 메시 표면에 투영하여 그을음을 그리는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ImpactScorchRenderer.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 전투 스테이지의 렌더 타깃 형식.
	 */
	constexpr DXGI_FORMAT SCORCH_TARGET_FORMAT = DXGI_FORMAT_R8G8B8A8_UNORM;

	/**
	 * @brief 그을음 투영 상수의 그래픽 루트 슬롯.
	 */
	constexpr U32 SCORCH_ROOT_SLOT = 2;

	/**
	 * @struct SurfaceHit
	 * @brief 피격 광선과 교차한 가장 가까운 메시 표면을 정의합니다.
	 */
	struct SurfaceHit
	{
		/**
		 * @brief 교차한 메시를 소유한 액터.
		 */
		Actor* actor = nullptr;

		/**
		 * @brief 교차 지점의 메시 로컬 좌표.
		 */
		Vector3D<F32> point{};

		/**
		 * @brief 광선의 시작점을 향하는 메시 로컬 표면 법선.
		 */
		Vector3D<F32> normal{};

		/**
		 * @brief 광선의 시작점에서 교차 지점까지의 월드 거리.
		 */
		F32 distance = std::numeric_limits<F32>::max();
	};

	/**
	 * @brief 지정한 메시의 광선 교차를 검사해 가장 가까운 교차 결과를 갱신합니다.
	 * @param[in,out] actor 메시를 소유한 액터
	 * @param[in] mesh 검사할 메시
	 * @param[in] ray 정규화된 월드 공간 광선
	 * @param[in,out] nearest 지금까지 찾은 가장 가까운 교차 결과
	 */
	void FindMeshHit(Actor* actor, const MeshAsset* mesh, const Ray& ray, SurfaceHit& nearest)
	{
		const Transform*    transform = actor->GetTransform();
		const Vector3D<F32> origin = transform->InverseTransformPoint(ray.origin);
		const Vector3D<F32> direction = transform->InverseTransformPoint(ray.origin + ray.direction) - origin;
		const F32           DIRECTION_LENGTH = direction.GetMagnitude();
		if (DIRECTION_LENGTH <= 1.0e-6f)
		{
			return;
		}

		const Vector3D<F32> unitDirection = direction / DIRECTION_LENGTH;
		const BoundingBox   bounds(mesh->GetBoundsCenter(), mesh->GetBoundsExtents());
		F32                 boundsDistance = 0.0f;
		if (!bounds.Intersects(origin, unitDirection, boundsDistance))
		{
			return;
		}

		const auto positions = mesh->GetPositions();
		const auto indices = mesh->GetIndices();

		for (USize index = 0; index + 2 < indices.size(); index += 3)
		{
			const Vector3D<F32>& a = positions[indices[index]];
			const Vector3D<F32>& b = positions[indices[index + 1]];
			const Vector3D<F32>& c = positions[indices[index + 2]];
			F32                 distance = 0.0f;

			const bool INTERSECTS = DirectX::TriangleTests::Intersects(
				Vector3D<F32>::Load(origin),
				Vector3D<F32>::Load(unitDirection),
				Vector3D<F32>::Load(a),
				Vector3D<F32>::Load(b),
				Vector3D<F32>::Load(c),
				distance);
			if (!INTERSECTS || distance / DIRECTION_LENGTH >= nearest.distance)
			{
				continue;
			}

			Vector3D<F32> normal = Vector3D<F32>::Cross(b - a, c - a).GetNormalized();
			if (normal.Dot(unitDirection) > 0.0f)
			{
				normal = -normal;
			}

			nearest = { actor, origin + unitDirection * distance, normal, distance / DIRECTION_LENGTH };
		}
	}

	/**
	 * @brief 액터와 하위 액터에서 실제 메시 표면의 가장 가까운 교차점을 찾습니다.
	 * @param[in,out] actor 조사할 계층의 루트
	 * @param[in] ray 정규화된 월드 공간 광선
	 * @param[in,out] nearest 현재 가장 가까운 교차 결과
	 */
	void FindSurfaceHit(Actor* actor, const Ray& ray, SurfaceHit& nearest)
	{
		if (!actor->IsEnabled() || actor->IsDestroyed())
		{
			return;
		}

		const MeshRenderer* renderer = actor->GetComponent<MeshRenderer>();
		if (renderer && renderer->IsEnabled() && renderer->GetMesh() && renderer->GetMaterial())
		{
			FindMeshHit(actor, renderer->GetMesh(), ray, nearest);
		}

		for (Transform* child : actor->GetTransform()->GetChildren())
		{
			FindSurfaceHit(child->GetOwner(), ray, nearest);
		}
	}
}

std::expected<GPUGraphicsPipeline, std::string> ImpactScorchRenderer::CreatePipeline(
	AssetSubsystem* assets,
	const GPUDevice& device)
{
	const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>("Content/Shaders/DecalMesh.vert.cso");
	const ShaderAsset* pixel = assets->LoadAsset<ShaderAsset>("Content/Shaders/DecalMesh.frag.cso");
	if (!vertex || !pixel)
	{
		return std::unexpected("그을음 셰이더를 불러오지 못했습니다.");
	}

	D3D12_GRAPHICS_PIPELINE_STATE_DESC description = vertex->CreatePipelineDescription(SCORCH_TARGET_FORMAT);
	description.VS = vertex->GetGPUShader().GetD3DBytecode();
	description.PS = pixel->GetGPUShader().GetD3DBytecode();
	description.RasterizerState.DepthBias = -2;

	D3D12_RENDER_TARGET_BLEND_DESC& blend = description.BlendState.RenderTarget[0];
	blend.BlendEnable = TRUE;
	blend.SrcBlend = D3D12_BLEND_ZERO;
	blend.DestBlend = D3D12_BLEND_SRC_COLOR;
	blend.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_RED | D3D12_COLOR_WRITE_ENABLE_GREEN |
								  D3D12_COLOR_WRITE_ENABLE_BLUE;
	return device.CreateGraphicsPipeline(description);
}

void ImpactScorchRenderer::PlaceMark(
	Actor* target,
	const Ray& ray,
	const TextureAsset* texture,
	const GPUGraphicsPipeline& pipeline,
	F32 markSize)
{
	SurfaceHit nearest{};
	FindSurfaceHit(target, Ray{ ray.origin, ray.direction.GetNormalized() }, nearest);
	if (!nearest.actor)
	{
		return;
	}

	ImpactScorchRenderer* scorch = nearest.actor->GetComponent<ImpactScorchRenderer>();
	if (!scorch)
	{
		scorch = nearest.actor->AddComponent<ImpactScorchRenderer>();
		scorch->pipeline = &pipeline;
	}

	constexpr F32       DEFAULT_HALF_DEPTH = 0.22f;
	const F32           effectiveMarkSize = markSize > Mathf::EPSILON ? markSize : DEFAULT_MARK_SIZE;
	const F32           halfDepth = DEFAULT_HALF_DEPTH * (effectiveMarkSize / DEFAULT_MARK_SIZE);
	const Vector3D<F32> up = Vector3D<F32>::GetUp();
	const Vector3D<F32> reference = std::abs(nearest.normal.Dot(up)) > 0.95f ? Vector3D<F32>::GetRight() : up;
	const Vector3D<F32> horizontal = Vector3D<F32>::Cross(reference, nearest.normal).GetNormalized();
	const Vector3D<F32> vertical = Vector3D<F32>::Cross(nearest.normal, horizontal);
	const Transform*    transform = nearest.actor->GetTransform();
	const Vector3D<F32> worldCenter = transform->TransformPoint(nearest.point);

	const F32 WIDTH_SCALE = (transform->TransformPoint(nearest.point + horizontal) - worldCenter).GetMagnitude();
	const F32 HEIGHT_SCALE = (transform->TransformPoint(nearest.point + vertical) - worldCenter).GetMagnitude();
	const F32 DEPTH_SCALE = (transform->TransformPoint(nearest.point + nearest.normal) - worldCenter).GetMagnitude();

	scorch->marks[scorch->nextMark] = {
		.center = Vector4D<F32>{ nearest.point, 0.0f },
		.horizontal = Vector4D<F32>{ horizontal, WIDTH_SCALE / effectiveMarkSize },
		.vertical = Vector4D<F32>{ vertical, HEIGHT_SCALE / effectiveMarkSize },
		.normalDepth = Vector4D<F32>{ nearest.normal, halfDepth / std::max(1.0e-6f, DEPTH_SCALE) }
	};
	scorch->markTextures[scorch->nextMark] = texture;
	scorch->nextMark = (scorch->nextMark + 1) % MAX_MARKS;
}

void ImpactScorchRenderer::PlaceOrthographicMark(
	Actor*                     target,
	const Vector3D<F32>&       worldCenter,
	const Vector3D<F32>&       cameraRight,
	const Vector3D<F32>&       cameraUp,
	const Vector3D<F32>&       cameraForward,
	const TextureAsset*        texture,
	const GPUGraphicsPipeline& pipeline,
	F32                        markSize)
{
	if (!target || !target->IsEnabled() || target->IsDestroyed() || !texture)
	{
		return;
	}

	const F32 effectiveMarkSize = markSize > Mathf::EPSILON ? markSize : DEFAULT_MARK_SIZE;
	const F32 projectionRadius = effectiveMarkSize * 0.75f;

	const auto applyToActor = [&](auto& self, Actor* current) -> void
	{
		if (!current || !current->IsEnabled() || current->IsDestroyed())
		{
			return;
		}

		const MeshRenderer* renderer = current->GetComponent<MeshRenderer>();
		if (renderer && renderer->IsEnabled() && renderer->GetMesh() && renderer->GetMaterial())
		{
			const MeshAsset*  mesh = renderer->GetMesh();
			const Transform*  transform = current->GetTransform();
			const BoundingBox meshWorldBounds =
				BoundingBox(mesh->GetBoundsCenter(), mesh->GetBoundsExtents()).GetTransformed(transform->GetWorldMatrix());
			const BoundingBox projectionBounds(
				worldCenter,
				Vector3D<F32>(projectionRadius, projectionRadius, projectionRadius));
			if (projectionBounds.Intersects(meshWorldBounds))
			{
				const Vector3D<F32> localCenter = transform->InverseTransformPoint(worldCenter);
				const Vector3D<F32> rawLocalHorizontal =
					transform->InverseTransformPoint(worldCenter + cameraRight) - localCenter;
				const Vector3D<F32> rawLocalVertical =
					transform->InverseTransformPoint(worldCenter + cameraUp) - localCenter;
				const Vector3D<F32> rawLocalNormal =
					transform->InverseTransformPoint(worldCenter - cameraForward) - localCenter;

				const F32 localHorizontalScale = rawLocalHorizontal.GetMagnitude();
				const F32 localVerticalScale = rawLocalVertical.GetMagnitude();
				const F32 localDepthScale = rawLocalNormal.GetMagnitude();
				if (localHorizontalScale > 1.0e-6f && localVerticalScale > 1.0e-6f && localDepthScale > 1.0e-6f)
				{
					ImpactScorchRenderer* scorch = current->GetComponent<ImpactScorchRenderer>();
					if (!scorch)
					{
						scorch = current->AddComponent<ImpactScorchRenderer>();
						scorch->pipeline = &pipeline;
					}

					scorch->marks[scorch->nextMark] = {
						.center = Vector4D<F32>{ localCenter, 0.0f },
						.horizontal = Vector4D<F32>{
							rawLocalHorizontal / localHorizontalScale,
							1.0f / (effectiveMarkSize * localHorizontalScale) },
						.vertical = Vector4D<F32>{
							rawLocalVertical / localVerticalScale,
							1.0f / (effectiveMarkSize * localVerticalScale) },
						.normalDepth = Vector4D<F32>{
							rawLocalNormal / localDepthScale,
							projectionRadius * localDepthScale }
					};
					scorch->markTextures[scorch->nextMark] = texture;
					scorch->nextMark = (scorch->nextMark + 1) % MAX_MARKS;
				}
			}
		}

		for (Transform* child : current->GetTransform()->GetChildren())
		{
			self(self, child->GetOwner());
		}
	};

	applyToActor(applyToActor, target);
}

void ImpactScorchRenderer::OnRender(SystemContext& context)
{
	const MeshRenderer* renderer = GetOwner()->GetComponent<MeshRenderer>();
	if (!renderer || !renderer->IsEnabled() || !renderer->GetMesh() || !renderer->GetMaterial())
	{
		return;
	}

	RenderSubsystem* render = context.GetEngineSubsystem<RenderSubsystem>();
	if (!render)
	{
		return;
	}

	GPUCommandBuffer& commands = render->GetGPUCommandBuffer();
	if (commands.GetActiveTargetFormat() != SCORCH_TARGET_FORMAT)
	{
		return;
	}

	const ObjectConstants objectConstants{ .world = GetTransform()->GetWorldMatrix() };
	const GPUMesh&        mesh = renderer->GetMesh()->GetGPUMesh();
	commands.SetGPUGraphicsPipeline(*pipeline);
	commands.SetPrimitiveTopology(mesh.GetD3DTopology());
	commands.SetVertexBuffer(0, mesh.GetD3DVertexBufferView());
	commands.SetIndexBuffer(mesh.GetD3DIndexBufferView());

	std::array<bool, MAX_MARKS> rendered{};
	for (U32 firstIndex = 0; firstIndex < MAX_MARKS; ++firstIndex)
	{
		const TextureAsset* activeTexture = markTextures[firstIndex];
		if (rendered[firstIndex] || !activeTexture || marks[firstIndex].normalDepth.GetW() <= 0.0f)
		{
			continue;
		}

		std::array<Mark, MAX_MARKS> batchMarks{};
		for (U32 index = firstIndex; index < MAX_MARKS; ++index)
		{
			if (markTextures[index] == activeTexture && marks[index].normalDepth.GetW() > 0.0f)
			{
				batchMarks[index] = marks[index];
				rendered[index] = true;
			}
		}

		const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{
			&activeTexture->GetGPUTexture2D()
		};
		const auto bound = commands.SetGraphicsConstants(objectConstants)
							   .and_then(
								   [&]()
								   {
									   return commands.SetGraphicsConstants(SCORCH_ROOT_SLOT, batchMarks);
								   })
							   .and_then(
								   [&]()
								   {
									   return commands.BindTextures(textures);
								   });
		if (!bound)
		{
			LOG_ERROR("그을음 렌더링 자원을 바인딩하지 못했습니다: {}", bound.error());
			continue;
		}

		commands.DrawIndexed(mesh.GetIndexCount());
	}
}
