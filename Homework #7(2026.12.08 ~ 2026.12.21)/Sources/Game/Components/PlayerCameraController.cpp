/**
 * @file
 * @brief 플레이어 시점 추적과 조준 사용자 인터페이스 표시 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerCameraController.hpp"

#include <utility>
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 조준선 그리기에 바인딩할 GPU 텍스처 슬롯 배열.
	 */
	using TextureSlots = std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT>;

	/**
	 * @brief 트랜스폼과 소유 액터가 모두 파괴되지 않은 유효 상태인지 확인합니다.
	 * @param[in] candidate 검사할 트랜스폼
	 * @return 트랜스폼과 소유 액터가 모두 유효한지 여부
	 */
	[[nodiscard]] bool IsAliveTransform(const Transform* candidate) noexcept
	{
		return candidate && !candidate->IsDestroyed() && !candidate->GetOwner()->IsDestroyed();
	}

	/**
	 * @brief 조준 UI 불투명도를 표시 상태에 맞춰 갱신합니다.
	 * @param[in] context 현재 프레임 시간에 접근할 실행 컨텍스트
	 * @param[in] visible 표시가 필요한 상태이면 참
	 * @param[in,out] opacity 갱신할 불투명도
	 */
	void UpdateAimOpacity(const SystemContext& context, bool visible, F32& opacity)
	{
		const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
		ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

		constexpr F32 FADE_IN_TIME = 0.12f;
		constexpr F32 FADE_OUT_TIME = 0.18f;
		const F32     DELTA = time->GetUnscaledDeltaTime();
		const F32     FADE_STEP = visible ? DELTA / FADE_IN_TIME : -DELTA / FADE_OUT_TIME;
		opacity = Mathf::Clamp(opacity + FADE_STEP, 0.0f, 1.0f);
	}
}

void PlayerCameraController::OnStart(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	crosshairMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/ImageUI.tukmat");
	focusTexture = assets->LoadAsset<TextureAsset>("Content/Textures/EnemyTarget.dds");
}

void PlayerCameraController::OnUpdate(SystemContext& context)
{
	if (!IsAliveTransform(target))
	{
		SetFirstPerson(false);
		return;
	}

	const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	const InputProvider* provider = input->GetProvider();
	SetFirstPerson(provider && provider->IsMouseButtonHeld(ButtonCode::RIGHT));
}

void PlayerCameraController::OnLateUpdate(SystemContext& context)
{
	const bool BOOST_MOVED = std::exchange(movedWithBoost, false);
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32  DELTA_TIME = timeSubsystem->GetDeltaTime();
	const bool HAS_TARGET = IsAliveTransform(target);
	if (Camera* camera = GetComponent<Camera>())
	{
		constexpr F32 FADE_IN_TIME = 0.1f;
		const bool SHOW_BLUR = HAS_TARGET && BOOST_MOVED;
		const F32 STRENGTH = SHOW_BLUR
			? Mathf::Clamp(camera->GetEdgeBlurStrength() + DELTA_TIME / FADE_IN_TIME, 0.0f, 1.0f)
			: 0.0f;
		camera->SetEdgeBlurStrength(STRENGTH);
	}

	if (!HAS_TARGET)
	{
		return;
	}

	Transform* cameraTransform = GetTransform();
	if (cameraTransform == target)
	{
		return;
	}

	if (isFirstPerson)
	{
		const bool hasValidFirstPersonTarget =
			firstPersonTarget != cameraTransform && IsAliveTransform(firstPersonTarget);
		if (hasValidFirstPersonTarget)
		{
			cameraTransform->SetWorldPosition(firstPersonTarget->TransformPoint(firstPersonTargetOffset));
			cameraTransform->SetWorldRotation(firstPersonTarget->GetWorldRotation());
			return;
		}

		cameraTransform->SetWorldPosition(target->GetWorldPosition() + target->TransformDirection(firstPersonOffset));
		cameraTransform->SetWorldRotation(target->GetWorldRotation());
		return;
	}

	const Vector3D<F32>   offset = target->TransformDirection(Vector3D<F32>(0.0f, followHeight, -followDistance));
	const Vector3D<F32>   up = target->GetUp();
	const Vector3D<F32>   desiredPosition = target->GetWorldPosition() + offset;
	const Quaternion<F32> desiredRotation = Quaternion<F32>::LookRotation(-offset, up);

	if (shouldSnapToThirdPerson)
	{
		cameraTransform->SetWorldPosition(desiredPosition);
		cameraTransform->SetWorldRotation(desiredRotation);
		shouldSnapToThirdPerson = false;
		return;
	}

	const F32 t = Mathf::Clamp(smoothSpeed * DELTA_TIME, 0.0f, 1.0f);

	const Vector3D<F32> currentPosition = cameraTransform->GetWorldPosition();
	const Vector3D<F32> newPosition{ Mathf::Lerp(currentPosition.GetX(), desiredPosition.GetX(), t),
									 Mathf::Lerp(currentPosition.GetY(), desiredPosition.GetY(), t),
									 Mathf::Lerp(currentPosition.GetZ(), desiredPosition.GetZ(), t) };

	const Quaternion<F32> newRotation = Quaternion<F32>::Slerp(cameraTransform->GetWorldRotation(), desiredRotation, t);
	cameraTransform->SetWorldPosition(newPosition);
	cameraTransform->SetWorldRotation(newRotation);
}

