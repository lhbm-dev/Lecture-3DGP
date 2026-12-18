/**
 * @file
 * @brief 파티클 상태 버퍼를 사용하는 빌보드와 메시 인스턴스 렌더링을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ParticleRenderer.hpp"

#include <algorithm>
#include <array>
#include <bit>

#include "../Actors/Actor.hpp"
#include "../Actors/Transform.hpp"

#include "../Content/MaterialAsset.hpp"
#include "../Content/MeshAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUConstants.hpp"
#include "GPUMesh.hpp"
#include "ParticleSimulator.hpp"
#include "RenderSubsystem.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 메시 중심과 파티클 렌더링 상수를 바인딩할 그래픽 루트 슬롯.
		 */
		constexpr U32 PARTICLE_CONSTANT_SLOT = 2;
	}

	void ParticleRenderer::OnRender(SystemContext& context)
	{
		if (!material)
		{
			return;
		}

		const ParticleSimulator* simulator = GetOwner()->GetComponent<ParticleSimulator>();
		if (!simulator || !simulator->IsEnabled() || !simulator->IsReady())
		{
			return;
		}

		RenderSubsystem* renderer = context.GetEngineSubsystem<RenderSubsystem>();
		if (!renderer)
		{
			return;
		}

		GPUCommandBuffer& commands = renderer->GetGPUCommandBuffer();
		if (commands.GetActiveTargetFormat() != material->GetTargetFormat())
		{
			return;
		}

		const ObjectConstants OBJECT_CONSTANTS{ .world = GetTransform()->GetWorldMatrix() };
		const auto             objectBound = commands.SetGraphicsConstants(OBJECT_CONSTANTS);
		if (!objectBound)
		{
			LOG_ERROR("파티클의 월드 행렬을 바인딩하지 못했습니다: {}", objectBound.error());
			return;
		}

		const MaterialTextures& materialTextures = material->GetTextures();
		std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{};
		static_assert(GPUCommandBuffer::TEXTURE_SLOT_COUNT == static_cast<U32>(MaterialTextureSlot::COUNT));
		bool hasTextures = false;
		for (USize slot = 0; slot < textures.size(); ++slot)
		{
			if (const TextureAsset* texture = materialTextures[slot])
			{
				textures[slot] = &texture->GetGPUTexture2D();
				hasTextures = true;
			}
		}

		if (hasTextures)
		{
			const auto bound = commands.BindTextures(textures);
			if (!bound)
			{
				LOG_ERROR("파티클 텍스처를 바인딩하지 못했습니다: {}", bound.error());
				return;
			}
		}

		Vector3D<F32> meshCenter{};
		F32           inverseRadius = 1.0f;
		if (mesh)
		{
			const Vector3D<F32>& extents = mesh->GetBoundsExtents();
			const F32            RADIUS = (std::max)({ extents.GetX(), extents.GetY(), extents.GetZ(), 0.001f });
			meshCenter = mesh->GetBoundsCenter();
			inverseRadius = 1.0f / RADIUS;
		}

		const std::array<F32, 40> PARTICLE_CONSTANTS{
			meshCenter.GetX(),
			meshCenter.GetY(),
			meshCenter.GetZ(),
			inverseRadius,
			sizeSettings.minSize,
			sizeSettings.maxSize,
			sizeSettings.minInstanceScale,
			sizeSettings.maxInstanceScale,
			sizeSettings.endScale,
			sizeSettings.primaryScale,
			0.0f,
			0.0f,
			appearanceSettings.startColor.GetR(),
			appearanceSettings.startColor.GetG(),
			appearanceSettings.startColor.GetB(),
			appearanceSettings.startColor.GetA(),
			appearanceSettings.endColor.GetR(),
			appearanceSettings.endColor.GetG(),
			appearanceSettings.endColor.GetB(),
			appearanceSettings.endColor.GetA(),
			appearanceSettings.fadeStart,
			appearanceSettings.fadeEnd,
			appearanceSettings.shrinkDuration,
			0.0f,
			animationSettings.smokeFrameEase,
			animationSettings.explosionGrowthEnd,
			debrisSettings.baseSpinSpeed,
			debrisSettings.spinSpeedStep,
			std::bit_cast<F32>(debrisSettings.spinVariants),
			debrisSettings.spinPhaseStep,
			debrisSettings.secondarySpinScale,
			debrisSettings.ambientLight,
			debrisSettings.diffuseLight,
			debrisSettings.smoothShininess,
			debrisSettings.roughShininess,
			debrisSettings.smoothSpecular,
			debrisSettings.roughSpecular,
			debrisSettings.lightDirection.GetX(),
			debrisSettings.lightDirection.GetY(),
			debrisSettings.lightDirection.GetZ()
		};
		const auto particleBound = commands.SetGraphicsConstants(PARTICLE_CONSTANT_SLOT, PARTICLE_CONSTANTS);
		if (!particleBound)
		{
			LOG_ERROR("파티클 렌더링 상수를 바인딩하지 못했습니다: {}", particleBound.error());
			return;
		}

		const GPUBuffer& particles = *simulator->GetParticleBuffer();
		const U32        PARTICLE_COUNT = simulator->GetParticleCount();

		commands.Transition(particles, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
		commands.GetD3DCommandList().SetGraphicsRootShaderResourceView(
			GPUCommandBuffer::PARTICLE_STATE_ROOT_SLOT,
			particles.GetGPUVirtualAddress());
		commands.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());

		if (mesh)
		{
			const GPUMesh& gpuMesh = mesh->GetGPUMesh();
			commands.SetPrimitiveTopology(gpuMesh.GetD3DTopology());
			commands.SetVertexBuffer(0, gpuMesh.GetD3DVertexBufferView());
			commands.SetIndexBuffer(gpuMesh.GetD3DIndexBufferView());
			commands.DrawIndexedInstanced(gpuMesh.GetIndexCount(), PARTICLE_COUNT);
		}
		else
		{
			commands.SetPrimitiveTopology(material->GetPrimitive());
			commands.DrawInstanced(6, PARTICLE_COUNT);
		}

		commands.Transition(particles, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_COMMON);
	}

	const MaterialAsset* ParticleRenderer::GetMaterial() const noexcept
	{
		return material;
	}

	void ParticleRenderer::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}

	const MeshAsset* ParticleRenderer::GetMesh() const noexcept
	{
		return mesh;
	}

	void ParticleRenderer::SetMesh(const MeshAsset* value) noexcept
	{
		mesh = value;
	}

	const ParticleSizeSettings& ParticleRenderer::GetSizeSettings() const noexcept
	{
		return sizeSettings;
	}

	void ParticleRenderer::SetSizeSettings(const ParticleSizeSettings& value) noexcept
	{
		sizeSettings = value;
	}

	const ParticleAppearanceSettings& ParticleRenderer::GetAppearanceSettings() const noexcept
	{
		return appearanceSettings;
	}

	void ParticleRenderer::SetAppearanceSettings(const ParticleAppearanceSettings& value) noexcept
	{
		appearanceSettings = value;
	}

	const ParticleDebrisSettings& ParticleRenderer::GetDebrisSettings() const noexcept
	{
		return debrisSettings;
	}

	void ParticleRenderer::SetDebrisSettings(const ParticleDebrisSettings& value) noexcept
	{
		debrisSettings = value;
	}

	const ParticleAnimationSettings& ParticleRenderer::GetAnimationSettings() const noexcept
	{
		return animationSettings;
	}

	void ParticleRenderer::SetAnimationSettings(const ParticleAnimationSettings& value) noexcept
	{
		animationSettings = value;
	}
}
