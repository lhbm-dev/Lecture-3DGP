/**
 * @file
 * @brief 월드 교체 중 암전과 로딩 문구를 표시하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "WorldTransition.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 로딩 문구가 나타나고 사라지는 데 사용하는 재생 시간(초).
	 */
	constexpr F32 LOADING_LOGO_FADE_DURATION = 0.12f;

	/**
	 * @brief 로딩 점 애니메이션의 단계별 전환 간격(초).
	 */
	constexpr F32 LOADING_DOT_INTERVAL = 0.30f;

	/**
	 * @brief 한 프레임에 로딩 애니메이션에 반영할 최대 경과 시간(초).
	 */
	constexpr F32 MAX_LOADING_STEP = 1.0f / 30.0f;

	/**
	 * @brief 로딩 문구의 순환 프레임 목록.
	 */
	constexpr std::array<std::string_view, 3> LOADING_TEXT_FRAMES{ "LOADING...", "LOADING.", "LOADING.." };

	/**
	 * @brief 로딩 점 애니메이션 한 사이클의 전체 길이이자 최소 표시 시간(초).
	 */
	constexpr F32 LOADING_CYCLE_DURATION = LOADING_DOT_INTERVAL * static_cast<F32>(LOADING_TEXT_FRAMES.size());

	/**
	 * @brief 로딩 문구를 출력할 글꼴 크기.
	 */
	constexpr F32 LOADING_FONT_SIZE = 36.0f;

	/**
	 * @brief 비트맵 글꼴에서 지정한 ASCII 문자에 대응하는 글리프 데이터를 찾습니다.
	 * @param[in] font 글리프를 조회할 비트맵 글꼴 에셋
	 * @param[in] character 찾을 ASCII 문자
	 * @return 일치하는 글리프 정보 포인터
	 * @retval nullptr 글꼴에 해당 문자가 없는 경우
	 */
	[[nodiscard]] const FontCharacterData* FindGlyph(const BitmapFontAsset& font, char character) noexcept
	{
		const U32  unicode = static_cast<U32>(static_cast<U8>(character));
		const auto characters = font.GetCharacters();
		const auto it = std::ranges::find(characters, unicode, &FontCharacterData::unicode);
		return it == characters.end() ? nullptr : &(*it);
	}
}

WorldTransition::WorldTransition()
{
	const AnimationCurve smoothFade = AnimationCurve::SmoothStep(0.0f, 0.0f, 1.0f, 1.0f);
	SetCurve(smoothFade);

	loadingLogo.SetDuration(LOADING_LOGO_FADE_DURATION);
	loadingLogo.SetCurve(smoothFade);

	OnOpenComplete().AddListener(
		[this]()
		{
			if (loadingLogo.GetState() == TransitionState::IDLE)
			{
				loadingLogo.Open();
			}
		});

	loadingLogo.OnCloseComplete().AddListener(
		[this]()
		{
			Close();
		});

	OnCloseComplete().AddListener(
		[this]()
		{
			ResetLoadingLogo();
		});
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
	const auto sampleStep = [&context]() -> F32
	{
		const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
		ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

		const F32 rawDelta = timeSubsystem->GetUnscaledDeltaTime();
		if (!std::isfinite(rawDelta) || rawDelta <= 0.0f)
		{
			return 0.0f;
		}

		return std::min(rawDelta, MAX_LOADING_STEP);
	};

	const TransitionState logoState = loadingLogo.GetState();
	if (logoState == TransitionState::OPEN)
	{
		// 문구가 처음 완전히 그려지는 프레임의 이전 경과 시간은 포함하지 않습니다.
		loadingLogo.Update(context);
		return;
	}

	if (logoState == TransitionState::CLOSE)
	{
		loadingDotPlayback.Advance(sampleStep(), LOADING_CYCLE_DURATION, EAnimationLoopMode::LOOP);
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

		const F32 deltaTime = sampleStep();
		*loadingLogoVisibleTime += deltaTime;
		loadingDotPlayback.Advance(deltaTime, LOADING_CYCLE_DURATION, EAnimationLoopMode::LOOP);

		if (isWorldReady && *loadingLogoVisibleTime >= LOADING_CYCLE_DURATION)
		{
			loadingLogo.Close();
		}

		return;
	}

	Update(context);
}

