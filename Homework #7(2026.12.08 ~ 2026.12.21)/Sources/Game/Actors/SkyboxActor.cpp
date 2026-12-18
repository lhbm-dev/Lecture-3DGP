/**
 * @file
 * @brief 큐브맵 스카이박스 렌더러와 선택적 자동 회전을 OnStart에서 초기화하는 파생 액터 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "SkyboxActor.hpp"

#include <utility>

#include "../Components/AutoRotateComponent.hpp"

using namespace TUK;

void SkyboxActor::OnStart(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	SetTag("Skybox");
	GetTransform()->SetLocalPosition(Vector3D<F32>::GetZero());
	GetTransform()->SetLocalRotation(Quaternion<F32>::Euler(initialPitch, initialYaw, 0.0f));

	SkyboxRenderer* renderer = GetSkyboxRenderer();
	if (!cubemapPath.empty())
	{
		renderer->SetCubemap(assets->LoadAsset<CubemapAsset>(cubemapPath));
	}

	if (!materialPath.empty())
	{
		renderer->SetMaterial(assets->LoadAsset<MaterialAsset>(materialPath));
	}

	if (yawSpeed != 0.0f)
	{
		AutoRotateComponent* rotator = GetComponent<AutoRotateComponent>();
		if (!rotator)
		{
			rotator = AddComponent<AutoRotateComponent>();
		}

		rotator->SetEulerAngles(Vector3D<F32>(initialPitch, initialYaw, 0.0f));
		rotator->SetAngularVelocity(Vector3D<F32>(0.0f, yawSpeed, 0.0f));
		rotator->SetUseUnscaledTime(useUnscaledTime);
	}
}

SkyboxRenderer* SkyboxActor::GetSkyboxRenderer()
{
	if (SkyboxRenderer* existing = GetComponent<SkyboxRenderer>())
	{
		return existing;
	}

	return AddComponent<SkyboxRenderer>();
}

void SkyboxActor::SetCubemapPath(std::filesystem::path path)
{
	cubemapPath = std::move(path);
}

void SkyboxActor::SetMaterialPath(std::filesystem::path path)
{
	materialPath = std::move(path);
}

void SkyboxActor::SetInitialYaw(F32 value) noexcept
{
	initialYaw = value;
	GetTransform()->SetLocalRotation(Quaternion<F32>::Euler(initialPitch, initialYaw, 0.0f));
}

void SkyboxActor::SetInitialPitch(F32 value) noexcept
{
	initialPitch = value;
	GetTransform()->SetLocalRotation(Quaternion<F32>::Euler(initialPitch, initialYaw, 0.0f));
}

void SkyboxActor::SetYawSpeed(F32 value) noexcept
{
	yawSpeed = value;
}

void SkyboxActor::SetUseUnscaledTime(bool value) noexcept
{
	useUnscaledTime = value;
}
