/**
 * @file
 * @brief 화면 UI 요소의 공통 렌더링 흐름과 뷰포트 크기 조회 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "UIElement.hpp"

#include "../Actors/Actor.hpp"

#include "../Core/Assert.hpp"
#include "../Core/SystemContext.hpp"

#include "../Graphics/GPUCommandBuffer.hpp"
#include "../Graphics/RenderSubsystem.hpp"

#include "RectTransform.hpp"

namespace TUK
{
	void UIElement::OnPostRender(SystemContext& context)
	{
		if (!material || !CanRender())
		{
			return;
		}

		if (RectTransform* rectTransform = GetComponent<RectTransform>())
		{
			RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
			ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

			rectTransform->ApplyToTransform(ResolveViewportSize(renderSubsystem->GetGPUCommandBuffer()));
		}

		OnRenderUI(context);
	}

	bool UIElement::CanRender() const noexcept
	{
		return true;
	}

	Vector2D<F32> UIElement::ResolveViewportSize(const GPUCommandBuffer& commandBuffer) noexcept
	{
		const D3D12_VIEWPORT& viewport = commandBuffer.GetActiveViewport();
		if (viewport.Width > 0.0f && viewport.Height > 0.0f)
		{
			return Vector2D<F32>{ viewport.Width, viewport.Height };
		}

		return Vector2D<F32>{ 1280.0f, 960.0f };
	}
}
