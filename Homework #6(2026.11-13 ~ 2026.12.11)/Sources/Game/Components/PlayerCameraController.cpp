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
}

void PlayerCameraController::OnStart(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	crosshairTexture = assets->LoadAsset<TextureAsset>("Content/Textures/Crosshairs/Outline/crosshair-010.dds");
	crosshairMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/ImageUI.tukmat");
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

void PlayerCameraController::NotifyBoostMovement() noexcept
{
	movedWithBoost = true;
}

void PlayerCameraController::OnPostRender(SystemContext& context)
{
	if (!isFirstPerson)
	{
		return;
	}

	if (!target || !crosshairTexture || !crosshairMaterial)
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

	const ObjectConstants  objectConstants{ .world = Matrix4x4<F32>::Scale({ CROSSHAIR_SIZE, CROSSHAIR_SIZE, 1.0f }) };
	const ImageUIConstants uiConstants{ .viewportSize = { width, height }, .color = ColorRGBA<F32>::GetWhite() };
	const TextureSlots     textures{ &crosshairTexture->GetGPUTexture2D() };

	const auto bound = commandBuffer.SetGraphicsConstants(objectConstants)
						   .and_then(
							   [&]()
							   {
								   return commandBuffer.SetGraphicsConstants(uiConstants);
							   })
						   .and_then(
							   [&]()
							   {
								   return commandBuffer.BindTextures(textures);
							   });
	if (!bound)
	{
		LOG_ERROR("조준선 렌더링 상태를 바인딩하지 못했습니다: {}", bound.error());
		return;
	}

	commandBuffer.SetGPUGraphicsPipeline(crosshairMaterial->GetGPUGraphicsPipeline());
	commandBuffer.SetPrimitiveTopology(crosshairMaterial->GetPrimitive());

	constexpr U32 CROSSHAIR_VERTEX_COUNT = 4;
	commandBuffer.Draw(CROSSHAIR_VERTEX_COUNT);
}
