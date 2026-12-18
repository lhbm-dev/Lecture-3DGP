/**
 * @file
 * @brief 월드 변환과 머티리얼을 사용해 메시 그리기 인터페이스를 선언합니다.
 */

#pragma once

#include <vector>

#ifdef _DEBUG
	#include <span>
#endif

#include "../Core/Types.hpp"

#include "../Math/ColorRGBA.hpp"
#ifdef _DEBUG
	#include "../Math/Vector3D.hpp"
#endif
#include "../Math/Vector4D.hpp"

#include "../Actors/ComponentBase.hpp"

namespace TUK
{
#ifdef _DEBUG
	class GPUCommandBuffer;
#endif
	class MaterialAsset;
	class MeshAsset;
	struct TerrainDecalResources;

	/**
	 * @struct MeshLODLevel
	 * @brief 화면 투영 높이 비율 임계값에 따라 전환할 하위 LOD 메시를 정의합니다.
	 */
	struct MeshLODLevel final
	{
		/**
		 * @brief 화면 투영 높이 비율이 기준 미만일 때 대신 렌더링할 메시.
		 */
		const MeshAsset* mesh = nullptr;

		/**
		 * @brief 해당 LOD 단계로 전환되는 최대 화면 투영 높이 비율(0~1).
		 */
		F32 maxScreenHeightRatio = 0.0f;
	};

#ifdef _DEBUG
	/**
	 * @struct MeshDebugRenderStats
	 * @brief 디버그 빌드에서 한 프레임 동안 집계한 메시 그리기·컬링·LOD 통계를 정의합니다.
	 */
	struct MeshDebugRenderStats final
	{
		/**
		 * @brief 실제로 드로우 콜을 제출한 메시 수.
		 */
		U32 drawnMeshes = 0;

		/**
		 * @brief 프러스텀 바깥으로 판정되어 생략한 메시 수.
		 */
		U32 frustumCulled = 0;

		/**
		 * @brief 화면 투영 높이 비율이 기준 미만이어서 생략한 메시 수.
		 */
		U32 screenCulled = 0;

		/**
		 * @brief 최고 상세 단계(LOD0)로 그린 메시 수.
		 */
		U32 lod0Count = 0;

		/**
		 * @brief 중간 상세 단계(LOD1)로 그린 메시 수.
		 */
		U32 lod1Count = 0;

		/**
		 * @brief 원거리 상세 단계(LOD2 이상)로 그린 메시 수.
		 */
		U32 lod2PlusCount = 0;
	};
#endif

	/**
	 * @class MeshRenderer
	 * @brief 월드 변환과 머티리얼을 사용해 메시 그리기 기능을 제공합니다.
	 */
	class MeshRenderer final : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 */
		void OnRender(SystemContext&) override;

#ifdef _DEBUG
		/**
		 * @brief 메시 경계 상자 디버그 기즈모를 그리는 단계에서 호출됩니다.
		 */
		void OnDrawGizmos(SystemContext&) override;
#endif

		/**
		 * @brief 해당 렌더러가 화면에 그릴 메시를 반환합니다.
		 * @return 렌더링에 사용할 메시
		 */
		[[nodiscard]] const MeshAsset* GetMesh() const noexcept;

		/**
		 * @brief 지정한 메시를 해당 렌더러의 그리기 대상으로 설정합니다.
		 * @param[in] value 해당 렌더러가 화면에 그릴 메시
		 */
		void SetMesh(const MeshAsset* value) noexcept;

		/**
		 * @brief 화면 투영 높이 비율이 기준 미만일 때 사용할 하위 LOD 메시를 등록합니다.
		 * @param[in] lodMesh 대체 렌더링에 사용할 하위 LOD 메시
		 * @param[in] maxScreenHeightRatio 해당 LOD로 전환할 최대 화면 투영 높이 비율(0~1)
		 */
		void AddLODLevel(const MeshAsset* lodMesh, F32 maxScreenHeightRatio);

		/**
		 * @brief 등록된 모든 하위 LOD 메시를 제거합니다.
		 */
		void ClearLODLevels() noexcept;

		/**
		 * @brief 해당 렌더러의 그리기를 생략할 최소 화면 투영 높이 비율을 반환합니다.
		 * @return 그리기를 생략할 화면 투영 높이 비율, 0 이하이면 컬링하지 않음
		 */
		[[nodiscard]] F32 GetCullScreenHeightRatio() const noexcept;

		/**
		 * @brief 지정한 비율 미만으로 작게 투영될 때 해당 렌더러의 그리기를 생략하도록 설정합니다.
		 * @param[in] value 그리기를 생략할 최소 화면 투영 높이 비율(0~1)
		 */
		void SetCullScreenHeightRatio(F32 value) noexcept;

