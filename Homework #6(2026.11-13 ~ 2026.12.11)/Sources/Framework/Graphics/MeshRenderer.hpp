/**
 * @file
 * @brief 월드 변환과 머티리얼을 사용해 메시 그리기 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector4D.hpp"

#include "../Actors/ComponentBase.hpp"

namespace TUK
{
	class MaterialAsset;
	class MeshAsset;
	struct TerrainDecalResources;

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
}
