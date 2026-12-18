/**
 * @file
 * @brief 지형 메시, 머티리얼, 충돌체와 데칼 투영기를 OnStart에서 초기화하는 파생 액터를 선언합니다.
 */

#pragma once

#include <filesystem>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

/**
 * @class TerrainActor
 * @brief Terrain, MeshRenderer 및 선택적 TerrainCollider·DecalProjector를 OnStart에서 초기화하는 지형 액터입니다.
 */
class TerrainActor final : public TUK::Actor
{
public:
	using TUK::Actor::Actor;

	/**
	 * @brief 첫 갱신 직전에 지형 에셋, 머티리얼, 충돌체와 데칼 투영기를 초기화합니다.
	 * @param[in,out] context 에셋 서브시스템에 접근할 시스템 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

	/**
	 * @brief 내장 Terrain 컴포넌트를 반환하며 없으면 생성해 부착합니다.
	 * @return Terrain 컴포넌트 포인터
	 */
	[[nodiscard]] TUK::Terrain* GetTerrain();

	/**
	 * @brief 내장 MeshRenderer 컴포넌트를 반환하며 없으면 생성해 부착합니다.
	 * @return MeshRenderer 컴포넌트 포인터
	 */
	[[nodiscard]] TUK::MeshRenderer* GetMeshRenderer();

	/**
	 * @brief 지형 에셋을 직접 설정합니다.
	 * @param[in] value 지형 에셋 포인터
	 */
	void SetTerrainAsset(const TUK::TerrainAsset* value) noexcept;

	/**
	 * @brief OnStart에서 불러올 지형 에셋 경로를 설정합니다.
	 * @param[in] path 지형 에셋 경로
	 */
	void SetTerrainPath(std::filesystem::path path);

	/**
	 * @brief OnStart에서 불러올 지형 머티리얼 경로를 설정합니다.
	 * @param[in] path 지형 머티리얼 경로
	 */
	void SetMaterialPath(std::filesystem::path path);

	/**
	 * @brief OnStart에서 불러올 지형 데칼 머티리얼 경로를 설정합니다.
	 * @param[in] path 데칼 머티리얼 경로
	 */
	void SetDecalMaterialPath(std::filesystem::path path);

	/**
	 * @brief 지형 충돌체와 데칼 투영기를 함께 부착할지 설정합니다.
	 * @param[in] value 충돌체와 데칼 투영기를 사용하려면 참
	 */
	void SetColliderEnabled(bool value) noexcept;

private:
	/**
	 * @brief 직접 지정된 지형 에셋.
	 */
	const TUK::TerrainAsset* terrainAsset = nullptr;

	/**
	 * @brief OnStart에서 불러올 지형 에셋 경로.
	 */
	std::filesystem::path terrainPath;

	/**
	 * @brief OnStart에서 불러올 지형 머티리얼 경로.
	 */
	std::filesystem::path materialPath;

	/**
	 * @brief OnStart에서 불러올 지형 데칼 머티리얼 경로.
	 */
	std::filesystem::path decalMaterialPath = "Content/Materials/TerrainDecal.tukmat";

	/**
	 * @brief 지형 충돌체와 데칼 투영기 활성화 여부.
	 */
	bool colliderEnabled = true;
};
