/**
 * @file
 * @brief 스테이지 선택 메뉴 화면의 마우스 피킹과 장면 전환 처리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "MenuSceneController.hpp"

#include "Framework/Framework.hpp"

using namespace TUK;

void MenuSceneController::OnUpdate(float deltaTime)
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

		if (hitObject != nullptr)
		{
			// Stage Day
			if (hitObject->GetName() == L"Day")
			{
				SceneSystem::GetInstance().LoadScene(L"Stage 1");
			}

			// Stage Night
			else if (hitObject->GetName() == L"Night")
			{
				SceneSystem::GetInstance().LoadScene(L"Stage 2");
			}
		}
	}
}

void MenuSceneController::SetCamera(Camera* newCamera) noexcept
{
	camera = newCamera;
}
