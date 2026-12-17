/**
 * @file
 * @brief 지형 표면에 데칼을 투영하고 타일 텍스처로 합성하는 인터페이스를 선언합니다.
 */

#pragma once

#include <array>
#include <expected>
#include <optional>
#include <string>
#include <vector>

#include <directx/d3d12.h>
#include <wrl/client.h>

#include "../Actors/ComponentBase.hpp"

#include "../Core/Types.hpp"

#include "../Math/Vector3D.hpp"
#include "../Math/Vector4D.hpp"

#include "GPUBuffer.hpp"
#include "GPUCommandBuffer.hpp"
#include "GPUGraphicsPipeline.hpp"
#include "GPUTexture2D.hpp"
#include "MeshVertex.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;
	class MaterialAsset;
	class Terrain;
	class TextureAsset;
	struct Ray;

	/**
	 * @class DecalProjector
	 * @brief 지형 표면에 임의의 데칼 텍스처를 생성한 순서대로 투영·합성하는 기능을 제공합니다.
	 */
	class DecalProjector final : public ComponentBase
	{
	public:
		/**
		 * @brief 기본 메시 표면 데칼 크기.
		 */
		static constexpr F32 DEFAULT_MESH_DECAL_SIZE = 1.45f;

		using ComponentBase::ComponentBase;

		/**
		 * @brief 광선과 교차한 대상의 메시 표면에 데칼을 투영합니다.
		 * @param[in,out] context 셰이더와 그래픽 장치에 접근할 시스템 컨텍스트
		 * @param[in,out] target 데칼을 투영할 대상 액터
		 * @param[in] ray 표면 교차를 검사할 광선
		 * @param[in] texture 투영할 데칼 텍스처
		 * @param[in] decalSize 월드 단위 데칼 크기
		 */
		void ProjectOnMesh(
			SystemContext&      context,
			Actor*              target,
			const Ray&          ray,
			const TextureAsset* texture,
			F32                 decalSize = DEFAULT_MESH_DECAL_SIZE);

		/**
		 * @brief 카메라 기준 직교 투영 축으로 대상 메시 계층 표면에 데칼을 투영합니다.
		 * @param[in,out] context 셰이더와 그래픽 장치에 접근할 시스템 컨텍스트
		 * @param[in,out] target 데칼을 투영할 루트 액터
		 * @param[in] worldCenter 투영 중심의 월드 좌표
		 * @param[in] cameraRight 카메라의 월드 오른쪽 단위 벡터
		 * @param[in] cameraUp 카메라의 월드 위쪽 단위 벡터
		 * @param[in] cameraForward 카메라의 월드 시선 방향 단위 벡터
		 * @param[in] texture 투영할 데칼 텍스처
		 * @param[in] decalSize 월드 단위 데칼 크기
		 */
		void ProjectOnMeshOrthographic(
			SystemContext&       context,
			Actor*               target,
			const Vector3D<F32>& worldCenter,
			const Vector3D<F32>& cameraRight,
			const Vector3D<F32>& cameraUp,
			const Vector3D<F32>& cameraForward,
			const TextureAsset*  texture,
			F32                  decalSize = DEFAULT_MESH_DECAL_SIZE);

		/**
		 * @brief 데칼 합성에 사용하는 머티리얼을 반환합니다.
		 * @return 연결된 머티리얼 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 데칼 합성에 사용할 머티리얼을 설정합니다.
		 * @param[in] value 새로 연결할 머티리얼 포인터
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 지정한 월드 위치의 지형 표면에 정사각형 데칼을 투영합니다.
		 * @param[in] texture 투영할 데칼 텍스처
		 * @param[in] center 데칼 중심의 월드 위치
		 * @param[in] size 데칼 한 변의 길이
		 */
		void Project(const TextureAsset* texture, const Vector3D<F32>& center, F32 size);

		/**
		 * @brief 지정한 월드 위치와 진행 방향에 맞춰 직사각형 데칼을 투영합니다.
		 * @param[in] texture 투영할 데칼 텍스처
		 * @param[in] center 데칼 중심의 월드 위치
		 * @param[in] direction 정규화된 수평 진행 방향
		 * @param[in] width 데칼 폭
		 * @param[in] length 데칼 길이
		 */
		void Project(
			const TextureAsset* texture,
			const Vector3D<F32>& center,
			const Vector3D<F32>& direction,
			F32 width,
			F32 length);

		/**
		 * @brief 첫 갱신에 앞서 지형 데칼 타일 조회 버퍼를 준비할 때 호출됩니다.
		 * @param[in,out] context 그래픽 장치에 접근할 시스템 컨텍스트
		 */
		void OnStart(SystemContext& context) override;

		/**
		 * @brief 장면을 그리기 전에 새 자국을 누적할 때 호출됩니다.
		 * @param[in,out] context 렌더링 명령과 그래픽 장치에 접근할 시스템 컨텍스트
		 */
		void OnPreRender(SystemContext& context) override;

		/**
		 * @brief 소유 메시 표면에 투영된 데칼을 렌더링할 때 호출됩니다.
		 * @param[in,out] context 렌더링 명령 버퍼에 접근할 시스템 컨텍스트
		 */
		void OnRender(SystemContext& context) override;

		/**
		 * @brief 해당 컴포넌트가 비활성화될 때 호출됩니다.
		 */
		void OnDisable(SystemContext&) override;

	private:
		/**
		 * @brief 메시 하나에 유지할 최대 데칼 수.
		 */
		static constexpr U32 MAX_MESH_DECALS = 4;

		/**
		 * @struct MeshDecal
		 * @brief 메시 로컬 공간에서 데칼을 투영할 위치와 축을 정의합니다.
		 */
		struct MeshDecal final
		{
			/**
			 * @brief 데칼 중심의 메시 로컬 위치.
			 */
			Vector4D<F32> center{};

			/**
			 * @brief 가로 투영축과 로컬 너비의 역수.
			 */
			Vector4D<F32> horizontal{};

			/**
			 * @brief 세로 투영축과 로컬 높이의 역수.
			 */
			Vector4D<F32> vertical{};

			/**
			 * @brief 투영 표면의 법선과 로컬 투영 깊이의 절반.
			 */
			Vector4D<F32> normalDepth{};
		};
		/**
		 * @struct PendingBatch
		 * @brief 같은 텍스처를 사용하는 연속된 데칼 정점 구간을 정의합니다.
		 */
		struct PendingBatch final
		{
			/**
			 * @brief 해당 정점 구간에 바인딩할 데칼 텍스처.
			 */
			const TextureAsset* texture = nullptr;

			/**
			 * @brief 해당 구간에서 그릴 정점 수.
			 */
			U32 vertexCount = 0;
		};

		/**
		 * @struct PendingTile
		 * @brief 단일 논리 타일에 누적 대기 중인 데칼 정점과 텍스처 배치를 정의합니다.
		 */
		struct PendingTile final
		{
			/**
			 * @brief 해당 타일에 그릴 데칼 정점 목록.
			 */
			std::vector<MeshVertex> vertices;

			/**
			 * @brief 정점 순서에 대응하는 텍스처별 그리기 배치 목록.
			 */
			std::vector<PendingBatch> batches;
		};

		/**
		 * @struct TileGroup
		 * @brief 여러 데칼 타일을 담는 텍스처 배열과 레이어별 렌더 타깃 뷰를 정의합니다.
		 */
		struct TileGroup final
		{
			/**
			 * @brief 타일의 누적 색상과 알파를 보관하는 텍스처 배열.
			 */
			GPUTexture2D texture;

			/**
			 * @brief 배열 레이어별 렌더 타깃 뷰를 보관하는 디스크립터 힙.
			 */
			Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> renderTargets;
		};

		/**
		 * @brief 여백을 포함하여 데칼이 닿는 타일마다 그릴 사각형을 추가합니다.
		 * @param[in] texture 투영할 데칼 텍스처
		 * @param[in] terrain 수평 범위를 조회할 지형
		 * @param[in] center 데칼 중심의 지형 로컬 위치
		 * @param[in] localRight 데칼의 전체 폭을 나타내는 로컬 벡터
		 * @param[in] localForward 데칼의 전체 길이를 나타내는 로컬 벡터
		 */
		void AddDecal(
			const TextureAsset* texture,
			const Terrain& terrain,
			const Vector3D<F32>& center,
			const Vector3D<F32>& localRight,
			const Vector3D<F32>& localForward);

		/**
		 * @brief 갱신할 타일에 아직 저장 공간이 없으면 배열의 레이어를 배정합니다.
		 * @param[in] device 필요할 때 텍스처 배열을 만들 장치
		 * @return 대기 중인 타일에 모두 레이어를 배정했으면 참
		 */
		[[nodiscard]] bool AssignPendingTiles(const GPUDevice& device);

		/**
		 * @brief 메시 데칼 파이프라인이 없으면 생성해 반환합니다.
		 * @param[in,out] context 에셋과 렌더링 서브시스템에 접근할 시스템 컨텍스트
		 * @return 사용 가능한 메시 데칼 파이프라인, 실패하면 널 값
		 */
		[[nodiscard]] const GPUGraphicsPipeline* EnsureMeshDecalPipeline(SystemContext& context);

		/**
		 * @brief 지정한 액터와 하위 계층의 메시 표면에 직교 투영 데칼을 재귀적으로 기록합니다.
		 * @param[in,out] current 검사할 현재 액터
		 * @param[in] worldCenter 투영 중심의 월드 좌표
		 * @param[in] cameraRight 카메라의 월드 오른쪽 단위 벡터
		 * @param[in] cameraUp 카메라의 월드 위쪽 단위 벡터
		 * @param[in] cameraForward 카메라의 월드 시선 방향 단위 벡터
		 * @param[in] texture 투영할 데칼 텍스처
		 * @param[in] pipeline 메시 데칼 렌더링 파이프라인
		 * @param[in] effectiveSize 유효 데칼 크기
		 * @param[in] projectionRadius 투영 경계 반경
		 */
		void ApplyOrthographicMeshDecal(
			Actor*                     current,
			const Vector3D<F32>&       worldCenter,
			const Vector3D<F32>&       cameraRight,
			const Vector3D<F32>&       cameraUp,
			const Vector3D<F32>&       cameraForward,
			const TextureAsset*        texture,
			const GPUGraphicsPipeline& pipeline,
			F32                        effectiveSize,
			F32                        projectionRadius);

		/**
		 * @brief 타일을 저장할 텍스처 배열과 레이어별 렌더 타깃 뷰를 생성합니다.
		 * @param[in] device 텍스처와 디스크립터를 생성할 장치
		 * @param[in] group 새로 생성할 배열 번호
		 * @return 배열과 렌더 타깃 뷰를 모두 생성했으면 참
		 */
		[[nodiscard]] bool CreateTileGroup(const GPUDevice& device, U32 group);

		/**
		 * @brief 논리 타일별로 아직 누적하지 않은 사각형 정점과 텍스처 배치.
		 */
		std::array<PendingTile, TerrainDecalResources::TILE_COUNT> pendingTiles;

		/**
		 * @brief 이번 갱신에 자국을 그려야 하는 논리 타일의 번호.
		 */
		std::vector<U32> pendingTileIndices;

		/**
		 * @brief GPU에 한 번에 올리기 위해 타일별 정점을 연속 배치하는 공간.
		 */
		std::vector<MeshVertex> drawVertices;

		/**
		 * @brief 노출할 배열 레이어를 1부터 세는 논리 타일 조회표. 빈 타일은 0.
		 */
		std::array<U32, TerrainDecalResources::TILE_COUNT> tileLookup{};

		/**
		 * @brief 지금까지 배정한 타일 수.
		 */
		U32 allocatedTileCount = 0;

		/**
		 * @brief 렌더 타깃을 지우고 자국을 그린 타일 수.
		 */
		U32 initializedTileCount = 0;

		/**
		 * @brief 새 자국 사각형을 누적 텍스처에 합성하는 데 사용하는 머티리얼.
		 */
		const MaterialAsset* material = nullptr;

		/**
		 * @brief 이번 갱신에 추가할 데칼 정점을 전달하는 업로드 버퍼.
		 */
		std::optional<GPUBuffer> vertexBuffer;

		/**
		 * @brief 타일의 저장 공간을 제공하는 텍스처 배열과 렌더 타깃 뷰.
		 */
		std::array<std::optional<TileGroup>, TerrainDecalResources::MAX_GROUPS> tileGroups;

		/**
		 * @brief 픽셀 셰이더에 연결할 배열의 참조 목록.
		 */
		std::array<const GPUTexture2D*, TerrainDecalResources::MAX_GROUPS> groupTextures{};

		/**
		 * @brief 논리 타일마다 저장 위치를 조회할 GPU 버퍼.
		 */
		std::optional<GPUBuffer> lookupBuffer;

		/**
		 * @brief 지형 렌더러에 전달할 타일 리소스 참조.
		 */
		TerrainDecalResources decalResources;

		/**
		 * @brief 해당 투영기가 직접 소유하는 메시 데칼 그래픽스 파이프라인.
		 */
		std::optional<GPUGraphicsPipeline> ownedMeshDecalPipeline;

		/**
		 * @brief 메시 표면 데칼 렌더링에 사용할 파이프라인.
		 */
		const GPUGraphicsPipeline* meshDecalPipeline = nullptr;

		/**
		 * @brief 소유 메시의 로컬 공간에 누적된 데칼 투영 정보.
		 */
		std::array<MeshDecal, MAX_MESH_DECALS> meshDecals{};

		/**
		 * @brief 각 메시 데칼 슬롯에 대응하는 텍스처.
		 */
		std::array<const TextureAsset*, MAX_MESH_DECALS> meshDecalTextures{};

		/**
		 * @brief 다음 메시 데칼을 기록할 순환 슬롯 번호.
		 */
		U32 nextMeshDecal = 0;
	};

	inline const MaterialAsset* DecalProjector::GetMaterial() const noexcept
	{
		return material;
	}

	inline void DecalProjector::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}
}
