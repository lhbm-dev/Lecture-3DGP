/**
 * @file
 * @brief 타이틀 화면의 시작 버튼 클릭 감지와 메뉴 장면 전환을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TitleSceneController.hpp"

#include "Framework/Framework.hpp"

using namespace TUK;

void TitleSceneController::OnUpdate(float deltaTime)
{
	if (InputSystem::GetInstance().IsButtonPressed(ButtonCode::LEFT))
	{
		const Vector2D mousePos{ InputSystem::GetInstance().GetMousePosition() };
		Vector3D       rayOrigin{ Vector3D::GetZero() };
		Vector3D       rayDir{ Vector3D::GetForward() };

		if (camera != nullptr)
		{
			camera->ScreenPointToRay(mousePos, rayOrigin, rayDir);
		}

		float             distance{ 0.0f };
		GameObject* const hitObject{ PhysicsSystem::GetInstance().Raycast(rayOrigin, rayDir, &distance) };

		if (hitObject != nullptr && hitObject->GetName() == L"Start Button")
		{
			SceneSystem::GetInstance().LoadScene(L"Menu Scene");
		}
	}
}

void TitleSceneController::SetCamera(Camera* newCamera) noexcept
{
	camera = newCamera;
}
