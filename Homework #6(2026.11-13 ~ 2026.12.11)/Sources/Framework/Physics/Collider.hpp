/**
 * @file
 * @brief 액터 충돌 범위 질의와 디버그 표시를 위한 공통 계약을 선언합니다.
 */

#pragma once

#include <limits>

#include "../Core/Types.hpp"

#include "../Math/BoundingBox.hpp"
#include "../Math/BoundingOrientedBox.hpp"
#include "../Math/BoundingSphere.hpp"

#ifdef _DEBUG
	#include "../Math/ColorRGBA.hpp"
#endif

#include "../Actors/ComponentBase.hpp"

namespace TUK
{
#ifdef _DEBUG
	class GPUCommandBuffer;
	class MaterialAsset;
#endif

	/**
	 * @class Collider
	 * @brief 액터 충돌 범위 질의와 디버그 표시를 위한 공통 계약을 제공합니다.
	 */
	class Collider : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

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
		 * @brief 모든 충돌체의 디버그 기즈모 표시가 활성화되어 있는지 반환합니다.
		 * @return 충돌체 디버그 기즈모 표시가 켜져 있으면 참
		 */
		[[nodiscard]] static bool IsDebugGizmosEnabled() noexcept;

		/**
		 * @brief 모든 충돌체의 디버그 기즈모 표시 여부를 설정합니다.
		 * @param[in] enabled 디버그 기즈모를 표시하려면 참
		 */
		static void SetDebugGizmosEnabled(bool enabled) noexcept;

		/**
		 * @brief 충돌 범위 디버그 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 디버그 렌더링용 머티리얼 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const MaterialAsset* GetDebugMaterial() const noexcept;

		/**
		 * @brief 충돌 범위 디버그 렌더링에 사용할 머티리얼을 설정합니다.
		 * @param[in] value 새로 설정할 디버그 렌더링용 머티리얼
		 */
		void SetDebugMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 충돌 범위 디버그 선분 표시에 사용하는 색상을 반환합니다.
		 * @return 디버그 선분 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetDebugColor() const noexcept;

		/**
		 * @brief 충돌 범위 디버그 선분 표시에 사용할 색상을 설정합니다.
		 * @param[in] value 새로 설정할 디버그 선분 색상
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
		 * @brief 해당 충돌체의 트리거 전용 동작 여부를 설정합니다.
		 * @param[in] value 트리거로 동작하려면 참, 일반 충돌체로 동작하려면 거짓
		 */
		void SetTrigger(bool value) noexcept;

		/**
		 * @brief 해당 충돌체를 충돌 검사에 사용할 수 있는지 확인합니다.
		 * @return 해당 콜라이더의 충돌 검사 사용 가능 여부
		 */
		[[nodiscard]] virtual bool IsValid() const noexcept = 0;

		/**
		 * @brief 해당 충돌체를 감싸는 월드 공간 축 정렬 경계 상자를 반환합니다.
		 * @return 월드 공간 축 정렬 경계 상자
		 */
		[[nodiscard]] virtual BoundingBox GetWorldBounds() const noexcept = 0;

		/**
		 * @brief 지정한 상대 콜라이더와 해당 충돌 영역이 겹치는지 확인합니다.
		 * @param[in] other 교차 여부를 검사할 상대 콜라이더
		 * @return 두 충돌 영역의 교차 여부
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
		 * @param[in] box 교차 여부를 검사할 방향성 경계 상자
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] virtual bool Intersects(const BoundingOrientedBox& box) const noexcept = 0;

		/**
		 * @brief 지정한 광선이 해당 충돌 영역과 교차하는지 검사합니다.
		 * @param[in] origin 광선의 시작 위치
		 * @param[in] direction 광선의 진행 방향
		 * @param[out] distance 교차 시 시작점에서 교차 지점까지의 거리
		 * @param[in] maxDistance 검사할 최대 거리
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
		 * @brief 지정한 경로에서 충돌 영역 표시에 사용할 머티리얼을 불러옵니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @param[in] path 디버그 머티리얼을 불러올 파일 경로
		 */
		void LoadDebugMaterial(SystemContext& context, const std::filesystem::path& path);

		/**
		 * @brief 지정한 월드 행렬로 충돌 영역을 그릴 렌더링 상태를 준비합니다.
		 * @param[in,out] commandBuffer 디버그 표시 명령을 기록할 커맨드 버퍼
		 * @param[in] world 충돌 영역을 월드 좌표로 배치할 행렬
		 * @return 디버그 표시용 상수와 파이프라인 설정 성공 여부
		 */
		[[nodiscard]] bool PrepareDebugRender(GPUCommandBuffer& commandBuffer, const Matrix4x4<F32>& world) const;

		/**
		 * @brief 지정한 선분 정점 목록으로 충돌체 디버그 와이어프레임 그리기 명령을 기록합니다.
		 * @param[in,out] commandBuffer GPU 명령을 기록할 커맨드 버퍼
		 * @param[in] vertices 선분 쌍으로 구성된 월드 공간 정점 목록
		 */
		void DrawDebugLines(GPUCommandBuffer& commandBuffer, std::span<const Vector3D<F32>> vertices) const;
#endif
		/**
		 * @brief 소유 액터의 현재 월드 변환 행렬을 반환합니다.
		 * @return 소유 액터의 월드 변환 행렬
		 */
		[[nodiscard]] Matrix4x4<F32> GetWorldMatrix() const noexcept;

		/**
		 * @brief 해당 충돌체의 월드 변환을 충돌 계산에 사용할 수 있는지 확인합니다.
		 * @return 충돌 영역 변환에 필요한 월드 변환의 유효 여부
		 */
		[[nodiscard]] bool HasValidTransform() const noexcept;

		/**
		 * @brief 지정한 광선이 충돌 검사에 유효하면 방향을 단위 벡터로 정규화합니다.
		 * @param[in] origin 충돌 검사를 시작할 위치
		 * @param[in] direction 정규화할 광선의 진행 방향
		 * @param[in] maxDistance 광선이 검사할 최대 거리
		 * @param[out] normalizedDirection 정규화한 방향을 저장할 변수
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
		 * @brief 충돌 범위 디버그 렌더링에 사용하는 머티리얼.
		 */
		const MaterialAsset* debugMaterial = nullptr;

		/**
		 * @brief 충돌 범위 디버그 선분 표시에 사용하는 색상.
		 */
		ColorRGBA<F32> debugColor{ 0.0f, 1.0f, 0.0f, 1.0f };

		/**
		 * @brief 모든 충돌체의 디버그 기즈모 표시 여부.
		 */
		static inline bool debugGizmosEnabled = false;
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
	inline bool Collider::IsDebugGizmosEnabled() noexcept
	{
		return debugGizmosEnabled;
	}

	inline void Collider::SetDebugGizmosEnabled(bool enabled) noexcept
	{
		debugGizmosEnabled = enabled;
	}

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