bool WorldTransition::IsLoadingLogoFullyVisible() const noexcept
{
	return GetState() == TransitionState::OPEN_COMPLETE && loadingLogo.GetState() == TransitionState::OPEN_COMPLETE;
}

void WorldTransition::Render(SystemContext& context) const
{
	const F32 opacity = GetEvaluatedProgress();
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

	const F32 logoOpacity = loadingLogo.GetEvaluatedProgress() * opacity;
	if (logoOpacity > 0.0f)
	{
		RenderLoadingLogo(assets, commandBuffer, { viewport.Width, viewport.Height }, logoOpacity);
	}
}

void WorldTransition::ResetLoadingLogo() noexcept
{
	loadingLogo.Reset();
	loadingDotPlayback.Reset(0.0f);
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
	const MaterialAsset*   material = assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat");
	const TextureAsset*    texture = assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds");
	const BitmapFontAsset* font = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont");
	if (!material || !texture || !font || material->GetTargetFormat() != commandBuffer.GetActiveTargetFormat())
	{
		return;
	}

	const ObjectConstants objectConstants{ .world = Matrix4x4<F32>::GetIdentity() };
	if (!commandBuffer.SetGraphicsConstants(objectConstants))
	{
		return;
	}

	const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{
		&texture->GetGPUTexture2D()
	};
	if (!commandBuffer.BindTextures(textures))
	{
		return;
	}

	commandBuffer.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());
	commandBuffer.SetPrimitiveTopology(material->GetPrimitive());

	const F32 pointSize = font->GetPointSize();
	const F32 scale = pointSize > 0.0f ? (LOADING_FONT_SIZE / pointSize) : 1.0f;
	const F32 lineHeight = font->GetLineHeight() * scale;

	// 점 개수가 변해도 LOADING 본문이 좌우로 흔들리지 않도록 가장 긴 문구 폭을 기준으로 중앙 정렬합니다.
	F32 referenceWidth = 0.0f;
	for (const char character : LOADING_TEXT_FRAMES.front())
	{
		if (const FontCharacterData* glyph = FindGlyph(*font, character))
		{
			referenceWidth += glyph->advance * scale;
		}
	}

	const USize frameIndex = std::min(
		static_cast<USize>(std::max(0.0f, loadingDotPlayback.GetPosition()) / LOADING_DOT_INTERVAL),
		LOADING_TEXT_FRAMES.size() - 1);
	const std::string_view text = LOADING_TEXT_FRAMES[frameIndex];
	const ColorRGBA<F32>   textColor{ 1.0f, 1.0f, 1.0f, opacity };

	F32           cursorX = -referenceWidth * 0.5f;
	const F32     baselineY = -lineHeight * 0.5f + font->GetAscentLine() * scale;
	constexpr U32 TEXT_VERTEX_COUNT = 4;

	for (const char character : text)
	{
		const FontCharacterData* glyph = FindGlyph(*font, character);
		if (!glyph)
		{
			continue;
		}

		const F32 glyphWidth = glyph->width * scale;
		const F32 glyphHeight = glyph->height * scale;
		if (glyphWidth > 0.0f && glyphHeight > 0.0f)
		{
			const F32             glyphX = cursorX + glyph->bearingX * scale;
			const F32             glyphY = baselineY - glyph->bearingY * scale;
			const TextUIConstants constants{ .viewportSize = viewportSize,
											 .glyphRect = Vector4D<F32>{ glyphX, glyphY, glyphWidth, glyphHeight },
											 .glyphUV = Vector4D<F32>{ glyph->uvMin[0],
																	   glyph->uvMin[1],
																	   glyph->uvMax[0],
																	   glyph->uvMax[1] },
											 .textColor = textColor };
			if (!commandBuffer.SetGraphicsConstants(constants))
			{
				return;
			}

			commandBuffer.Draw(TEXT_VERTEX_COUNT);
		}

		cursorX += glyph->advance * scale;
	}
}
