/**
 * @file
 * @brief 디스플레이 크기에 맞춘 카메라 컴포넌트를 OnStart에서 초기화하는 파생 액터 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "CameraActor.hpp"

#include "Framework/Platform.hpp"

#include "../Components/PlayerCameraController.hpp"

using namespace TUK;

void CameraActor::OnStart(SystemContext& context)
{
	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	ASSERT_FMT(display, "{}", missingDisplayMessage);

	const Vector2D<I32> clientSize = display->GetClientSize();
	SetTag("Main Camera");

	Camera* camera = GetCamera();
	camera->SetViewport(
		CD3DX12_VIEWPORT(0.0f, 0.0f, static_cast<F32>(clientSize.GetX()), static_cast<F32>(clientSize.GetY())));
	camera->SetScissorRect(CD3DX12_RECT(0, 0, clientSize.GetX(), clientSize.GetY()));
	camera->SetClearColor(clearColor);
	if (fieldOfView > 0.0f)
	{
		camera->SetFieldOfView(fieldOfView);
	}

	if (farPlane > 0.0f)
	{
		camera->SetFarPlane(farPlane);
	}

	if (isPlayerCamera)
	{
		InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
		ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

		input->SetCursorBoundary(context, D3D12_RECT{ 0, 0, clientSize.GetX(), clientSize.GetY() });
		input->EnableCursorBlock(context, true);
		static_cast<void>(GetPlayerCameraController());
	}
}

Camera* CameraActor::GetCamera()
{
	if (Camera* existing = GetComponent<Camera>())
	{
		return existing;
	}

	return AddComponent<Camera>();
}

PlayerCameraController* CameraActor::GetPlayerCameraController()
{
	if (PlayerCameraController* existing = GetComponent<PlayerCameraController>())
	{
		return existing;
	}

	return AddComponent<PlayerCameraController>();
}

void CameraActor::SetClearColor(const ColorRGBA<F32>& value) noexcept
{
	clearColor = value;
	if (Camera* existing = GetComponent<Camera>())
	{
		existing->SetClearColor(value);
	}
}

void CameraActor::SetFieldOfView(F32 value) noexcept
{
	fieldOfView = value;
	if (value > 0.0f)
	{
		if (Camera* existing = GetComponent<Camera>())
		{
			existing->SetFieldOfView(value);
		}
	}
}

void CameraActor::SetFarPlane(F32 value) noexcept
{
	farPlane = value;
	if (value > 0.0f)
	{
		if (Camera* existing = GetComponent<Camera>())
		{
			existing->SetFarPlane(value);
		}
	}
}

void CameraActor::SetPlayerCameraEnabled(bool value) noexcept
{
	isPlayerCamera = value;
}

void CameraActor::SetMissingDisplayMessage(std::string_view value)
{
	missingDisplayMessage = value;
}
