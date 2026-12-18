/**
 * @file
 * @brief 화면 위치를 검사해 버튼의 진입·이탈·클릭 상태와 이벤트를 정의합니다.
 */

#include "Precompiled.hpp"
#include "ButtonUI.hpp"

#include "../Core/App.hpp"
#include "../Core/Assert.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "../Graphics/Camera.hpp"

#include "../Actors/Actor.hpp"
#include "../Actors/Transform.hpp"
#include "../Actors/WorldBase.hpp"

#ifdef _DEBUG
	#include "../Graphics/GPUCommandBuffer.hpp"
	#include "../Graphics/GPUConstants.hpp"
	#include "../Graphics/RenderSubsystem.hpp"
#endif

#include "../Platform/Display.hpp"
#include "../Platform/InputSubsystem.hpp"

#ifdef _DEBUG
	#include "../Content/MaterialAsset.hpp"
#endif

#include "RectTransform.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 월드의 카메라를 역순으로 살펴보며 활성 UI 카메라를 찾습니다.
		 * @param[in] world 카메라를 찾을 월드
		 * @return 카메라와 소유 액터가 모두 활성 상태인 첫 카메라, 없으면 널 값
		 */
		const Camera* FindUICameraByActiveState(const WorldBase* world) noexcept
		{
			for (const Camera* camera : world->GetCameras() | std::views::reverse)
			{
				const Actor*  owner = camera->GetOwner();
				const bool    isActiveCamera =
					camera->IsEnabled() && !camera->IsDestroyed() && owner->IsEnabled() && !owner->IsDestroyed();
				if (isActiveCamera)
				{
					return camera;
				}
			}

			return nullptr;
		}

		/**
		 * @brief 마우스 위치를 버튼의 로컬 좌표로 변환해 버튼 안에 있는지 확인합니다.
		 * @param[in] transform 버튼의 위치와 크기를 읽을 변환
		 * @param[in] camera 뷰포트와 시저 영역을 읽을 카메라
		 * @param[in] cursor 창의 클라이언트 영역 기준 마우스 위치
		 * @param[in] clientSize 창의 클라이언트 영역 크기
		 * @return 유효한 그리기 영역과 버튼 내부에 마우스가 있는지 여부
		 */
		bool HitTestButton(
			const Transform*     transform,
			const D3D12_VIEWPORT& viewport,
			const D3D12_RECT& scissor,
			const Vector2D<I32>& cursor,
			const Vector2D<I32>& clientSize) noexcept
		{
			const I32   clientX = cursor.GetX();
			const I32   clientY = cursor.GetY();
			const bool  isInsideClient =
				clientX >= 0 && clientY >= 0 && clientX < clientSize.GetX() && clientY < clientSize.GetY();
			if (!isInsideClient)
			{
				return false;
			}

			const bool isInsideScissor = clientX >= scissor.left && clientY >= scissor.top && clientX < scissor.right &&
										 clientY < scissor.bottom;
			if (!isInsideScissor)
			{
				return false;
			}

			const F32 x = static_cast<F32>(clientX) - viewport.TopLeftX;
			const F32 y = static_cast<F32>(clientY) - viewport.TopLeftY;
			if (x < 0.0f || y < 0.0f || x >= viewport.Width || y >= viewport.Height)
			{
				return false;
			}

			const Matrix4x4<F32> world = transform->GetWorldMatrix();
			const F32            determinant = world[0] * world[5] - world[1] * world[4];
			constexpr F32        MIN_DETERMINANT = 1.0e-6f;
			if (!std::isfinite(determinant) || std::abs(determinant) <= MIN_DETERMINANT)
			{
				return false;
			}

			const F32 offsetX = x - viewport.Width * 0.5f - world[12];
			const F32 offsetY = y - viewport.Height * 0.5f - world[13];
			const F32 localX = (offsetX * world[5] - offsetY * world[4]) / determinant;
			const F32 localY = (world[0] * offsetY - world[1] * offsetX) / determinant;
			return std::abs(localX) <= 0.5f && std::abs(localY) <= 0.5f;
		}
	}

	void ButtonUI::OnUpdate(SystemContext& context)
	{
		const Actor*     owner = GetOwner();
		const WorldBase* world = owner->GetWorld();
		const auto       isActive = [this, owner, world]()
		{
			return IsEnabled() && !IsDestroyed() && owner->IsEnabled() && !owner->IsDestroyed() && world->IsEntered();
		};

		const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
		const InputProvider*  provider = input ? input->GetProvider() : nullptr;
		const Display*        display = input ? input->GetActiveDisplay() : nullptr;
		const Transform*      transform = GetTransform();
		RectTransform*        rect = GetComponent<RectTransform>();
		const Camera*         camera = rect ? nullptr : FindUICameraByActiveState(world);
		const bool            hasPointerInput = provider && provider->HasMousePosition() && display && (rect || camera);
		if (!hasPointerInput)
		{
			isPressed = false;
			if (std::exchange(isHovered, false))
			{
				onExit.Broadcast();
			}

			return;
		}

		const Vector2D<I32>   clientSize = display->GetClientSize();
		const Vector2D<F32>   viewportSize(static_cast<F32>(clientSize.GetX()), static_cast<F32>(clientSize.GetY()));
		const CD3DX12_VIEWPORT viewport = rect
			? CD3DX12_VIEWPORT(0.0f, 0.0f, viewportSize.GetX(), viewportSize.GetY())
			: camera->GetViewport();
		const CD3DX12_RECT scissor = rect
			? CD3DX12_RECT(0, 0, clientSize.GetX(), clientSize.GetY())
			: camera->GetScissorRect();

		if (rect)
		{
			rect->ApplyToTransform(viewportSize);
		}

		const bool hoveredNow = HitTestButton(transform, viewport, scissor, provider->GetMousePosition(), clientSize);
		const bool hasButtonState = provider->HasMouseButtonState();
		const bool pressedNow = hasButtonState && provider->IsMouseButtonPressed(ButtonCode::LEFT);
		const bool releasedNow = hasButtonState && provider->IsMouseButtonReleased(ButtonCode::LEFT);
		const bool heldNow = hasButtonState && provider->IsMouseButtonHeld(ButtonCode::LEFT);
		if (std::exchange(isHovered, hoveredNow) != hoveredNow)
		{
			(hoveredNow ? onEnter : onExit).Broadcast();
			if (!isActive())
			{
				return;
			}
		}

		if (pressedNow && isHovered)
		{
			isPressed = true;
			onDown.Broadcast();
		}
		else if (isPressed && !heldNow)
		{
			isPressed = false;
			if (releasedNow)
			{
				onUp.Broadcast();
				if (isHovered && isActive())
				{
					onClick.Broadcast();
				}
			}
		}
	}

	void ButtonUI::OnDisable([[maybe_unused]] SystemContext& context)
	{
		isPressed = false;
		if (std::exchange(isHovered, false) && !IsDestroyed())
		{
			onExit.Broadcast();
		}
	}

