/**
 * @file
 * @brief 카메라를 향하는 빌보드 스프라이트 렌더링 컴포넌트를 선언합니다.
 */

#pragma once

#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector2D.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	class MaterialAsset;
	class TextureAsset;

	/**
	 * @class BillboardRenderer
	 * @brief 카메라를 향하는 사각형에 텍스처 또는 스프라이트 시트의 프레임을 그립니다.
	 */
	class BillboardRenderer final : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		void OnUpdate() override;

		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void OnRender(GPUCommandBuffer& commandBuffer) override;

		/**
		 * @brief 지정한 재생 시간과 격자 구성으로 빌보드 애니메이션을 시작합니다.
		 * @param[in] duration 전체 스프라이트를 한 번 재생할 시간
		 * @param[in] columns 텍스처의 가로 프레임 칸 수
		 * @param[in] rows 텍스처의 세로 프레임 칸 수
		 * @param[in] isLooping 마지막 프레임 다음에 처음부터 되풀이하려면 참
		 * @param[in] isAutoDestroyOnFinish 재생을 마친 뒤 해당 게임 객체를 제거하려면 참
		 */
		void Play(
			F32  duration,
			U32  columns = 1,
			U32  rows = 1,
			bool isLooping = false,
			bool isAutoDestroyOnFinish = true) noexcept;

		/**
		 * @brief 재생 중인 빌보드 애니메이션을 중지합니다.
		 */
		void Stop() noexcept;

		/**
		 * @brief 텍스처를 반환합니다.
		 * @return 텍스처 포인터
		 * @retval nullptr 텍스처가 설정되지 않은 경우
		 */
		[[nodiscard]] const TextureAsset* GetTexture() const noexcept;

		/**
		 * @brief 텍스처를 지정합니다.
		 * @param[in] value 새로 설정할 텍스처
		 */
		void SetTexture(const TextureAsset* value) noexcept;

		/**
		 * @brief 해당 빌보드 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 빌보드 렌더링에 사용하는 머티리얼을 가리키는 포인터
		 * @retval nullptr 머티리얼이 설정되지 않은 경우
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 머티리얼을 지정합니다.
		 * @param[in] value 새로 설정할 머티리얼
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
		 * @param[in] value 새로 설정할 프레임 인덱스
		 */
		void SetFrameIndex(U32 value) noexcept;

		/**
		 * @brief 텍스처에 배치된 가로 프레임 칸 수를 반환합니다.
		 * @return 텍스처의 가로 프레임 칸 수
		 */
		[[nodiscard]] U32 GetColumns() const noexcept;

		/**
		 * @brief 지정한 값으로 텍스처의 가로 프레임 칸 수를 설정합니다.
		 * @param[in] value 텍스처 한 행에 배치한 프레임 개수
		 */
		void SetColumns(U32 value) noexcept;

		/**
		 * @brief 텍스처에 배치된 세로 프레임 칸 수를 반환합니다.
		 * @return 텍스처의 세로 프레임 칸 수
		 */
		[[nodiscard]] U32 GetRows() const noexcept;

		/**
		 * @brief 지정한 값으로 텍스처의 세로 프레임 칸 수를 설정합니다.
		 * @param[in] value 텍스처 한 열에 배치한 프레임 개수
		 */
		void SetRows(U32 value) noexcept;

		/**
		 * @brief 지속 시간을 반환합니다.
		 * @return 지속 시간
		 */
		[[nodiscard]] F32 GetDuration() const noexcept;

		/**
		 * @brief 지속 시간을 지정합니다.
		 * @param[in] value 새로 설정할 지속 시간
		 */
		void SetDuration(F32 value) noexcept;

		/**
		 * @brief 빌보드 애니메이션을 재생 중인지 확인합니다.
		 * @return 애니메이션의 현재 재생 여부
		 */
		[[nodiscard]] bool IsPlaying() const noexcept;

		/**
		 * @brief 애니메이션이 반복 재생으로 설정되어 있는지 확인합니다.
		 * @return 마지막 프레임 이후 반복 재생 여부
		 */
		[[nodiscard]] bool IsLooping() const noexcept;

		/**
		 * @brief 지정한 값으로 애니메이션의 반복 재생 여부를 설정합니다.
		 * @param[in] value 처음부터 다시 재생하려면 참
		 */
		void SetLooping(bool value) noexcept;

		/**
		 * @brief 재생 완료 뒤 해당 게임 객체를 제거하도록 설정했는지 확인합니다.
		 * @return 재생 완료 후 게임 객체 제거 설정 여부
		 */
		[[nodiscard]] bool IsAutoDestroyOnFinish() const noexcept;

		/**
		 * @brief 완료 시 자동 제거 여부를 지정합니다.
		 * @param[in] value 재생이 끝나면 소유 게임 객체를 제거할지 여부
		 */
		void SetAutoDestroyOnFinish(bool value) noexcept;

	private:
		/**
		 * @brief 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 크기.
		 */
		Vector2D<F32> size{ 1.0f, 1.0f };

		/**
		 * @brief 해당 빌보드 애니메이션에 표시할 프레임의 인덱스.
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
		 * @brief 지속 시간.
		 */
		F32 duration = 0.0f;

		/**
		 * @brief 경과 시간.
		 */
		F32 elapsedTime = 0.0f;

		/**
		 * @brief 재생 중인지 여부.
		 */
		bool isPlaying = false;

		/**
		 * @brief 마지막 프레임 이후 처음부터 반복 재생할지 여부.
		 */
		bool isLooping = false;

		/**
		 * @brief 완료 시 자동 제거 여부.
		 */
		bool isAutoDestroyOnFinish = false;

		/**
		 * @brief 텍스처.
		 */
		const TextureAsset* texture = nullptr;

		/**
		 * @brief 해당 빌보드를 그릴 때 사용하는 머티리얼.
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
		columns = value;
	}

	inline U32 BillboardRenderer::GetRows() const noexcept
	{
		return rows;
	}

	inline void BillboardRenderer::SetRows(U32 value) noexcept
	{
		rows = value;
	}

	inline F32 BillboardRenderer::GetDuration() const noexcept
	{
		return duration;
	}

	inline void BillboardRenderer::SetDuration(F32 value) noexcept
	{
		duration = value;
	}

	inline bool BillboardRenderer::IsPlaying() const noexcept
	{
		return isPlaying;
	}

	inline bool BillboardRenderer::IsLooping() const noexcept
	{
		return isLooping;
	}

	inline void BillboardRenderer::SetLooping(bool value) noexcept
	{
		isLooping = value;
	}

	inline bool BillboardRenderer::IsAutoDestroyOnFinish() const noexcept
	{
		return isAutoDestroyOnFinish;
	}

	inline void BillboardRenderer::SetAutoDestroyOnFinish(bool value) noexcept
	{
		isAutoDestroyOnFinish = value;
	}
}
