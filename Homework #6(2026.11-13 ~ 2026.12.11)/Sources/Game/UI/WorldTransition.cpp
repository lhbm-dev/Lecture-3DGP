/**
 * @file
 * @brief 월드 교체 중 암전과 로딩 문구를 표시하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "WorldTransition.hpp"

#include <algorithm>
#include <array>

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 로딩 문구가 나타나는 데 사용하는 재생 시간(초).
	 */
	constexpr F32 LOADING_LOGO_FADE_DURATION = 0.12f;

	/**
	 * @brief 로딩 문구가 완전히 나타난 뒤 유지할 최소 시간(초).
	 */
	constexpr F32 MIN_LOADING_LOGO_VISIBLE_TIME = 0.5f;
}

void WorldTransition::Reset() noexcept
{
	Transition::Reset();
	ResetLoadingLogo();
}

void WorldTransition::EnterComplete()
{
	if (loadingLogo.GetState() == TransitionState::IDLE)
	{
		Close();
		return;
	}

	isWorldReady = true;
}

void WorldTransition::Exit()
{
	// 암전 해제 도중 다시 퇴장하면 현재 불투명도에서 방향만 바꿉니다.
	ResetLoadingLogo();
	Open();
}

void WorldTransition::ExitComplete()
{
	OpenComplete();
}

void WorldTransition::UpdateOverlay(SystemContext& context)
{
	const TransitionState logoState = loadingLogo.GetState();
	if (logoState == TransitionState::OPEN)
	{
		// 문구가 처음 완전히 그려지는 프레임의 이전 경과 시간은 포함하지 않습니다.
		loadingLogo.Update(context);
		return;
	}

	if (IsLoadingLogoFullyVisible())
	{
		if (!loadingLogoVisibleTime)
		{
			// 이전 프레임의 출력 이전에 흐른 시간이 포함되지 않도록 여기서 측정을 시작합니다.
			loadingLogoVisibleTime = 0.0f;
			return;
		}

		const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
		ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

		*loadingLogoVisibleTime += timeSubsystem->GetUnscaledDeltaTime();

		if (isWorldReady && *loadingLogoVisibleTime >= MIN_LOADING_LOGO_VISIBLE_TIME)
		{
			Close();
		}

		return;
	}

	const TransitionState screenState = GetState();
	Update(context);

	if (screenState == TransitionState::OPEN && GetState() == TransitionState::OPEN_COMPLETE)
	{
		loadingLogo.SetOpenDuration(LOADING_LOGO_FADE_DURATION);
		loadingLogo.Open();
	}
}

bool WorldTransition::IsLoadingLogoFullyVisible() const noexcept
{
	return GetState() == TransitionState::OPEN_COMPLETE && loadingLogo.GetState() == TransitionState::OPEN_COMPLETE;
}

void WorldTransition::Render(SystemContext& context) const
{
	const F32 opacity = GetProgress();
	if (opacity <= 0.0f)
	{
		return;
	}

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
	ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

	GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
	const D3D12_RECT& bounds = commandBuffer.GetActiveTargetBounds();
	if (bounds.right <= bounds.left || bounds.bottom <= bounds.top)
	{
		return;
	}

	const CD3DX12_VIEWPORT viewport(
		static_cast<F32>(bounds.left),
		static_cast<F32>(bounds.top),
		static_cast<F32>(bounds.right - bounds.left),
		static_cast<F32>(bounds.bottom - bounds.top));
	commandBuffer.SetViewport(viewport);
	commandBuffer.SetScissorRect(bounds);

	RenderBlackout(assets, commandBuffer, bounds, opacity);

	const F32 logoOpacity = loadingLogo.GetProgress() * opacity;
	if (logoOpacity > 0.0f)
	{
		RenderLoadingLogo(assets, commandBuffer, { viewport.Width, viewport.Height }, logoOpacity);
	}
}

void WorldTransition::ResetLoadingLogo() noexcept
{
	loadingLogo.Reset();
	loadingLogoVisibleTime.reset();
	isWorldReady = false;
}

void WorldTransition::RenderBlackout(
	AssetSubsystem* assets,
	GPUCommandBuffer& commandBuffer,
	const D3D12_RECT& bounds,
	F32 opacity) const
{
	const F32 color[]{ fadeColor.GetR(), fadeColor.GetG(), fadeColor.GetB(), fadeColor.GetA() * opacity };
	if (color[3] >= 1.0f)
	{
		commandBuffer.ClearRenderTarget(color, bounds);
		return;
	}

	if (color[3] <= 0.0f)
	{
		return;
	}

	// 월드 퇴장 시 캐시가 비워지므로 페이드를 합성하는 프레임에 머티리얼을 조회합니다.
	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>(materialPath);
	if (!material || material->GetTargetFormat() != commandBuffer.GetActiveTargetFormat())
	{
		return;
	}

	commandBuffer.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());
	commandBuffer.SetPrimitiveTopology(material->GetPrimitive());
	commandBuffer.SetGraphicsRootConstants(GPUCommandBuffer::ROOT_CONSTANT_SLOT, std::as_bytes(std::span(color)));
	constexpr U32 FULLSCREEN_VERTEX_COUNT = 3;
	commandBuffer.Draw(FULLSCREEN_VERTEX_COUNT);
}

void WorldTransition::RenderLoadingLogo(
	AssetSubsystem* assets,
	GPUCommandBuffer& commandBuffer,
	const Vector2D<F32>& viewportSize,
	F32 opacity) const
{
	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>("Content/Materials/ImageUI.tukmat");
	const TextureAsset*  texture = assets->LoadAsset<TextureAsset>("Content/Textures/WorldLoading.dds");

	if (!material || !texture || material->GetTargetFormat() != commandBuffer.GetActiveTargetFormat())
	{
		return;
	}

	constexpr F32 LOGO_WIDTH = 192.0f;
	constexpr F32 LOGO_HEIGHT = 64.0f;

	const F32 scale = std::min({ 1.0f, viewportSize[0] / LOGO_WIDTH, viewportSize[1] / LOGO_HEIGHT });

	ObjectConstants objectConstants{ .world = Matrix4x4<F32>::GetIdentity() };
	objectConstants.world[0] = LOGO_WIDTH * scale;
	objectConstants.world[5] = LOGO_HEIGHT * scale;

	const ImageUIConstants                                                     imageConstants{
		.viewportSize = viewportSize,
		.color = ColorRGBA<F32>{ 1.0f, 1.0f, 1.0f, opacity }
	};
	const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{
		&texture->GetGPUTexture2D()
	};

	if (!commandBuffer.SetGraphicsConstants(objectConstants))
	{
		return;
	}

	if (!commandBuffer.SetGraphicsConstants(imageConstants))
	{
		return;
	}

	if (!commandBuffer.BindTextures(textures))
	{
		return;
	}

	commandBuffer.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());
	commandBuffer.SetPrimitiveTopology(material->GetPrimitive());
	constexpr U32 IMAGE_VERTEX_COUNT = 4;
	commandBuffer.Draw(IMAGE_VERTEX_COUNT);
}
