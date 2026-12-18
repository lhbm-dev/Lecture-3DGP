/**
 * @file
 * @brief GPU 파티클 갱신과 단발 효과의 생명주기를 정의합니다.
 */

#include "Precompiled.hpp"
#include "ParticleSimulator.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <utility>

#include "../Actors/Actor.hpp"

#include "../Content/ShaderAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "../Platform/TimeSubsystem.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUDevice.hpp"
#include "RenderSubsystem.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 셰이더의 파티클 상태 한 개가 차지하는 바이트 수.
		 */
		constexpr U32 PARTICLE_STRIDE = 8 * sizeof(F32);

		/**
		 * @brief 컴퓨트 셰이더의 그룹당 스레드 수.
		 */
		constexpr U32 THREADS_PER_GROUP = 64;

		/**
		 * @brief 한 번의 컴퓨트 디스패치로 갱신할 수 있는 최대 파티클 수.
		 */
		constexpr U32 MAX_PARTICLE_COUNT = D3D12_CS_DISPATCH_MAX_THREAD_GROUPS_PER_DIMENSION * THREADS_PER_GROUP;

		/**
		 * @brief 컴퓨트 셰이더에 전달할 32비트 시뮬레이션 상수 개수.
		 */
		constexpr U32 SIMULATION_CONSTANT_COUNT = 28;

		/**
		 * @brief 파티클 쓰기 버퍼를 바인딩할 컴퓨트 루트 슬롯.
		 */
		constexpr U32 COMPUTE_BUFFER_SLOT = 0;

		/**
		 * @brief 시뮬레이션 상수를 바인딩할 컴퓨트 루트 슬롯.
		 */
		constexpr U32 COMPUTE_CONSTANT_SLOT = 1;

		/**
		 * @brief 한 프레임에서 반영할 최대 시뮬레이션 시간(초).
		 */
		constexpr F32 MAX_DELTA_TIME = 0.05f;
	}

	void ParticleSimulator::OnStart(SystemContext& context)
	{
		const RenderSubsystem* renderer = context.GetEngineSubsystem<RenderSubsystem>();
		if (!renderer)
		{
			LOG_ERROR("파티클에 필요한 렌더링 서브시스템을 찾을 수 없습니다.");
			return;
		}

		const auto created = CreateResources(renderer->GetGPUDevice());
		if (!created)
		{
			LOG_ERROR("파티클 시뮬레이션 자원을 생성하지 못했습니다: {}", created.error());
		}
	}

	void ParticleSimulator::OnUpdate(SystemContext& context)
	{
		if (mode == ParticleMode::FOUNTAIN)
		{
			return;
		}

		const TimeSubsystem* clock = context.GetEngineSubsystem<TimeSubsystem>();
		if (clock && particleBuffer)
		{
			burstAge += std::clamp(clock->GetDeltaTime(), 0.0f, MAX_DELTA_TIME);
			if (burstAge < emissionSettings.burstDuration)
			{
				return;
			}
		}

		Action<> callback = std::move(onBurstComplete);
		GetOwner()->Destroy();

		if (callback)
		{
			callback();
		}
	}

	void ParticleSimulator::OnPreRender(SystemContext& context)
	{
		if (!particleBuffer || !computePipeline)
		{
			return;
		}

		const TimeSubsystem* clock = context.GetEngineSubsystem<TimeSubsystem>();
		RenderSubsystem*     renderer = context.GetEngineSubsystem<RenderSubsystem>();
		if (!clock || !renderer)
		{
			return;
		}

		const U32 FRAME = clock->GetFrameCount();
		if (lastSimulatedFrame == FRAME)
		{
			return;
		}

		const F32 DELTA_TIME = std::clamp(clock->GetDeltaTime(), 0.0f, MAX_DELTA_TIME);
		const U32 PARTICLE_COUNT = GetParticleCount();
		const std::array<U32, SIMULATION_CONSTANT_COUNT> CONSTANTS{
			std::bit_cast<U32>(DELTA_TIME),
			PARTICLE_COUNT,
			lastSimulatedFrame.has_value() ? 0u : 1u,
			std::bit_cast<U32>(burstAge),
			std::bit_cast<U32>(launchDirection.GetX()),
			std::bit_cast<U32>(launchDirection.GetY()),
			std::bit_cast<U32>(launchDirection.GetZ()),
			static_cast<U32>(mode),
			std::bit_cast<U32>(emissionSettings.minLifetime),
			std::bit_cast<U32>(emissionSettings.maxLifetime),
			std::bit_cast<U32>(emissionSettings.primaryLifetime),
			std::bit_cast<U32>(motionSettings.gravity),
			std::bit_cast<U32>(motionSettings.minSpreadSpeed),
			std::bit_cast<U32>(motionSettings.maxSpreadSpeed),
			std::bit_cast<U32>(motionSettings.minRiseSpeed),
			std::bit_cast<U32>(motionSettings.maxRiseSpeed),
			std::bit_cast<U32>(motionSettings.primaryRiseSpeed),
			std::bit_cast<U32>(fountainSettings.initialAgeSpread),
			std::bit_cast<U32>(smokeSettings.maxSpawnDelay),
			std::bit_cast<U32>(smokeSettings.forwardDamping),
			std::bit_cast<U32>(smokeSettings.minForwardDistance),
			std::bit_cast<U32>(smokeSettings.maxForwardDistance),
			std::bit_cast<U32>(explosionSettings.sequenceDuration),
			std::bit_cast<U32>(explosionSettings.maxSpawnJitter),
			std::bit_cast<U32>(explosionSettings.minInitialRadius),
			std::bit_cast<U32>(explosionSettings.maxInitialRadius),
			0u,
			0u
		};

		GPUCommandBuffer&          commands = renderer->GetGPUCommandBuffer();
		ID3D12GraphicsCommandList& commandList = commands.GetD3DCommandList();

		commands.Transition(*particleBuffer, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
		commandList.SetComputeRootSignature(computeRootSignature.Get());
		commandList.SetPipelineState(&computePipeline->GetD3DPipelineState());
		commandList.SetComputeRootUnorderedAccessView(COMPUTE_BUFFER_SLOT, particleBuffer->GetGPUVirtualAddress());
		commandList.SetComputeRoot32BitConstants(COMPUTE_CONSTANT_SLOT, SIMULATION_CONSTANT_COUNT, CONSTANTS.data(), 0);
		commandList.Dispatch((PARTICLE_COUNT + THREADS_PER_GROUP - 1) / THREADS_PER_GROUP, 1, 1);

		// 카메라 렌더링이 생략되어도 다음 콜백은 같은 버퍼 상태에서 시작합니다.
		commands.Transition(*particleBuffer, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COMMON);
		lastSimulatedFrame = FRAME;
	}

	const ShaderAsset* ParticleSimulator::GetComputeShader() const noexcept
	{
		return computeShader;
	}

	void ParticleSimulator::SetComputeShader(const ShaderAsset* value) noexcept
	{
		ASSERT_FMT(!IsStarted(), "첫 갱신 전에 파티클 컴퓨트 셰이더를 설정해야 합니다.");

		computeShader = value;
	}

	ParticleMode ParticleSimulator::GetMode() const noexcept
	{
		return mode;
	}

	void ParticleSimulator::SetMode(ParticleMode value) noexcept
	{
		ASSERT_FMT(!IsStarted(), "첫 갱신 전에 파티클 방출 모드를 설정해야 합니다.");
		ASSERT_FMT(
			static_cast<U32>(value) <= static_cast<U32>(ParticleMode::EXPLOSION),
			"파티클 방출 모드가 유효하지 않습니다.");

		mode = value;
	}

	const ParticleEmissionSettings& ParticleSimulator::GetEmissionSettings() const noexcept
	{
		return emissionSettings;
	}

	void ParticleSimulator::SetEmissionSettings(const ParticleEmissionSettings& value) noexcept
	{
		ASSERT_FMT(!IsStarted(), "첫 갱신 전에 파티클 수와 수명을 설정해야 합니다.");

		emissionSettings = value;
	}

	const ParticleMotionSettings& ParticleSimulator::GetMotionSettings() const noexcept
	{
		return motionSettings;
	}

	void ParticleSimulator::SetMotionSettings(const ParticleMotionSettings& value) noexcept
	{
		ASSERT_FMT(!IsStarted(), "첫 갱신 전에 파티클의 초기 속도와 중력을 설정해야 합니다.");

		motionSettings = value;
	}

	const ParticleFountainSettings& ParticleSimulator::GetFountainSettings() const noexcept
	{
		return fountainSettings;
	}

	void ParticleSimulator::SetFountainSettings(const ParticleFountainSettings& value) noexcept
	{
		ASSERT_FMT(!IsStarted(), "첫 갱신 전에 파티클 방출 설정을 적용해야 합니다.");

		fountainSettings = value;
	}

	const ParticleSmokeSettings& ParticleSimulator::GetSmokeSettings() const noexcept
	{
		return smokeSettings;
	}

	void ParticleSimulator::SetSmokeSettings(const ParticleSmokeSettings& value) noexcept
	{
		ASSERT_FMT(!IsStarted(), "첫 갱신 전에 파티클 방출 설정을 적용해야 합니다.");

		smokeSettings = value;
	}

	const ParticleExplosionSettings& ParticleSimulator::GetExplosionSettings() const noexcept
	{
		return explosionSettings;
	}

	void ParticleSimulator::SetExplosionSettings(const ParticleExplosionSettings& value) noexcept
	{
		ASSERT_FMT(!IsStarted(), "첫 갱신 전에 파티클 방출 설정을 적용해야 합니다.");

		explosionSettings = value;
	}

	const Vector3D<F32>& ParticleSimulator::GetLaunchDirection() const noexcept
	{
		return launchDirection;
	}

	void ParticleSimulator::SetLaunchDirection(const Vector3D<F32>& value) noexcept
	{
		launchDirection = value.GetNormalized();
	}

	const Action<>& ParticleSimulator::GetOnComplete() const noexcept
	{
		return onBurstComplete;
	}

	void ParticleSimulator::SetOnComplete(Action<> callback) noexcept
	{
		onBurstComplete = std::move(callback);
	}

	const GPUBuffer* ParticleSimulator::GetParticleBuffer() const noexcept
	{
		return particleBuffer ? &*particleBuffer : nullptr;
	}

	U32 ParticleSimulator::GetParticleCount() const noexcept
	{
		return emissionSettings.particleCount;
	}

	bool ParticleSimulator::IsReady() const noexcept
	{
		return particleBuffer.has_value() && lastSimulatedFrame.has_value();
	}

	std::expected<void, std::string> ParticleSimulator::CreateResources(const GPUDevice& device)
	{
		if (!computeShader)
		{
			return std::unexpected("파티클 컴퓨트 셰이더가 설정되지 않았습니다.");
		}

		if (emissionSettings.particleCount == 0 || emissionSettings.particleCount > MAX_PARTICLE_COUNT)
		{
			return std::unexpected("파티클 수가 컴퓨트 디스패치 범위를 벗어났습니다.");
		}

		const bool VALID_LIFETIME_RANGE = emissionSettings.minLifetime > 0.0f &&
			emissionSettings.minLifetime <= emissionSettings.maxLifetime && std::isfinite(emissionSettings.maxLifetime);
		if (!VALID_LIFETIME_RANGE)
		{
			return std::unexpected("파티클 수명 범위가 유효하지 않습니다.");
		}

		if (mode != ParticleMode::FOUNTAIN &&
			!(emissionSettings.burstDuration > 0.0f && std::isfinite(emissionSettings.burstDuration)))
		{
			return std::unexpected("단발 파티클의 재생 시간이 유효하지 않습니다.");
		}

		if (mode == ParticleMode::EXPLOSION &&
			!(emissionSettings.primaryLifetime >= 0.0f && std::isfinite(emissionSettings.primaryLifetime)))
		{
			return std::unexpected("중심 폭발의 수명이 유효하지 않습니다.");
		}

		const bool VALID_SPREAD_RANGE = motionSettings.minSpreadSpeed >= 0.0f &&
			motionSettings.minSpreadSpeed <= motionSettings.maxSpreadSpeed && std::isfinite(motionSettings.maxSpreadSpeed);
		const bool VALID_RISE_RANGE = std::isfinite(motionSettings.minRiseSpeed) &&
			motionSettings.minRiseSpeed <= motionSettings.maxRiseSpeed && std::isfinite(motionSettings.maxRiseSpeed);
		if (!VALID_SPREAD_RANGE || !VALID_RISE_RANGE)
		{
			return std::unexpected("파티클 속도 범위가 유효하지 않습니다.");
		}

		if (!std::isfinite(motionSettings.gravity) || !std::isfinite(motionSettings.primaryRiseSpeed))
		{
			return std::unexpected("파티클의 수직 가속도 또는 중심 폭발 속도가 유효하지 않습니다.");
		}

		std::array<CD3DX12_ROOT_PARAMETER1, 2> parameters{};
		parameters[COMPUTE_BUFFER_SLOT].InitAsUnorderedAccessView(0, 0, D3D12_ROOT_DESCRIPTOR_FLAG_DATA_VOLATILE);
		parameters[COMPUTE_CONSTANT_SLOT].InitAsConstants(SIMULATION_CONSTANT_COUNT, 0, 1);
		const CD3DX12_VERSIONED_ROOT_SIGNATURE_DESC ROOT_DESCRIPTION(
			static_cast<U32>(parameters.size()),
			parameters.data());
		auto rootSignature = device.CreateRootSignature(ROOT_DESCRIPTION);
		if (!rootSignature)
		{
			return std::unexpected(rootSignature.error());
		}

		const D3D12_COMPUTE_PIPELINE_STATE_DESC COMPUTE_DESCRIPTION{
			.pRootSignature = rootSignature->Get(),
			.CS = computeShader->GetGPUShader().GetD3DBytecode()
		};
		auto computeState = device.CreateComputePipeline(COMPUTE_DESCRIPTION);
		if (!computeState)
		{
			return std::unexpected(computeState.error());
		}

		auto buffer = device.CreateBuffer(
			D3D12_HEAP_TYPE_DEFAULT,
			GetParticleCount() * PARTICLE_STRIDE,
			D3D12_RESOURCE_STATE_COMMON,
			D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
		if (!buffer)
		{
			return std::unexpected(buffer.error());
		}

		computeRootSignature = std::move(*rootSignature);
		computePipeline.emplace(std::move(*computeState));
		particleBuffer.emplace(std::move(*buffer));
		return {};
	}
}