		/**
		 * @brief LOD 단계별 디버그 색상 표시가 활성화되어 있는지 반환합니다.
		 * @return 디버그 색상 표시가 켜져 있으면 참
		 */
		[[nodiscard]] static bool IsLODDebugColorEnabled() noexcept;

		/**
		 * @brief 모든 메시 렌더러의 LOD 단계별 디버그 색상 표시 여부를 설정합니다.
		 * @param[in] enabled 디버그 색상을 표시하려면 참
		 */
		static void SetLODDebugColorEnabled(bool enabled) noexcept;

#ifdef _DEBUG
		/**
		 * @brief 모든 메시 렌더러의 경계 상자 기즈모 표시가 활성화되어 있는지 반환합니다.
		 * @return 메시 기즈모 표시가 켜져 있으면 참
		 */
		[[nodiscard]] static bool IsBoundsGizmoEnabled() noexcept;

		/**
		 * @brief 모든 메시 렌더러의 경계 상자 기즈모 표시 여부를 설정합니다.
		 * @param[in] enabled 메시 기즈모를 표시하려면 참
		 */
		static void SetBoundsGizmoEnabled(bool enabled) noexcept;

		/**
		 * @brief 테셀레이션 분할 정도를 와이어프레임으로 표시하는지 반환합니다.
		 * @return 테셀레이션 와이어프레임 표시가 켜져 있으면 참
		 */
		[[nodiscard]] static bool IsTessellationDebugEnabled() noexcept;

		/**
		 * @brief 테셀레이션 분할 정도의 와이어프레임 표시 여부를 설정합니다.
		 * @param[in] enabled 와이어프레임으로 표시하려면 참
		 */
		static void SetTessellationDebugEnabled(bool enabled) noexcept;

		/**
		 * @brief 테셀레이션 분할 판정에 사용하는 화면 중앙 비율을 반환합니다.
		 * @return 0.05와 1.0 사이의 분할 판정 화면 비율
		 */
		[[nodiscard]] static F32 GetTessellationFrustumScale() noexcept;

		/**
		 * @brief 테셀레이션 분할 판정에 사용하는 화면 중앙 비율을 설정합니다.
		 * @param[in] value 새로 적용할 화면 비율(0.05~1.0 범위로 제한)
		 */
		static void SetTessellationFrustumScale(F32 value) noexcept;

		/**
		 * @brief 원근 카메라에서 누적된 현재 프레임의 메시 렌더·LOD 통계를 반환합니다.
		 * @return 누적된 디버그 렌더 통계 참조
		 */
		[[nodiscard]] static const MeshDebugRenderStats& GetDebugRenderStats() noexcept;

		/**
		 * @brief 누적된 디버그 메시 렌더·LOD 통계를 0으로 초기화합니다.
		 */
		static void ResetDebugRenderStats() noexcept;

		/**
		 * @brief 지정한 월드 공간 선분 정점 목록을 디버그 선 머티리얼로 그립니다.
		 * @param[in,out] commandBuffer GPU 명령을 기록할 커맨드 버퍼
		 * @param[in] debugMaterial 디버그 선 렌더링에 사용할 머티리얼
		 * @param[in] debugColor 선분에 적용할 색상
		 * @param[in] vertices 선분 쌍으로 구성된 월드 공간 정점 목록(최대 192개)
		 */
		static void DrawDebugLines(
			GPUCommandBuffer&            commandBuffer,
			const MaterialAsset*         debugMaterial,
			const ColorRGBA<F32>&        debugColor,
			std::span<const Vector3D<F32>> vertices);
#endif

		/**
		 * @brief 해당 메시 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 메시 렌더링에 사용하는 머티리얼을 가리키는 포인터
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 지정한 머티리얼로 해당 메시를 그리는 방식을 설정합니다.
		 * @param[in] value 메시의 렌더링 방식과 표면 속성을 정할 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 해당 메시를 그릴 때 적용하는 색상을 반환합니다.
		 * @return 렌더링에 적용하는 메시 색상
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 지정한 색으로 해당 메시를 렌더링할 때 적용할 색상을 설정합니다.
		 * @param[in] value 해당 메시를 그릴 때 적용할 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 지정한 두 UV 띠에서 텍스처를 U 방향으로 이동합니다.
		 * @param[in] bands 각 띠의 최소 및 최대 V 좌표
		 * @param[in] offset U 방향 오프셋
		 */
		void SetTextureScroll(const Vector4D<F32>& bands, F32 offset) noexcept;

		/**
		 * @brief 지형 표면에 합성할 누적 데칼 타일을 연결합니다.
		 * @param[in] resources 누적 데칼 타일의 조회표와 배열, 연결을 해제할 때는 널 값
		 */
		void SetTerrainDecalResources(const TerrainDecalResources* resources) noexcept;

	private:
		/**
		 * @brief 지형에 합성할 데칼이 누적된 텍스처.
		 */
		const TerrainDecalResources* terrainDecalResources = nullptr;

