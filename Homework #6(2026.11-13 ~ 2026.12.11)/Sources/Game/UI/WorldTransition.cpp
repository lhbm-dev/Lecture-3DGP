/**
 * @file
 * @brief 월드 전환 화면의 페이드 애니메이션 표시 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "WorldTransition.hpp"

#include <array>

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

using namespace TUK;

namespace
{
	constexpr std::array FADE_KEYS{ FloatKey{ 0.0f, 0.0f }, FloatKey{ 1.0f, 1.0f } };
	constexpr FloatTrack FADE_TRACK{ FADE_KEYS };
}

void WorldTransition::Render(SystemContext& context) const
{
	const F32 opacity = FADE_TRACK.Sample(GetProgress());
	if (opacity <= 0.0f)
	{
		return;
	}

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	// 월드 퇴장 시 에셋 캐시가 비워지므로 현재 프레임에서 사용할 머티리얼만 조회합니다.
	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>(materialPath);
	if (!material)
	{
		return;
	}

	RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
	ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

	GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
	const D3D12_RECT& bounds = commandBuffer.GetActiveTargetBounds();
	if (material->GetTargetFormat() != commandBuffer.GetActiveTargetFormat() || bounds.right <= bounds.left ||
		bounds.bottom <= bounds.top)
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

	const ColorRGBA<F32> color{ fadeColor.GetR(), fadeColor.GetG(), fadeColor.GetB(), fadeColor.GetA() * opacity };
	commandBuffer.SetGraphicsRootConstants(GPUCommandBuffer::ROOT_CONSTANT_SLOT, std::as_bytes(std::span(&color, 1)));

	commandBuffer.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());
	commandBuffer.SetPrimitiveTopology(material->GetPrimitive());
	constexpr U32 FULLSCREEN_VERTEX_COUNT = 3;
	commandBuffer.Draw(FULLSCREEN_VERTEX_COUNT);
}
