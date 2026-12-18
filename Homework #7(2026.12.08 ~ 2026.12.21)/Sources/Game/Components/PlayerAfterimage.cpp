/**
 * @file
 * @brief 가속 중 메시의 월드 자세를 기록하고 반투명 잔상을 그립니다.
 */

#include "Precompiled.hpp"
#include "PlayerAfterimage.hpp"

#include <algorithm>
#include <span>
#include <utility>

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

void PlayerAfterimage::OnStart(SystemContext& context)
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

void PlayerAfterimage::OnLateUpdate(SystemContext& context)
{
	const bool BOOST_MOVED = std::exchange(movedWithBoost, false);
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
	if (!BOOST_MOVED || captureCooldown > 0.0f)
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
		if (!mesh || !renderer->GetMaterial())
		{
			continue;
		}

		snapshot.poses.push_back({ mesh, renderer->GetTransform()->GetWorldMatrix() });
	}

	snapshot.remainingTime = SNAPSHOT_LIFETIME;
	nextSnapshot = (nextSnapshot + 1) % snapshots.size();
}

void PlayerAfterimage::NotifyBoostMovement() noexcept
{
	movedWithBoost = true;
}

void PlayerAfterimage::Draw(SystemContext& context) const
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

			const GPUMesh& mesh = pose.mesh->GetGPUMesh();
			commands.SetVertexBuffer(0, mesh.GetD3DVertexBufferView());
			commands.SetIndexBuffer(mesh.GetD3DIndexBufferView());
			commands.DrawIndexed(mesh.GetIndexCount());
		}
	}
}