		/**
		 * @brief 해당 메시를 그릴 때 적용할 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 해당 렌더러가 화면에 그릴 메시.
		 */
		const MeshAsset* mesh = nullptr;

		/**
		 * @brief 해당 메시를 그릴 때 사용하는 머티리얼.
		 */
		const MaterialAsset* material = nullptr;

		/**
		 * @brief 스크롤할 UV 띠의 V 범위.
		 */
		Vector4D<F32> textureScrollBands{};

		/**
		 * @brief UV 띠의 U 방향 오프셋.
		 */
		F32 textureScrollOffset = 0.0f;

		/**
		 * @brief 화면 투영 높이 비율 내림차순으로 정렬된 하위 LOD 메시 목록.
		 */
		std::vector<MeshLODLevel> lodLevels;

		/**
		 * @brief 화면 투영 높이 비율이 해당 값 미만일 때 그리기를 생략할 임계값.
		 */
		F32 cullScreenHeightRatio = 0.0f;

		/**
		 * @brief 원근 카메라에서 직전에 선택한 LOD 단계 인덱스(히스테리시스용, -1은 컬링).
		 */
		mutable I32 lastPerspectiveLodIndex = 0;

		/**
		 * @brief LOD 단계별 디버그 색상 표시 여부.
		 */
		static inline bool lodDebugColorEnabled = false;
#ifdef _DEBUG

		/**
		 * @brief 메시 경계 상자 디버그 렌더링에 사용하는 머티리얼.
		 */
		const MaterialAsset* debugBoundsMaterial = nullptr;

		/**
		 * @brief 메시 경계 상자 기즈모 표시 여부.
		 */
		static inline bool boundsGizmoEnabled = false;

		/**
		 * @brief 테셀레이션 와이어프레임 디버그 표시 여부.
		 */
		static inline bool tessellationDebugEnabled = false;

		/**
		 * @brief 디버그 테셀레이션 분할 판정에 사용하는 화면 중앙 비율.
		 */
		static inline F32 tessellationFrustumScale = 1.0f;

		/**
		 * @brief 원근 카메라에서 누적 중인 메시 렌더·LOD 통계.
		 */
		static inline MeshDebugRenderStats debugRenderStats{};
#endif
	};

	inline const MeshAsset* MeshRenderer::GetMesh() const noexcept
	{
		return mesh;
	}

	inline void MeshRenderer::SetMesh(const MeshAsset* value) noexcept
	{
		mesh = value;
	}

	inline const MaterialAsset* MeshRenderer::GetMaterial() const noexcept
	{
		return material;
	}

	inline void MeshRenderer::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}

	inline const ColorRGBA<F32>& MeshRenderer::GetColor() const noexcept
	{
		return color;
	}

	inline void MeshRenderer::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
	}

	inline void MeshRenderer::SetTextureScroll(const Vector4D<F32>& bands, F32 offset) noexcept
	{
		textureScrollBands = bands;
		textureScrollOffset = offset;
	}

	inline F32 MeshRenderer::GetCullScreenHeightRatio() const noexcept
	{
		return cullScreenHeightRatio;
	}

	inline void MeshRenderer::SetCullScreenHeightRatio(F32 value) noexcept
	{
		cullScreenHeightRatio = value > 0.0f ? value : 0.0f;
	}

	inline bool MeshRenderer::IsLODDebugColorEnabled() noexcept
	{
		return lodDebugColorEnabled;
	}

	inline void MeshRenderer::SetLODDebugColorEnabled(bool enabled) noexcept
	{
		lodDebugColorEnabled = enabled;
	}

#ifdef _DEBUG
	inline bool MeshRenderer::IsBoundsGizmoEnabled() noexcept
	{
		return boundsGizmoEnabled;
	}

	inline void MeshRenderer::SetBoundsGizmoEnabled(bool enabled) noexcept
	{
		boundsGizmoEnabled = enabled;
	}

	inline bool MeshRenderer::IsTessellationDebugEnabled() noexcept
	{
		return tessellationDebugEnabled;
	}

	inline void MeshRenderer::SetTessellationDebugEnabled(bool enabled) noexcept
	{
		tessellationDebugEnabled = enabled;
		if (!enabled)
		{
			tessellationFrustumScale = 1.0f;
		}
	}

	inline F32 MeshRenderer::GetTessellationFrustumScale() noexcept
	{
		return tessellationFrustumScale;
	}

	inline void MeshRenderer::SetTessellationFrustumScale(F32 value) noexcept
	{
		tessellationFrustumScale = value < 0.05f ? 0.05f : (value > 1.0f ? 1.0f : value);
	}

	inline const MeshDebugRenderStats& MeshRenderer::GetDebugRenderStats() noexcept
	{
		return debugRenderStats;
	}

	inline void MeshRenderer::ResetDebugRenderStats() noexcept
	{
		debugRenderStats = {};
	}
#endif
}
