/**
 * @file
 * @brief 컴퓨트 셰이더를 사용한 파티클 갱신과 인스턴스 렌더링을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ParticleRenderer.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <utility>

#include "../Content/AssetSubsystem.hpp"
#include "../Content/MeshAsset.hpp"
#include "../Content/ShaderAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "../Platform/TimeSubsystem.hpp"

#include "../Actors/Actor.hpp"
#include "../Actors/Transform.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUConstants.hpp"
#include "GPUDevice.hpp"
#include "RenderSubsystem.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 버퍼에 할당하고 그릴 파티클 개수.
		 */
		constexpr U32 FOUNTAIN_PARTICLE_COUNT = 256;

		/**
		 * @brief 한 번의 폭발로 방출할 파편 개수.
		 */
		constexpr U32 DEBRIS_PARTICLE_COUNT = 64;

		/**
		 * @brief 가장 오래 남는 파편까지 재생할 시간(초).
		 */
		constexpr F32 BURST_DURATION = 1.15f;

		/**
		 * @brief 파편 메시 중심과 크기를 바인딩할 그래픽 루트 슬롯.
		 */
		constexpr U32 DEBRIS_CONSTANT_SLOT = 2;

		/**
		 * @brief 셰이더의 ParticleState가 사용하는 float4 두 개의 바이트 크기.
		 */
		constexpr U32 PARTICLE_STRIDE = 8 * sizeof(F32);

		/**
		 * @brief 컴퓨트 셰이더의 스레드 그룹당 스레드 수.
		 */
		constexpr U32 THREADS_PER_GROUP = 64;

		/**
		 * @brief 갱신 간격, 파티클 개수, 초기화 여부와 폭발 시간을 전달할 32비트 상수 개수.
		 */
		constexpr U32 SIMULATION_CONSTANT_COUNT = 4;

		/**
		 * @brief 파티클 쓰기 버퍼의 컴퓨트 루트 슬롯.
		 */
		constexpr U32 COMPUTE_BUFFER_SLOT = 0;

		/**
		 * @brief 시뮬레이션 상수의 컴퓨트 루트 슬롯.
		 */
		constexpr U32 COMPUTE_CONSTANT_SLOT = 1;

		/**
		 * @brief 전차 스테이지를 표시하는 스왑 체인의 렌더 타깃 형식.
		 */
		constexpr DXGI_FORMAT PARTICLE_TARGET_FORMAT = DXGI_FORMAT_R8G8B8A8_UNORM;
	}

	void ParticleRenderer::SetDebrisEffect(
		const MeshAsset* mesh,
		const TextureAsset* baseColor,
		const TextureAsset* roughness,
		Action<> onComplete) noexcept
	{
		const bool HAS_RESOURCES = mesh && baseColor && roughness;
		ASSERT_FMT(!IsStarted() && HAS_RESOURCES, "첫 갱신 전에 파편 메시와 텍스처를 설정해야 합니다.");

		debrisMesh = mesh;
		debrisBaseColor = baseColor;
		debrisRoughness = roughness;
		onBurstComplete = std::move(onComplete);
	}

	void ParticleRenderer::OnStart(SystemContext& context)
	{
		AssetSubsystem*  assets = context.GetAppSubsystem<AssetSubsystem>();
		RenderSubsystem* renderer = context.GetEngineSubsystem<RenderSubsystem>();
		if (!assets || !renderer)
		{
			LOG_ERROR("파티클에 필요한 에셋 또는 렌더링 서브시스템을 찾을 수 없습니다.");
			return;
		}

		const auto created = CreateResources(assets, renderer->GetGPUDevice());
		if (!created)
		{
			LOG_ERROR("파티클 자원을 생성하지 못했습니다: {}", created.error());
		}
	}

	void ParticleRenderer::OnUpdate(SystemContext& context)
	{
		if (!debrisMesh)
		{
			return;
		}

		const TimeSubsystem* clock = context.GetEngineSubsystem<TimeSubsystem>();
		if (clock && particleBuffer)
		{
			burstAge += std::clamp(clock->GetDeltaTime(), 0.0f, 0.05f);
			if (burstAge < BURST_DURATION)
			{
				return;
			}
		}

		GetOwner()->Destroy();
		if (onBurstComplete)
		{
			onBurstComplete();
		}
	}

	void ParticleRenderer::OnRender(SystemContext& context)
	{
		if (!particleBuffer)
		{
			return;
		}

		const TimeSubsystem* clock = context.GetEngineSubsystem<TimeSubsystem>();
		RenderSubsystem*     renderer = context.GetEngineSubsystem<RenderSubsystem>();
		if (!clock || !renderer)
		{
			return;
		}

		GPUCommandBuffer& commands = renderer->GetGPUCommandBuffer();
		if (commands.GetActiveTargetFormat() != PARTICLE_TARGET_FORMAT)
		{
			return;
		}

		const ObjectConstants objectConstants{ .world = GetTransform()->GetWorldMatrix() };
		const auto            bound = commands.SetGraphicsConstants(objectConstants);
		if (!bound)
		{
			LOG_ERROR("파티클의 월드 행렬을 바인딩하지 못했습니다: {}", bound.error());
			return;
		}

		const GPUBuffer&           particles = *particleBuffer;
		ID3D12GraphicsCommandList& commandList = commands.GetD3DCommandList();
		const U32                  FRAME = clock->GetFrameCount();
		D3D12_RESOURCE_STATES      state = D3D12_RESOURCE_STATE_COMMON;

		// 여러 카메라가 같은 버퍼를 읽어도 시뮬레이션은 프레임당 한 번 진행합니다.
		if (lastSimulatedFrame != FRAME)
		{
			const F32 DELTA_TIME = std::clamp(clock->GetDeltaTime(), 0.0f, 0.05f);
			const U32 PARTICLE_COUNT = debrisMesh ? DEBRIS_PARTICLE_COUNT : FOUNTAIN_PARTICLE_COUNT;
			const F32 BURST_ELAPSED = debrisMesh ? burstAge : -1.0f;
			const std::array<U32, SIMULATION_CONSTANT_COUNT> constants{
				std::bit_cast<U32>(DELTA_TIME),
				PARTICLE_COUNT,
				lastSimulatedFrame.has_value() ? 0u : 1u,
				std::bit_cast<U32>(BURST_ELAPSED)
			};

			commands.Transition(particles, state, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
			state = D3D12_RESOURCE_STATE_UNORDERED_ACCESS;

			commandList.SetComputeRootSignature(computeRootSignature.Get());
			commandList.SetPipelineState(&computePipeline->GetD3DPipelineState());
			commandList.SetComputeRootUnorderedAccessView(COMPUTE_BUFFER_SLOT, particles.GetGPUVirtualAddress());
			commandList.SetComputeRoot32BitConstants(COMPUTE_CONSTANT_SLOT, SIMULATION_CONSTANT_COUNT, constants.data(), 0);
			commandList.Dispatch((PARTICLE_COUNT + THREADS_PER_GROUP - 1) / THREADS_PER_GROUP, 1, 1);
			lastSimulatedFrame = FRAME;
		}

		commands.Transition(particles, state, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
		commandList.SetGraphicsRootShaderResourceView(
			GPUCommandBuffer::PARTICLE_STATE_ROOT_SLOT,
			particles.GetGPUVirtualAddress());
		commands.SetGPUGraphicsPipeline(*graphicsPipeline);
		DrawParticles(commands);
		// 다음 카메라나 프레임에서도 같은 초기 상태에서 버퍼를 사용합니다.
		commands.Transition(particles, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_COMMON);
	}

	std::expected<void, std::string> ParticleRenderer::CreateResources(AssetSubsystem* assets, const GPUDevice& device)
	{
		const ShaderAsset* compute = assets->LoadAsset<ShaderAsset>("Content/Shaders/Particle.comp.cso");
		const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>(
			debrisMesh ? "Content/Shaders/DebrisParticle.vert.cso" : "Content/Shaders/Particle.vert.cso");
		const ShaderAsset* pixel = assets->LoadAsset<ShaderAsset>(
			debrisMesh ? "Content/Shaders/DebrisParticle.frag.cso" : "Content/Shaders/Particle.frag.cso");
		if (!compute || !vertex || !pixel)
		{
			return std::unexpected("파티클 셰이더를 불러오지 못했습니다.");
		}

		std::array<CD3DX12_ROOT_PARAMETER1, 2> parameters{};
		parameters[COMPUTE_BUFFER_SLOT].InitAsUnorderedAccessView(0, 0, D3D12_ROOT_DESCRIPTOR_FLAG_DATA_VOLATILE);
		parameters[COMPUTE_CONSTANT_SLOT].InitAsConstants(SIMULATION_CONSTANT_COUNT, 0, 1);
		const CD3DX12_VERSIONED_ROOT_SIGNATURE_DESC rootDescription(
			static_cast<U32>(parameters.size()),
			parameters.data());
		auto rootSignature = device.CreateRootSignature(rootDescription);
		if (!rootSignature)
		{
			return std::unexpected(rootSignature.error());
		}

		D3D12_COMPUTE_PIPELINE_STATE_DESC computeDescription{};
		computeDescription.pRootSignature = rootSignature->Get();
		computeDescription.CS = compute->GetGPUShader().GetD3DBytecode();
		auto computeState = device.CreateComputePipeline(computeDescription);
		if (!computeState)
		{
			return std::unexpected(computeState.error());
		}

		D3D12_GRAPHICS_PIPELINE_STATE_DESC graphicsDescription = vertex->CreatePipelineDescription(PARTICLE_TARGET_FORMAT);
		graphicsDescription.VS = vertex->GetGPUShader().GetD3DBytecode();
		graphicsDescription.PS = pixel->GetGPUShader().GetD3DBytecode();
		if (!debrisMesh)
		{
			// 인스턴스 순서에 관계없이 겹치는 불꽃의 빛을 더합니다.
			graphicsDescription.BlendState.RenderTarget[0].DestBlend = D3D12_BLEND_ONE;
		}

		auto graphicsState = device.CreateGraphicsPipeline(graphicsDescription);
		if (!graphicsState)
		{
			return std::unexpected(graphicsState.error());
		}

		auto buffer = device.CreateBuffer(
			D3D12_HEAP_TYPE_DEFAULT,
			(debrisMesh ? DEBRIS_PARTICLE_COUNT : FOUNTAIN_PARTICLE_COUNT) * PARTICLE_STRIDE,
			D3D12_RESOURCE_STATE_COMMON,
			D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
		if (!buffer)
		{
			return std::unexpected(buffer.error());
		}

		computeRootSignature = std::move(*rootSignature);
		computePipeline.emplace(std::move(*computeState));
		graphicsPipeline.emplace(std::move(*graphicsState));
		particleBuffer.emplace(std::move(*buffer));
		return {};
	}

	void ParticleRenderer::DrawParticles(GPUCommandBuffer& commands) const
	{
		if (!debrisMesh)
		{
			commands.SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
			commands.DrawInstanced(6, FOUNTAIN_PARTICLE_COUNT);
			return;
		}

		const Vector3D<F32>& center = debrisMesh->GetBoundsCenter();
		const Vector3D<F32>& extents = debrisMesh->GetBoundsExtents();
		const F32            RADIUS = std::max({ extents.GetX(), extents.GetY(), extents.GetZ(), 0.001f });
		const std::array<F32, 4> meshConstants{ center.GetX(), center.GetY(), center.GetZ(), 1.0f / RADIUS };

		const auto constantsBound = commands.SetGraphicsConstants(DEBRIS_CONSTANT_SLOT, meshConstants);
		if (!constantsBound)
		{
			LOG_ERROR("파편 메시 상수를 바인딩하지 못했습니다: {}", constantsBound.error());
			return;
		}

		const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{
			&debrisBaseColor->GetGPUTexture2D(),
			&debrisRoughness->GetGPUTexture2D()
		};
		const auto texturesBound = commands.BindTextures(textures);
		if (!texturesBound)
		{
			LOG_ERROR("파편 텍스처를 바인딩하지 못했습니다: {}", texturesBound.error());
			return;
		}

		const GPUMesh& mesh = debrisMesh->GetGPUMesh();
		commands.SetPrimitiveTopology(mesh.GetD3DTopology());
		commands.SetVertexBuffer(0, mesh.GetD3DVertexBufferView());
		commands.SetIndexBuffer(mesh.GetD3DIndexBufferView());
		commands.DrawIndexedInstanced(mesh.GetIndexCount(), DEBRIS_PARTICLE_COUNT);
	}
}
