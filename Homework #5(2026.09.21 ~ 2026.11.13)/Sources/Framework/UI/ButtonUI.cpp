/**
 * @file
 * @brief UI 버튼의 커서 히트 테스트와 입력 상태별 이벤트 발생 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ButtonUI.hpp"

#include "../Core/App.hpp"

#include "../Graphics/Camera.hpp"

#include "../Objects/GameObject.hpp"
#include "../Objects/Scene.hpp"
#include "../Objects/Transform.hpp"

#ifdef _DEBUG
	#include "../Graphics/GPUCommandBuffer.hpp"
	#include "../Graphics/GPUConstants.hpp"
#endif

#include "../Platform/Display.hpp"
#include "../Platform/InputSubsystem.hpp"

#ifdef _DEBUG
	#include "../Resources/MaterialAsset.hpp"
#endif

namespace TUK
{
	namespace
	{
		/**
		 * @brief 장면에서 UI 렌더링에 사용할 마지막 활성 카메라를 찾습니다.
		 * @param[in] scene 카메라를 탐색할 장면
		 * @return 활성 UI 카메라 포인터
		 * @retval nullptr 사용 가능한 활성 카메라가 없는 경우
		 */
		const Camera* FindUICamera(const Scene* scene) noexcept
		{
			for (const Camera* camera : scene->GetCameras() | std::views::reverse)
			{
				const GameObject* owner = camera->GetOwner();
				const bool        isActiveCamera =
					camera->IsEnabled() && !camera->IsDestroyed() && owner->IsEnabled() && !owner->IsDestroyed();
				if (isActiveCamera)
				{
					return camera;
				}
			}

			return nullptr;
		}

		/**
		 * @brief 현재 마우스 커서 위치가 UI 버튼 사각형 영역 안에 있는지 판정합니다.
		 * @param[in] transform 버튼 UI의 변환 컴포넌트
		 * @param[in] camera 뷰포트와 시저 사각형을 제공하는 UI 카메라
		 * @param[in] cursor 클라이언트 좌표 기준 마우스 커서 위치
		 * @param[in] clientSize 디스플레이 클라이언트 영역 크기
		 * @return 마우스 커서가 버튼 영역 안에 있는지 여부
		 */
		bool HitTestButton(
			const Transform*     transform,
			const Camera*        camera,
			const Vector2D<I32>& cursor,
			const Vector2D<I32>& clientSize) noexcept
		{
			const auto& viewport = camera->GetViewport();
			const auto& scissor = camera->GetScissorRect();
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

	void ButtonUI::OnUpdate()
	{
		const GameObject* owner = GetOwner();
		const Scene*      scene = owner->GetScene();
		const auto        isActive = [this, owner, scene]()
		{
			return IsEnabled() && !IsDestroyed() && owner->IsEnabled() && !owner->IsDestroyed() && scene->IsEntered();
		};

		const InputSubsystem* input = App::GetInstance().GetSubsystem<InputSubsystem>();
		const InputProvider*  provider = input ? input->GetProvider() : nullptr;
		const Display*        display = input ? input->GetActiveDisplay() : nullptr;
		const Transform*      transform = owner->GetComponent<Transform>();
		const Camera*         camera = FindUICamera(scene);
		const bool hasPointerInput = provider && provider->HasMousePosition() && display && transform && camera;
		if (!hasPointerInput)
		{
			isPressed = false;
			if (std::exchange(isHovered, false))
			{
				onExit.Broadcast();
			}

			return;
		}

		const bool hoveredNow =
			HitTestButton(transform, camera, provider->GetMousePosition(), display->GetClientSize());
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

	void ButtonUI::OnDisable()
	{
		isPressed = false;
		if (std::exchange(isHovered, false) && !IsDestroyed())
		{
			onExit.Broadcast();
		}
	}

#ifdef _DEBUG
	void ButtonUI::OnPostRender(GPUCommandBuffer& commandBuffer)
	{
		if (!debugMaterial)
		{
			return;
		}

		const Transform* transform = GetOwner()->GetComponent<Transform>();
		if (!transform)
		{
			return;
		}

		const ObjectConstants objectConstants{ .world = transform->GetWorldMatrix() };
		if (auto result = commandBuffer.SetGraphicsConstants(objectConstants); !result)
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
		if (auto result = commandBuffer.SetGraphicsConstants(constants); !result)
		{
			return;
		}

		commandBuffer.SetGPUGraphicsPipelineState(debugMaterial->GetGraphicsPipelineState());
		commandBuffer.SetPrimitiveTopology(debugMaterial->GetPrimitive());
		constexpr U32 DEBUG_BORDER_VERTEX_COUNT = 5;
		commandBuffer.Draw(DEBUG_BORDER_VERTEX_COUNT);
	}
#endif
}
