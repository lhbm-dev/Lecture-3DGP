/**
 * @file
 * @brief 타이틀 화면 메뉴 표시, 로고 폭발 및 스테이지 선택 입력 처리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "TitleController.hpp"

#include <cmath>
#include <numbers>

#include "Framework/Framework.hpp"

#include "ExplodeParticle.hpp"

using namespace TUK;

void TitleController::SetTitleLogoObject(GameObject* newTitleLogoObject) noexcept
{
	titleLogoObject = newTitleLogoObject;
}

void TitleController::SetNameObject(GameObject* newNameObject) noexcept
{
	nameObject = newNameObject;
}

void TitleController::SetTutorialButtonObject(GameObject* newTutorialButtonObject) noexcept
{
	tutorialButtonObject = newTutorialButtonObject;
}

void TitleController::SetLevel1ButtonObject(GameObject* newLevel1ButtonObject) noexcept
{
	level1ButtonObject = newLevel1ButtonObject;
}

void TitleController::SetLevel2ButtonObject(GameObject* newLevel2ButtonObject) noexcept
{
	level2ButtonObject = newLevel2ButtonObject;
}

void TitleController::SetLevel3ButtonObject(GameObject* newLevel3ButtonObject) noexcept
{
	level3ButtonObject = newLevel3ButtonObject;
}

void TitleController::SetStartButtonObject(GameObject* newStartButtonObject) noexcept
{
	startButtonObject = newStartButtonObject;
}

void TitleController::SetEndButtonObject(GameObject* newEndButtonObject) noexcept
{
	endButtonObject = newEndButtonObject;
}

void TitleController::OnStart()
{
	HideMenuButtons();
}

void TitleController::OnUpdate()
{
	UpdateTitleLogoRotation();

	if (!InputSystem::GetInstance().IsButtonPressed(ButtonCode::LEFT))
	{
		return;
	}

	GameObject* const owner{ GetOwner() };
	Scene* const      scene{ owner != nullptr ? owner->GetScene() : nullptr };
	if (scene == nullptr)
	{
		return;
	}

	const std::span<Camera* const> cameras{ scene->GetCameras() };
	if (cameras.empty() || cameras.front() == nullptr)
	{
		return;
	}

	Vector3D rayOrigin{ Vector3D::GetZero() };
	Vector3D rayDirection{ Vector3D::GetForward() };
	cameras.front()->ScreenPointToRay(InputSystem::GetInstance().GetMousePosition(), rayOrigin, rayDirection);

	PhysicsSystem::RaycastHit hitInfo{};
	if (!PhysicsSystem::GetInstance().Raycast(rayOrigin, rayDirection, hitInfo))
	{
		return;
	}

	GameObject* const clickedObject{ hitInfo.gameObject };
	if (clickedObject == nullptr)
	{
		return;
	}

	if (!isMenuVisible)
	{
		if (clickedObject == titleLogoObject)
		{
			ExplodeTitleLogo();
			nameObject->SetActive(false);
			RevealMenuButtons();
		}

		return;
	}

	if (clickedObject == tutorialButtonObject)
	{
		SelectLevel(L"Level0", tutorialButtonObject);
		return;
	}

	if (clickedObject == level1ButtonObject)
	{
		SelectLevel(L"Level1", level1ButtonObject);
		return;
	}

	if (clickedObject == level2ButtonObject)
	{
		SelectLevel(L"Level2", level2ButtonObject);
		return;
	}

	if (clickedObject == level3ButtonObject)
	{
		SelectLevel(L"Level3", level3ButtonObject);
		return;
	}

	if (clickedObject == startButtonObject)
	{
		if (selectedSceneName.empty())
		{
			Logger::Info(L"Select a stage first.");
			return;
		}

		Logger::Info(L"Loading scene: {}", selectedSceneName);
		SceneSystem::GetInstance().LoadScene(selectedSceneName);
		return;
	}

	if (clickedObject == endButtonObject)
	{
		Logger::Info(L"Exiting game.");
		SceneSystem::GetInstance().RequestQuit();
	}
}

void TitleController::UpdateTitleLogoRotation()
{
	if (titleLogoObject == nullptr || titleLogoObject->IsDestroyed())
	{
		return;
	}

	Transform* const logoTransform{ titleLogoObject->GetComponent<Transform>() };
	if (logoTransform == nullptr)
	{
		return;
	}

	constexpr float  rotationSpeed{ 35.0f };
	const Quaternion rotationDelta{
		Quaternion::Euler(0.0f, rotationSpeed * TimeSystem::GetInstance().GetDeltaTime(), 0.0f)
	};
	logoTransform->SetLocalRotation(logoTransform->GetLocalRotation() * rotationDelta);
}

void TitleController::RevealMenuButtons()
{
	isMenuVisible = true;

	if (tutorialButtonObject != nullptr)
	{
		tutorialButtonObject->SetActive(true);
	}

	if (level1ButtonObject != nullptr)
	{
		level1ButtonObject->SetActive(true);
	}

	if (level2ButtonObject != nullptr)
	{
		level2ButtonObject->SetActive(true);
	}

	if (level3ButtonObject != nullptr)
	{
		level3ButtonObject->SetActive(true);
	}

	if (startButtonObject != nullptr)
	{
		startButtonObject->SetActive(true);
	}

	if (endButtonObject != nullptr)
	{
		endButtonObject->SetActive(true);
	}
}

void TitleController::HideMenuButtons()
{
	if (tutorialButtonObject != nullptr)
	{
		tutorialButtonObject->SetActive(false);
	}

	if (level1ButtonObject != nullptr)
	{
		level1ButtonObject->SetActive(false);
	}

	if (level2ButtonObject != nullptr)
	{
		level2ButtonObject->SetActive(false);
	}

	if (level3ButtonObject != nullptr)
	{
		level3ButtonObject->SetActive(false);
	}

	if (startButtonObject != nullptr)
	{
		startButtonObject->SetActive(false);
	}

	if (endButtonObject != nullptr)
	{
		endButtonObject->SetActive(false);
	}
}

void TitleController::ExplodeTitleLogo()
{
	if (titleLogoObject == nullptr)
	{
		return;
	}

	Scene* const     scene{ titleLogoObject->GetScene() };
	Transform* const logoTransform{ titleLogoObject->GetComponent<Transform>() };
	if (scene == nullptr || logoTransform == nullptr)
	{
		return;
	}

	ResourceSystem& resourceSystem{ ResourceSystem::GetInstance() };
	Mesh* const     particleMesh{ resourceSystem.GetResource<Mesh>(L"Resources/Meshes/Particle.bin") };
	Material* const particleMaterial{ resourceSystem.GetResource<Material>(
		L"Resources/Materials/ExplodeParticle.bin") };
	if (particleMesh == nullptr || particleMaterial == nullptr)
	{
		Logger::Warning(L"Title logo explosion particle resource not found.");
		scene->Destroy(titleLogoObject);
		titleLogoObject = nullptr;
		return;
	}

	Vector3D origin{ logoTransform->GetWorldPosition() };
	if (CubeCollider* const logoCollider{ titleLogoObject->GetComponent<CubeCollider>() }; logoCollider != nullptr)
	{
		logoCollider->UpdateVolume();
		const DirectX::BoundingOrientedBox& logoVolume{ logoCollider->GetVolume() };
		origin = Vector3D(logoVolume.Center.x, logoVolume.Center.y, logoVolume.Center.z);
	}

	std::uniform_real_distribution<float> speedDistribution(18.0f, 32.0f);
	std::uniform_real_distribution<float> upwardDistribution(8.0f, 18.0f);
	std::uniform_real_distribution<float> angleJitterDistribution(-0.25f, 0.25f);

	constexpr int particleCount{ 16 };
	for (int i{ 0 }; i < particleCount; ++i)
	{
		const float    angle{ (std::numbers::pi_v<float> * 2.0f * static_cast<float>(i) /
							   static_cast<float>(particleCount)) +
							  angleJitterDistribution(randomEngine) };
		const float    speed{ speedDistribution(randomEngine) };
		const Vector3D velocity{ std::cos(angle) * speed, upwardDistribution(randomEngine), std::sin(angle) * speed };

		GameObject* const particleObject{ scene->Instantiate(origin) };
		if (particleObject == nullptr)
		{
			continue;
		}

		particleObject->SetName(L"TitleLogoParticle");

		if (Transform* const particleTransform{ particleObject->GetComponent<Transform>() };
			particleTransform != nullptr)
		{
			particleTransform->SetLocalScale(Vector3D(2.5f, 2.5f, 2.5f));
			particleTransform->SetLocalRotation(Quaternion::Euler(0.0f, 180.0f, 0.0f));
		}

		MeshRenderer* const meshRenderer{ particleObject->AddComponent<MeshRenderer>() };
		meshRenderer->SetMesh(particleMesh);
		meshRenderer->SetMaterial(particleMaterial);

		ExplodeParticle* const particle{ particleObject->AddComponent<ExplodeParticle>() };
		particle->SetVelocity(velocity);
		particle->SetLifeTime(0.8f);
		particle->SetGravity(-22.0f);
	}

	scene->Destroy(titleLogoObject);
	titleLogoObject = nullptr;
}

void TitleController::SelectLevel(std::wstring_view sceneName, GameObject* buttonObject)
{
	ResourceSystem&      resourceSystem{ ResourceSystem::GetInstance() };
	AnimationClip* const normalAnimation{ resourceSystem.GetResource<AnimationClip>(
		L"Resources/Animations/Normal.bin") };
	AnimationClip* const selectedAnimation{ resourceSystem.GetResource<AnimationClip>(
		L"Resources/Animations/Selected.bin") };

	auto applyAnimation = [&](GameObject* object, bool isSelected) -> void
	{
		if (object == nullptr)
		{
			return;
		}

		if (!isSelected)
		{
			if (Transform* const transform{ object->GetComponent<Transform>() }; transform != nullptr)
			{
				transform->SetLocalRotation(Quaternion::GetIdentity());
			}
		}

		Animator* const animator{ object->GetComponent<Animator>() };
		if (animator == nullptr)
		{
			return;
		}

		animator->Play(isSelected ? selectedAnimation : normalAnimation, true);
	};

	applyAnimation(tutorialButtonObject, sceneName == L"Level0");
	applyAnimation(level1ButtonObject, sceneName == L"Level1");
	applyAnimation(level2ButtonObject, sceneName == L"Level2");
	applyAnimation(level3ButtonObject, sceneName == L"Level3");

	selectedSceneName = sceneName;
	Logger::Info(L"Selected stage: {}", selectedSceneName);
	(void)buttonObject;
}
