#pragma once

#include "../Core/Types.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector2D.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	class MaterialAsset;
	class TextureAsset;

	/**
	 * @class BillboardRenderer
	 * @brief 카메라 정면을 향하는 사각형에 텍스처 또는 지정한 스프라이트 시트 프레임을 그립니다.
	 */
	class BillboardRenderer final : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 */
		void OnRender(SystemContext&) override;

		/**
		 * @brief 텍스처를 반환합니다.
		 * @return 텍스처 포인터
		 */
		[[nodiscard]] const TextureAsset* GetTexture() const noexcept;

		/**
		 * @brief 텍스처를 지정합니다.
		 * @param[in] value 새로 설정할 텍스처
		 */
		void SetTexture(const TextureAsset* value) noexcept;

		/**
		 * @brief 해당 빌보드 렌더링에 사용하는 머터리얼을 반환합니다.
		 * @return 해당 빌보드 렌더링에 사용하는 머터리얼을 가리키는 포인터
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 머터리얼을 지정합니다.
		 * @param[in] value 새로 설정할 머터리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 색상을 반환합니다.
		 * @return 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 색상을 지정합니다.
		 * @param[in] value 새로 설정할 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 크기를 반환합니다.
		 * @return 크기 참조
		 */
		[[nodiscard]] const Vector2D<F32>& GetSize() const noexcept;

		/**
		 * @brief 크기를 지정합니다.
		 * @param[in] value 새로 설정할 크기
		 */
		void SetSize(const Vector2D<F32>& value) noexcept;

		/**
		 * @brief 해당 빌보드가 표시하는 프레임의 인덱스를 반환합니다.
		 * @return 해당 빌보드가 표시하는 프레임의 인덱스
		 */
		[[nodiscard]] U32 GetFrameIndex() const noexcept;

		/**
		 * @brief 프레임 인덱스를 지정합니다.
		 * @param value 새로 설정할 프레임 인덱스
		 */
		void SetFrameIndex(U32 value) noexcept;

		/**
		 * @brief 텍스처에 배치된 가로 프레임 칸 수를 반환합니다.
		 * @return 텍스처의 가로 프레임 칸 수
		 */
		[[nodiscard]] U32 GetColumns() const noexcept;

		/**
		 * @brief 지정한 값으로 텍스처의 가로 프레임 칸 수를 설정합니다.
		 * @param value 텍스처 한 행에 배치한 프레임 개수
		 */
		void SetColumns(U32 value) noexcept;

		/**
		 * @brief 텍스처에 배치된 세로 프레임 칸 수를 반환합니다.
		 * @return 텍스처의 세로 프레임 칸 수
		 */
		[[nodiscard]] U32 GetRows() const noexcept;

		/**
		 * @brief 지정한 값으로 텍스처의 세로 프레임 칸 수를 설정합니다.
		 * @param value 텍스처 한 열에 배치한 프레임 개수
		 */
		void SetRows(U32 value) noexcept;

	private:
		/**
		 * @brief 빌보드 텍스처의 색에 곱할 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 빌보드의 가로·세로 크기.
		 */
		Vector2D<F32> size{ 1.0f, 1.0f };

		/**
		 * @brief 해당 빌보드에 표시할 프레임의 인덱스.
		 */
		U32 frameIndex = 0;

		/**
		 * @brief 스프라이트 텍스처의 가로 프레임 칸 수.
		 */
		U32 columns = 1;

		/**
		 * @brief 스프라이트 텍스처의 세로 프레임 칸 수.
		 */
		U32 rows = 1;

		/**
		 * @brief 빌보드 표면에 표시할 텍스처.
		 */
		const TextureAsset* texture = nullptr;

		/**
		 * @brief 해당 빌보드를 그릴 때 사용하는 머터리얼.
		 */
		const MaterialAsset* material = nullptr;
	};

	inline const TextureAsset* BillboardRenderer::GetTexture() const noexcept
	{
		return texture;
	}

	inline void BillboardRenderer::SetTexture(const TextureAsset* value) noexcept
	{
		texture = value;
	}

	inline const MaterialAsset* BillboardRenderer::GetMaterial() const noexcept
	{
		return material;
	}

	inline void BillboardRenderer::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}

	inline const ColorRGBA<F32>& BillboardRenderer::GetColor() const noexcept
	{
		return color;
	}

	inline void BillboardRenderer::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
	}

	inline const Vector2D<F32>& BillboardRenderer::GetSize() const noexcept
	{
		return size;
	}

	inline void BillboardRenderer::SetSize(const Vector2D<F32>& value) noexcept
	{
		size = value;
	}

	inline U32 BillboardRenderer::GetFrameIndex() const noexcept
	{
		return frameIndex;
	}

	inline void BillboardRenderer::SetFrameIndex(U32 value) noexcept
	{
		frameIndex = value;
	}

	inline U32 BillboardRenderer::GetColumns() const noexcept
	{
		return columns;
	}

	inline void BillboardRenderer::SetColumns(U32 value) noexcept
	{
		columns = value > 0 ? value : 1;
	}

	inline U32 BillboardRenderer::GetRows() const noexcept
	{
		return rows;
	}

	inline void BillboardRenderer::SetRows(U32 value) noexcept
	{
		rows = value > 0 ? value : 1;
	}
}