void PlayerCameraController::SetCrosshairTexture(const TextureAsset* value) noexcept
{
	crosshairTexture = value;
}

void PlayerCameraController::NotifyBoostMovement() noexcept
{
	movedWithBoost = true;
}

void PlayerCameraController::OnPostRender(SystemContext& context)
{
	if (!crosshairTexture || !crosshairMaterial)
	{
		return;
	}

	UpdateAimOpacity(context, isFirstPerson && IsAliveTransform(target), crosshairOpacity);
	if (crosshairOpacity <= 0.0f)
	{
		return;
	}

	RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
	ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

	GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
	const D3D12_RECT& bounds = commandBuffer.GetActiveTargetBounds();
	const F32         width = static_cast<F32>(bounds.right - bounds.left);
	const F32         height = static_cast<F32>(bounds.bottom - bounds.top);
	if (width <= 0.0f || height <= 0.0f)
	{
		return;
	}

	const CD3DX12_VIEWPORT viewport(static_cast<F32>(bounds.left), static_cast<F32>(bounds.top), width, height);
	commandBuffer.SetViewport(viewport);
	commandBuffer.SetScissorRect(bounds);

	DrawAimTexture(commandBuffer, crosshairTexture, {}, CROSSHAIR_SIZE, crosshairOpacity);
}

void PlayerCameraController::DrawFocusMarker(
	SystemContext& context,
	const Camera* camera,
	const Vector3D<F32>* worldPosition)
{
	if (!focusTexture || !crosshairMaterial)
	{
		return;
	}

	if (worldPosition)
	{
		const Matrix4x4<F32> VIEW_PROJECTION = camera->GetViewMatrix() * camera->GetProjectionMatrix();
		const Vector4D<F32>  POINT{ worldPosition->GetX(), worldPosition->GetY(), worldPosition->GetZ(), 1.0f };
		const F32           X = POINT.Dot(VIEW_PROJECTION.GetColumn(0));
		const F32           Y = POINT.Dot(VIEW_PROJECTION.GetColumn(1));
		const F32           Z = POINT.Dot(VIEW_PROJECTION.GetColumn(2));
		const F32           W = POINT.Dot(VIEW_PROJECTION.GetColumn(3));

		const bool IS_VISIBLE = W > Mathf::EPSILON && X >= -W && X <= W && Y >= -W && Y <= W && Z >= 0.0f && Z <= W;
		if (!IS_VISIBLE)
		{
			focusMarkerOpacity = 0.0f;
			return;
		}

		focusMarkerOffset = Vector2D<F32>{ X / W, -Y / W };
	}

	UpdateAimOpacity(context, worldPosition != nullptr, focusMarkerOpacity);
	if (focusMarkerOpacity <= 0.0f)
	{
		return;
	}

	RenderSubsystem* render = context.GetEngineSubsystem<RenderSubsystem>();
	if (!render)
	{
		return;
	}

	GPUCommandBuffer& commands = render->GetGPUCommandBuffer();
	const D3D12_VIEWPORT& VIEWPORT = commands.GetActiveViewport();
	const Vector2D<F32> PIXEL_OFFSET{
		focusMarkerOffset.GetX() * VIEWPORT.Width * 0.5f,
		focusMarkerOffset.GetY() * VIEWPORT.Height * 0.5f
	};

	constexpr F32 FOCUS_SIZE = 64.0f;
	DrawAimTexture(commands, focusTexture, PIXEL_OFFSET, FOCUS_SIZE, focusMarkerOpacity);
}

void PlayerCameraController::DrawAimTexture(
	GPUCommandBuffer& commands,
	const TextureAsset* texture,
	const Vector2D<F32>& pixelOffset,
	F32 size,
	F32 opacity) const
{
	const D3D12_VIEWPORT& VIEWPORT = commands.GetActiveViewport();
	if (VIEWPORT.Width <= 0.0f || VIEWPORT.Height <= 0.0f ||
		commands.GetActiveTargetFormat() != crosshairMaterial->GetTargetFormat())
	{
		return;
	}

	const ObjectConstants OBJECT_CONSTANTS{
		.world = Matrix4x4<F32>::Scale({ size, size, 1.0f }) *
			Matrix4x4<F32>::Translate({ pixelOffset.GetX(), pixelOffset.GetY(), 0.0f })
	};
	const ImageUIConstants UI_CONSTANTS{
		.viewportSize = { VIEWPORT.Width, VIEWPORT.Height },
		.color = ColorRGBA<F32>{ 1.0f, 1.0f, 1.0f, opacity }
	};
	const TextureSlots TEXTURES{ &texture->GetGPUTexture2D() };

	const auto bound = commands.SetGraphicsConstants(OBJECT_CONSTANTS)
						   .and_then(
							   [&]()
							   {
								   return commands.SetGraphicsConstants(UI_CONSTANTS);
							   })
						   .and_then(
							   [&]()
							   {
								   return commands.BindTextures(TEXTURES);
							   });
	if (!bound)
	{
		LOG_ERROR("조준선 렌더링 상태를 바인딩하지 못했습니다: {}", bound.error());
		return;
	}

	commands.SetGPUGraphicsPipeline(crosshairMaterial->GetGPUGraphicsPipeline());
	commands.SetPrimitiveTopology(crosshairMaterial->GetPrimitive());

	constexpr U32 CROSSHAIR_VERTEX_COUNT = 4;
	commands.Draw(CROSSHAIR_VERTEX_COUNT);
}
