#pragma once

#include <limits>

#include "../Core/Types.hpp"

#include "../Math/BoundingBox.hpp"
#include "../Math/BoundingOrientedBox.hpp"
#include "../Math/BoundingSphere.hpp"

#ifdef _DEBUG
	#include "../Math/ColorRGBA.hpp"
#endif

#include "../Objects/Component.hpp"

namespace TUK
{
#ifdef _DEBUG
	class GPUCommandBuffer;
	class MaterialAsset;
#endif

	/**
	 * @class Collider
	 * @brief 엔티티 충돌 범위 질의와 디버그 표시를 위한 공통 계약을 제공합니다.
	 */
	class Collider : public Component
	{
	public:
		using Component::Component;

#ifdef _DEBUG
		/**
		 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
		 */
		void OnAwake(SystemContext&) override;
#endif

		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		void OnEnable(SystemContext&) override;

		/**
		 * @brief 해당 컴포넌트를 제거할 때 호출됩니다.
		 */
		void OnDestroy(SystemContext&) override;

#ifdef _DEBUG
		/**
		 * @brief 디버그 머터리얼을 반환합니다.
		 * @return 디버그 머터리얼 포인터
		 */
		[[nodiscard]] const MaterialAsset* GetDebugMaterial() const noexcept;

		/**
		 * @brief 디버그 머터리얼을 지정합니다.
		 * @param[in] value 새로 설정할 디버그 머터리얼
		 */
		void SetDebugMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 디버그 색상을 반환합니다.
		 * @return 디버그 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetDebugColor() const noexcept;

		/**
		 * @brief 디버그 색상을 지정합니다.
		 * @param[in] value 새로 설정할 디버그 색상
		 */
		void SetDebugColor(const ColorRGBA<F32>& value) noexcept;
#endif

		/**
		 * @brief 해당 충돌체를 충돌 조회에 사용할 수 있는지 확인합니다.
		 * @return 해당 충돌체의 충돌 조회 참여 가능 여부
		 */
		[[nodiscard]] bool IsQueryEnabled() const noexcept;

		/**
		 * @brief 해당 충돌체가 트리거 전용으로 동작하는지 확인합니다.
		 * @return 트리거 여부
		 */
		[[nodiscard]] bool IsTrigger() const noexcept;

		/**
		 * @brief 해당 충돌체의 트리거 여부를 지정합니다.
		 * @param value 트리거로 동작하려면 참
		 */
		void SetTrigger(bool value) noexcept;

		/**
		 * @brief 유효 상태에 해당하는지 확인합니다.
		 * @return 해당 콜라이더의 충돌 검사 사용 가능 여부
		 */
		[[nodiscard]] virtual bool IsValid() const noexcept = 0;

		/**
		 * @brief 월드 경계를 반환합니다.
		 * @return 월드 경계
		 */
		[[nodiscard]] virtual BoundingBox GetWorldBounds() const noexcept = 0;

		/**
		 * @brief 지정한 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool Intersects(const Collider* other) const noexcept;

		/**
		 * @brief 지정한 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] sphere 교차 여부를 검사할 경계 구
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] virtual bool Intersects(const BoundingSphere& sphere) const noexcept = 0;

		/**
		 * @brief 지정한 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] box 교차 여부를 검사할 방향이 있는 경계 상자
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] virtual bool Intersects(const BoundingOrientedBox& box) const noexcept = 0;

		/**
		 * @brief 지정한 광선이 해당 충돌 영역과 교차하는지 검사합니다.
		 * @param[in] origin 광선의 시작 위치
		 * @param[in] direction 방향
		 * @param distance 교차 지점까지 거리
		 * @param maxDistance 검사할 최대 거리
		 * @return 광선과 해당 충돌 영역의 교차 여부
		 */
		[[nodiscard]] virtual bool Raycast(
			const Vector3D<F32>& origin,
			const Vector3D<F32>& direction,
			F32&                 distance,
			F32                  maxDistance = std::numeric_limits<F32>::max()) const noexcept = 0;

	protected:
#ifdef _DEBUG
		/**
		 * @brief 지정한 경로에서 충돌 영역 표시에 사용할 머터리얼을 불러옵니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @param[in] path 디버그 머터리얼을 불러올 파일 경로
		 */
		void LoadDebugMaterial(SystemContext& systemContext, const std::filesystem::path& path);

		/**
		 * @brief 지정한 월드 행렬로 충돌 영역을 그릴 렌더링 상태를 준비합니다.
		 * @param commandBuffer 디버그 표시 명령을 기록할 커맨드 버퍼
		 * @param[in] world 충돌 영역을 월드 좌표로 배치할 행렬
		 * @return 디버그 표시용 상수와 파이프라인 설정 성공 여부
		 */
		[[nodiscard]] bool PrepareDebugRender(GPUCommandBuffer& commandBuffer, const Matrix4x4<F32>& world) const;

		/**
		 * @brief 디버그 줄 렌더링 명령을 기록합니다.
		 * @param commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 * @param[in] vertices 정점 목록
		 */
		void DrawDebugLines(GPUCommandBuffer& commandBuffer, std::span<const Vector3D<F32>> vertices) const;
#endif
		/**
		 * @brief 월드 행렬을 반환합니다.
		 * @return 월드 행렬
		 */
		[[nodiscard]] Matrix4x4<F32> GetWorldMatrix() const noexcept;

		/**
		 * @brief 해당 충돌체의 월드 변환을 충돌 계산에 사용할 수 있는지 확인합니다.
		 * @return 충돌 영역 변환에 필요한 월드 변환의 유효 여부
		 */
		[[nodiscard]] bool HasValidTransform() const noexcept;

		/**
		 * @brief 지정한 광선이 충돌 검사에 유효하면 방향을 단위 벡터로 변환합니다.
		 * @param[in] origin 충돌 검사를 시작할 위치
		 * @param[in] direction 정규화할 광선의 진행 방향
		 * @param maxDistance 광선이 검사할 최대 거리
		 * @param normalizedDirection 정규화한 방향을 받을 변수
		 * @return 광선의 시작 위치·방향·거리 검증과 방향 정규화의 성공 여부
		 */
		[[nodiscard]] static bool TryNormalizeRay(
			const Vector3D<F32>& origin,
			const Vector3D<F32>& direction,
			F32                  maxDistance,
			Vector3D<F32>&       normalizedDirection) noexcept;

	private:
		/**
		 * @brief 트리거 콜백 전용 동작 여부.
		 */
		bool isTrigger = false;
#ifdef _DEBUG

		/**
		 * @brief 디버그 머터리얼.
		 */
		const MaterialAsset* debugMaterial = nullptr;

		/**
		 * @brief 디버그 색상.
		 */
		ColorRGBA<F32> debugColor{ 0.0f, 1.0f, 0.0f, 1.0f };
#endif
	};

	inline bool Collider::IsTrigger() const noexcept
	{
		return isTrigger;
	}

	inline void Collider::SetTrigger(bool value) noexcept
	{
		isTrigger = value;
	}

#ifdef _DEBUG
	inline const MaterialAsset* Collider::GetDebugMaterial() const noexcept
	{
		return debugMaterial;
	}

	inline void Collider::SetDebugMaterial(const MaterialAsset* value) noexcept
	{
		debugMaterial = value;
	}

	inline const ColorRGBA<F32>& Collider::GetDebugColor() const noexcept
	{
		return debugColor;
	}

	inline void Collider::SetDebugColor(const ColorRGBA<F32>& value) noexcept
	{
		debugColor = value;
	}
#endif
}