#ifdef _DEBUG
	void ButtonUI::OnPostRender(SystemContext& context)
	{
		if (!debugMaterial)
		{
			return;
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		GPUCommandBuffer&     commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		const ObjectConstants objectConstants{ .world = GetTransform()->GetWorldMatrix() };
		const auto            objectResult = commandBuffer.SetGraphicsConstants(objectConstants);
		if (!objectResult)
		{
			return;
		}

		const D3D12_VIEWPORT& viewport = commandBuffer.GetActiveViewport();
		const Vector2D<F32>   viewportSize = (viewport.Width > 0.0f && viewport.Height > 0.0f)
												 ? Vector2D<F32>{ viewport.Width, viewport.Height }
												 : Vector2D<F32>{ 1280.0f, 960.0f };

		const ColorRGBA<F32> debugColor = isPressed
											  ? ColorRGBA<F32>::GetRed()
											  : (isHovered ? ColorRGBA<F32>::GetYellow() : ColorRGBA<F32>::GetGreen());

		const ImageUIConstants constants{ .viewportSize = viewportSize, .color = debugColor };
		const auto             constantsResult = commandBuffer.SetGraphicsConstants(constants);
		if (!constantsResult)
		{
			return;
		}

		commandBuffer.SetGPUGraphicsPipeline(debugMaterial->GetGPUGraphicsPipeline());
		commandBuffer.SetPrimitiveTopology(debugMaterial->GetPrimitive());
		constexpr U32 DEBUG_BORDER_VERTEX_COUNT = 5;
		commandBuffer.Draw(DEBUG_BORDER_VERTEX_COUNT);
	}
#endif
}
