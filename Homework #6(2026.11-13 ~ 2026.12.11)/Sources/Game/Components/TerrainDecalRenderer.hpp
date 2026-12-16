/**
 * @file
 * @brief 지형 위의 데칼을 생성하고 합성하는 인터페이스를 선언합니다.
 */

#pragma once

#include <array>
#include <optional>
#include <vector>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"

namespace TUK
{
	class TextureAsset;
}

/**
 * @class TerrainDecalRenderer
 * @brief 지형의 궤도 자국과 그을음을 생성한 순서대로 합성합니다.
 */
class TerrainDecalRenderer final : public TUK::ComponentBase
{
public:
	using ComponentBase::ComponentBase;

	/**
	 * @brief 지정한 월드 위치의 지형 표면에 그을음을 추가합니다.
	 * @param[in] position 그을음 중심의 월드 위치
	 * @param[in] size 그을음 한 변의 길이
	 */
	void AddScorchMark(const TUK::Vector3D<TUK::F32>& position, TUK::F32 size);

	/**
	 * @brief 지정한 위치와 진행 방향에 맞춰 궤도 자국을 추가합니다.
	 * @param[in] center 궤도 자국 중심의 월드 위치
	 * @param[in] direction 정규화된 수평 진행 방향
	 * @param[in] width 궤도 자국 폭
	 * @param[in] length 궤도 자국 길이
	 */
	void AddTreadMark(
		const TUK::Vector3D<TUK::F32>& center,
		const TUK::Vector3D<TUK::F32>& direction,
		TUK::F32                      width,
		TUK::F32                      length);

	/**
	 * @brief 첫 갱신에 앞서 지형 데칼 렌더링 자원을 준비할 때 호출됩니다.
	 * @param[in,out] context 에셋과 그래픽 장치에 접근할 시스템 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

	/**
	 * @brief 장면을 그리기 전에 새 자국을 누적할 때 호출됩니다.
	 * @param[in,out] context 렌더링 명령과 그래픽 장치에 접근할 시스템 컨텍스트
	 */
	void OnPreRender(TUK::SystemContext& context) override;

	/**
	 * @brief 해당 컴포넌트가 비활성화될 때 호출됩니다.
	 */
	void OnDisable(TUK::SystemContext&) override;

private:
	/**
	 * @enum DecalKind
	 * @brief 지형 데칼의 원본 텍스처 슬롯을 정의합니다.
	 */
	enum class DecalKind : TUK::U32
	{
		/**
		 * @brief 궤도 자국을 의미합니다.
		 */
		TREAD = 0,

		/**
		 * @brief 지면 그을음을 의미합니다.
		 */
		SCORCH = 1
	};

	/**
	 * @struct DecalVertex
	 * @brief 지형 데칼을 그리는 정점의 입력 데이터를 정의합니다.
	 */
	struct DecalVertex
	{
		/**
		 * @brief 여백을 포함한 타일 안에서 정규화한 누적 텍스처 좌표.
		 */
		TUK::Vector2D<TUK::F32> terrainUV{};

		/**
		 * @brief 자국 이미지의 샘플링 좌표.
		 */
		TUK::Vector2D<TUK::F32> uv{};

		/**
		 * @brief 사용 중인 데칼 텍스처의 슬롯 번호.
		 */
		TUK::U32 textureIndex = 0;
	};

	/**
	 * @struct TileGroup
	 * @brief 여러 데칼 타일을 담는 텍스처 배열과 레이어별 렌더 타깃 뷰를 정의합니다.
	 */
	struct TileGroup
	{
		/**
		 * @brief 타일의 누적 색상과 알파를 보관하는 텍스처 배열.
		 */
		TUK::GPUTexture2D texture;

