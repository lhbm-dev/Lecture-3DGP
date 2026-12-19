/**
 * @file
 * @brief 가속 중 메시의 월드 자세를 기록하고 반투명 잔상을 그립니다.
 */

#include "Precompiled.hpp"
#include "PlayerBoostTrail.hpp"

#include <algorithm>
#include <span>
#include <utility>

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

void PlayerBoostTrail::OnStart(SystemContext& context)
{
	AssetSubsystem*  assets = context.GetAppSubsystem<AssetSubsystem>();
	RenderSubsystem* render = context.GetEngineSubsystem<RenderSubsystem>();
	if (!assets || !render)
	{
		return;
	}

	const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>("Content/Shaders/BoostAfterimage.vert.cso");
	const ShaderAsset* pixel = assets->LoadAsset<ShaderAsset>("Content/Shaders/BoostAfterimage.frag.cso");
	if (!vertex || !pixel)
	{
		return;
	}

	auto description = vertex->CreatePipelineDescription(TARGET_FORMAT);
	description.VS = vertex->GetGPUShader().GetD3DBytecode();
	description.PS = pixel->GetGPUShader().GetD3DBytecode();

	auto created = render->GetGPUDevice().CreateGraphicsPipeline(description);
	if (!created)
	{
		LOG_ERROR("플레이어 잔상 파이프라인을 생성하지 못했습니다: {}", created.error());
		return;
	}

	pipeline.emplace(std::move(*created));
}

void PlayerBoostTrail::OnLateUpdate(SystemContext& context)
{
	if (!pipeline)
	{
		return;
	}

	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 DELTA_TIME = time->GetDeltaTime();
	for (Snapshot& snapshot : snapshots)
	{
		snapshot.remainingTime = std::max(0.0f, snapshot.remainingTime - DELTA_TIME);
	}

	captureCooldown = std::max(0.0f, captureCooldown - DELTA_TIME);
	if (!emitting || DELTA_TIME <= 0.0f || captureCooldown > 0.0f)
	{
		return;
	}

	captureCooldown = CAPTURE_INTERVAL;
	Snapshot& snapshot = snapshots[nextSnapshot];
	snapshot.poses.clear();

	const auto RENDERERS = GetComponentsInChildren<MeshRenderer>();
	snapshot.poses.reserve(RENDERERS.size());
	for (const MeshRenderer* renderer : RENDERERS)
	{
		const MeshAsset* mesh = renderer->GetMesh();
		const MaterialAsset* material = renderer->GetMaterial();
		if (!mesh || !material)
		{
			continue;
		}

		constexpr USize BASE_COLOR_SLOT = static_cast<USize>(MaterialTextureSlot::BASE_COLOR);
		snapshot.poses.push_back({
			.mesh = mesh,
			.baseTexture = material->GetTextures()[BASE_COLOR_SLOT],
			.baseColor = material->GetBaseColor() * renderer->GetColor(),
			.world = renderer->GetTransform()->GetWorldMatrix()
		});
	}

	snapshot.remainingTime = SNAPSHOT_LIFETIME;
	nextSnapshot = (nextSnapshot + 1) % snapshots.size();
}

void PlayerBoostTrail::SetEmitting(bool value) noexcept
{
	emitting = value;
}

void PlayerBoostTrail::Draw(SystemContext& context) const
{
	if (!pipeline)
	{
		return;
	}

	RenderSubsystem* render = context.GetEngineSubsystem<RenderSubsystem>();
	if (!render)
	{
		return;
	}

	GPUCommandBuffer& commands = render->GetGPUCommandBuffer();
	if (commands.GetActiveTargetFormat() != TARGET_FORMAT)
	{
		return;
	}

	for (USize offset = 0; offset < snapshots.size(); ++offset)
	{
		const Snapshot& snapshot = snapshots[(nextSnapshot + offset) % snapshots.size()];
		if (snapshot.remainingTime <= 0.0f || snapshot.poses.empty())
		{
			continue;
		}

		const F32 AGE = 1.0f - snapshot.remainingTime / SNAPSHOT_LIFETIME;
		commands.SetGPUGraphicsPipeline(*pipeline);
		commands.SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		commands.SetGraphicsRootConstants(GPUCommandBuffer::ROOT_CONSTANT_SLOT, std::as_bytes(std::span(&AGE, 1)));

		for (const MeshPose& pose : snapshot.poses)
		{
			const ObjectConstants OBJECT_CONSTANTS{ .world = pose.world };
			const auto BOUND = commands.SetGraphicsConstants(OBJECT_CONSTANTS);
			if (!BOUND)
			{
				LOG_ERROR("플레이어 잔상 월드 행렬을 바인딩하지 못했습니다: {}", BOUND.error());
				return;
			}

			constexpr USize BASE_COLOR_SLOT = static_cast<USize>(MaterialTextureSlot::BASE_COLOR);
			const MaterialConstants MATERIAL_CONSTANTS{
				.baseColor = pose.baseColor,
				.textureMask = pose.baseTexture ? (1u << BASE_COLOR_SLOT) : 0u
			};
			std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{};
			if (pose.baseTexture)
			{
				textures[BASE_COLOR_SLOT] = &pose.baseTexture->GetGPUTexture2D();
			}

			const auto MATERIAL_BOUND = commands.SetGraphicsConstants(MATERIAL_CONSTANTS);
			if (!MATERIAL_BOUND)
			{
				LOG_ERROR("잔상 머티리얼을 바인딩하지 못했습니다: {}", MATERIAL_BOUND.error());
				return;
			}

			const auto TEXTURES_BOUND = commands.BindTextures(textures);
			if (!TEXTURES_BOUND)
			{
				LOG_ERROR("잔상 텍스처를 바인딩하지 못했습니다: {}", TEXTURES_BOUND.error());
				return;
			}

			const GPUMesh& mesh = pose.mesh->GetGPUMesh();
			commands.SetVertexBuffer(0, mesh.GetD3DVertexBufferView());
			commands.SetIndexBuffer(mesh.GetD3DIndexBufferView());
			commands.DrawIndexed(mesh.GetIndexCount());
		}
	}
}
