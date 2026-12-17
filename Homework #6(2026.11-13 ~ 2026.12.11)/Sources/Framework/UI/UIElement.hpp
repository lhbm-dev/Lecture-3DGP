/**
 * @file
 * @brief 이미지·텍스트 등 화면 UI 요소의 공통 머티리얼, 색상과 렌더링 기반 인터페이스를 선언합니다.
 */

#pragma once

#include "../Actors/ComponentBase.hpp"

#include "../Core/Types.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Matrix4x4.hpp"
#include "../Math/Vector2D.hpp"

namespace TUK
{
	class GPUCommandBuffer;
	class MaterialAsset;

	/**
	 * @class UIElement
	 * @brief 화면 UI 요소의 공통 머티리얼, 색상, RectTransform 동기화 및 후처리 렌더링 흐름을 제공합니다.
	 */
	class UIElement : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 해당 렌더링의 후처리 단계에서 호출되어 공통 검증 후 파생 요소의 렌더링을 실행합니다.
		 * @param[in,out] context 렌더링 서브시스템에 접근할 시스템 컨텍스트
		 */
		void OnPostRender(SystemContext& context) final;

		/**
		 * @brief 해당 UI 요소 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 UI 요소에 설정된 머티리얼 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 지정한 머티리얼로 해당 UI 요소의 렌더링 방식을 설정합니다.
		 * @param[in] value UI 렌더링에 사용할 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 해당 UI 요소 렌더링 시 곱해 적용할 색상을 반환합니다.
		 * @return UI 요소에 적용할 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 지정한 색상으로 해당 UI 요소의 표시 색을 설정합니다.
		 * @param[in] value UI 요소에 적용할 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 해당 UI 요소 색상의 불투명도(알파 채널)를 반환합니다.
		 * @return 0과 1 사이의 불투명도
		 */
		[[nodiscard]] F32 GetOpacity() const noexcept;

		/**
		 * @brief 해당 UI 요소 색상의 불투명도(알파 채널)만 갱신합니다.
		 * @param[in] value 새로 적용할 불투명도
		 */
		void SetOpacity(F32 value) noexcept;

	protected:
		/**
		 * @brief 파생 UI 요소가 현재 프레임에 렌더링할 준비가 되었는지 확인합니다.
		 * @return 필수 리소스가 모두 준비되어 렌더링할 수 있으면 참
		 */
		[[nodiscard]] virtual bool CanRender() const noexcept;

		/**
		 * @brief 파생 UI 요소의 실제 GPU 그리기 명령을 기록합니다.
		 * @param[in,out] context 렌더링 서브시스템에 접근할 시스템 컨텍스트
		 */
		virtual void OnRenderUI(
			SystemContext& context,
			GPUCommandBuffer& commandBuffer,
			const Vector2D<F32>& viewportSize) = 0;

		/**
		 * @brief UI 셰이더에 전달할 월드 행렬을 구합니다.
		 * @return UI 셰이더에 전달할 월드 행렬
		 */
		[[nodiscard]] virtual Matrix4x4<F32> GetRenderWorldMatrix() const noexcept;

		/**
		 * @brief 활성 명령 버퍼의 뷰포트 크기를 반환하며 유효하지 않으면 기본 크기로 대체합니다.
		 * @param[in] commandBuffer 활성 뷰포트를 조회할 명령 버퍼
		 * @return 픽셀 단위의 유효한 뷰포트 크기
		 */
		[[nodiscard]] static Vector2D<F32> ResolveViewportSize(const GPUCommandBuffer& commandBuffer) noexcept;

		/**
		 * @brief 해당 UI 요소에 적용할 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 해당 UI 요소를 그릴 때 사용하는 머티리얼.
		 */
		const MaterialAsset* material = nullptr;
	};

	inline const MaterialAsset* UIElement::GetMaterial() const noexcept
	{
		return material;
	}

	inline void UIElement::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}

	inline const ColorRGBA<F32>& UIElement::GetColor() const noexcept
	{
		return color;
	}

	inline void UIElement::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
	}

	inline F32 UIElement::GetOpacity() const noexcept
	{
		return color.GetA();
	}

	inline void UIElement::SetOpacity(F32 value) noexcept
	{
		color.SetA(value);
	}
}