		/**
		 * @brief 배열 레이어별 렌더 타깃 뷰를 보관하는 디스크립터 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> renderTargets;
	};

	/**
	 * @brief 여백을 포함하여 자국이 닿는 타일마다 그릴 사각형을 추가합니다.
	 * @param[in] kind 데칼 유형
	 * @param[in] terrain 수평 범위를 조회할 지형
	 * @param[in] center 자국 중심의 지형 로컬 위치
	 * @param[in] localRight 자국의 전체 폭을 나타내는 로컬 벡터
	 * @param[in] localForward 자국의 전체 길이를 나타내는 로컬 벡터
	 */
	void AddDecal(
		DecalKind                     kind,
		const TUK::Terrain&           terrain,
		const TUK::Vector3D<TUK::F32>& center,
		const TUK::Vector3D<TUK::F32>& localRight,
		const TUK::Vector3D<TUK::F32>& localForward);

	/**
	 * @brief 갱신할 타일에 아직 저장 공간이 없으면 배열의 레이어를 배정합니다.
	 * @param[in] device 필요할 때 텍스처 배열을 만들 장치
	 * @return 대기 중인 타일에 모두 레이어를 배정했으면 참
	 */
	[[nodiscard]] bool AssignPendingTiles(const TUK::GPUDevice& device);

	/**
	 * @brief 타일을 저장할 텍스처 배열과 레이어별 렌더 타깃 뷰를 생성합니다.
	 * @param[in] device 텍스처와 디스크립터를 생성할 장치
	 * @param[in] group 새로 생성할 배열 번호
	 * @return 배열과 렌더 타깃 뷰를 모두 생성했으면 참
	 */
	[[nodiscard]] bool CreateTileGroup(const TUK::GPUDevice& device, TUK::U32 group);

	/**
	 * @brief 논리 타일별로 아직 누적하지 않은 사각형 정점.
	 */
	std::array<std::vector<DecalVertex>, TUK::TerrainDecalResources::TILE_COUNT> pendingTiles;

	/**
	 * @brief 이번 갱신에 자국을 그려야 하는 논리 타일의 번호.
	 */
	std::vector<TUK::U32> pendingTileIndices;

	/**
	 * @brief GPU에 한 번에 올리기 위해 타일별 정점을 연속 배치하는 공간.
	 */
	std::vector<DecalVertex> drawVertices;

	/**
	 * @brief 노출할 배열 레이어를 1부터 세는 논리 타일 조회표. 빈 타일은 0.
	 */
	std::array<TUK::U32, TUK::TerrainDecalResources::TILE_COUNT> tileLookup{};

	/**
	 * @brief 지금까지 배정한 타일 수.
	 */
	TUK::U32 allocatedTileCount = 0;

	/**
	 * @brief 렌더 타깃을 지우고 자국을 그린 타일 수.
	 */
	TUK::U32 initializedTileCount = 0;

	/**
	 * @brief 궤도 자국의 색상과 투명도를 제공하는 텍스처.
	 */
	const TUK::TextureAsset* treadTexture = nullptr;

	/**
	 * @brief 지면 그을음의 색상과 투명도를 제공하는 텍스처.
	 */
	const TUK::TextureAsset* scorchTexture = nullptr;

	/**
	 * @brief 새 자국 사각형을 누적 텍스처에 합성하는 그래픽 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> pipeline;

	/**
	 * @brief 이번 갱신에 추가할 데칼 정점을 전달하는 업로드 버퍼.
	 */
	std::optional<TUK::GPUBuffer> vertexBuffer;

	/**
	 * @brief 타일의 저장 공간을 제공하는 텍스처 배열과 렌더 타깃 뷰.
	 */
	std::array<std::optional<TileGroup>, TUK::TerrainDecalResources::MAX_GROUPS> tileGroups;

	/**
	 * @brief 픽셀 셰이더에 연결할 배열의 참조 목록.
	 */
	std::array<const TUK::GPUTexture2D*, TUK::TerrainDecalResources::MAX_GROUPS> groupTextures{};

	/**
	 * @brief 논리 타일마다 저장 위치를 조회할 GPU 버퍼.
	 */
	std::optional<TUK::GPUBuffer> lookupBuffer;

	/**
	 * @brief 지형 렌더러에 전달할 타일 리소스 참조.
	 */
	TUK::TerrainDecalResources decalResources;
};
