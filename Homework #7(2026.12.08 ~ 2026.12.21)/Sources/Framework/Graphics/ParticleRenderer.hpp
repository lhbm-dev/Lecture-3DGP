/**
 * @file
 * @brief 머티리얼 기반 파티클 인스턴스 렌더링 인터페이스를 선언합니다.
 */

#pragma once

#include "../Actors/ComponentBase.hpp"

#include "../Core/Types.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector3D.hpp"

namespace TUK
{
	class MaterialAsset;
	class MeshAsset;

	/**
	 * @struct ParticleSizeSettings
	 * @brief 방출기별 파티클 크기 범위와 배율을 정의합니다.
	 */
	struct ParticleSizeSettings final
	{
		/**
		 * @brief 분수와 파편의 최소 반지름 또는 연기와 폭발의 초기 반쪽 크기.
		 */
		F32 minSize = 0.055f;

		/**
		 * @brief 분수와 파편의 최대 반지름 또는 연기와 폭발의 최종 반쪽 크기.
		 */
		F32 maxSize = 0.12f;

		/**
		 * @brief 연기와 주변 폭발의 입자별 크기 배율 최솟값.
		 */
		F32 minInstanceScale = 1.0f;

		/**
		 * @brief 연기와 주변 폭발의 입자별 크기 배율 최댓값.
		 */
		F32 maxInstanceScale = 1.0f;

		/**
		 * @brief 분수 파티클 수명이 끝날 때 적용할 크기 배율.
		 */
		F32 endScale = 0.4f;

		/**
		 * @brief 중심 폭발 입자의 크기 배율.
		 */
		F32 primaryScale = 1.0f;
	};

	/**
	 * @struct ParticleAppearanceSettings
	 * @brief 파티클 색상, 불투명도와 소멸 구간을 정의합니다.
	 */
	struct ParticleAppearanceSettings final
	{
		/**
		 * @brief 방출 직후의 색상과 불투명도.
		 */
		ColorRGBA<F32> startColor{ 1.0f, 0.88f, 0.32f, 1.0f };

		/**
		 * @brief 수명이 끝날 때의 색상과 불투명도.
		 */
		ColorRGBA<F32> endColor{ 1.0f, 0.28f, 0.04f, 1.0f };

		/**
		 * @brief 페이드가 시작되는 수명 비율. 범위는 0부터 1까지.
		 */
		F32 fadeStart = 0.0f;

		/**
		 * @brief 페이드가 끝나는 수명 비율. 시작 비율과 같으면 즉시 사라집니다.
		 */
		F32 fadeEnd = 1.0f;

		/**
		 * @brief 파편이 사라지기 전에 작아지는 시간(초). 0이면 크기를 유지합니다.
		 */
		F32 shrinkDuration = 0.0f;
	};

	/**
	 * @struct ParticleDebrisSettings
	 * @brief 파편의 회전과 표면 조명을 정의합니다.
	 */
	struct ParticleDebrisSettings final
	{
		/**
		 * @brief 파편의 기본 회전 속도(라디안/초).
		 */
		F32 baseSpinSpeed = 5.0f;

		/**
		 * @brief 각 회전 속도 단계에 더할 각속도(라디안/초).
		 */
		F32 spinSpeedStep = 1.0f;

		/**
		 * @brief 파편마다 순환 적용할 회전 속도 단계 수. 0과 1은 기본 속도를 사용합니다.
		 */
		U32 spinVariants = 7;

		/**
		 * @brief 인접 인스턴스에 더할 초기 회전 각도(라디안).
		 */
		F32 spinPhaseStep = 2.39996f;

		/**
		 * @brief 두 번째 회전축에 적용할 각도의 배율.
		 */
		F32 secondarySpinScale = 0.71f;

		/**
		 * @brief 그늘진 파편에 적용할 기본 밝기.
		 */
		F32 ambientLight = 0.95f;

		/**
		 * @brief 광원을 향하는 파편 면에 더할 밝기.
		 */
		F32 diffuseLight = 0.45f;

		/**
		 * @brief 가장 매끄러운 면의 반짝임 집중도.
		 */
		F32 smoothShininess = 32.0f;

		/**
		 * @brief 가장 거친 면의 반짝임 집중도.
		 */
		F32 roughShininess = 4.0f;

		/**
		 * @brief 가장 매끄러운 면의 반사광 세기.
		 */
		F32 smoothSpecular = 0.18f;

		/**
		 * @brief 가장 거친 면의 반사광 세기.
		 */
		F32 roughSpecular = 0.025f;

		/**
		 * @brief 뷰 공간에서 파편 표면이 광원을 향하는 방향.
		 */
		Vector3D<F32> lightDirection{ 0.36f, 0.8f, -0.48f };
	};

	/**
	 * @struct ParticleAnimationSettings
	 * @brief 빌보드의 스프라이트 재생과 성장 곡선을 정의합니다.
	 */
	struct ParticleAnimationSettings final
	{
		/**
		 * @brief 연기 스프라이트 재생에서 느린 시작의 비중. 범위는 0부터 1까지.
		 */
		F32 smokeFrameEase = 0.25f;

		/**
		 * @brief 폭발 빌보드가 최대 크기에 도달하는 수명 비율. 0이면 처음부터 최대 크기를 사용합니다.
		 */
		F32 explosionGrowthEnd = 0.75f;
	};

	/**
	 * @class ParticleRenderer
	 * @brief 소유 액터의 파티클 상태를 사용해 빌보드 또는 메시를 인스턴싱하는 기능을 제공합니다.
	 */
	class ParticleRenderer final : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 월드의 각 카메라 렌더링 단계에서 호출됩니다.
		 * @param[in,out] context 렌더링 명령 버퍼에 접근할 시스템 컨텍스트
		 */
		void OnRender(SystemContext& context) override;

		/**
		 * @brief 파티클을 그리는 데 사용할 머티리얼을 반환합니다.
		 * @return 연결된 머티리얼, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 파티클을 그리는 데 사용할 머티리얼을 설정합니다.
		 * @param[in] value 파이프라인과 텍스처를 제공할 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 파티클 인스턴스에 사용할 메시를 반환합니다.
		 * @return 연결된 메시, 빌보드를 그리면 널 값
		 */
		[[nodiscard]] const MeshAsset* GetMesh() const noexcept;

		/**
		 * @brief 파티클 인스턴스에 사용할 메시를 설정합니다.
		 * @param[in] value 그릴 메시, 빌보드를 그리려면 널 값
		 */
		void SetMesh(const MeshAsset* value) noexcept;

		/**
		 * @brief 설정한 파티클 크기 범위와 배율을 반환합니다.
		 * @return 현재 크기 설정 참조
		 */
		[[nodiscard]] const ParticleSizeSettings& GetSizeSettings() const noexcept;

		/**
		 * @brief 파티클을 그릴 때 사용할 크기 범위와 배율을 설정합니다.
		 * @param[in] value 현재 효과의 셰이더가 사용할 크기 설정
		 */
		void SetSizeSettings(const ParticleSizeSettings& value) noexcept;

		/**
		 * @brief 설정한 파티클 색상과 소멸 구간을 반환합니다.
		 * @return 현재 색상과 불투명도 및 소멸 설정 참조
		 */
		[[nodiscard]] const ParticleAppearanceSettings& GetAppearanceSettings() const noexcept;

		/**
		 * @brief 파티클의 색상과 불투명도, 소멸 구간을 설정합니다.
		 * @param[in] value 파티클 셰이더에 전달할 색상과 페이드 설정
		 */
		void SetAppearanceSettings(const ParticleAppearanceSettings& value) noexcept;

		/**
		 * @brief 파편의 회전과 조명 설정을 반환합니다.
		 * @return 현재 파편의 회전과 조명 설정 참조
		 */
		[[nodiscard]] const ParticleDebrisSettings& GetDebrisSettings() const noexcept;

		/**
		 * @brief 파편의 회전과 조명 설정을 적용합니다.
		 * @param[in] value 새로 적용할 파편의 회전과 조명 설정
		 */
		void SetDebrisSettings(const ParticleDebrisSettings& value) noexcept;

		/**
		 * @brief 빌보드 애니메이션 설정을 반환합니다.
		 * @return 현재 빌보드 애니메이션 설정 참조
		 */
		[[nodiscard]] const ParticleAnimationSettings& GetAnimationSettings() const noexcept;

		/**
		 * @brief 빌보드 애니메이션 설정을 적용합니다.
		 * @param[in] value 새로 적용할 빌보드 애니메이션 설정
		 */
		void SetAnimationSettings(const ParticleAnimationSettings& value) noexcept;

	private:
		/**
		 * @brief 파티클을 그리는 데 사용하는 머티리얼.
		 */
		const MaterialAsset* material = nullptr;

		/**
		 * @brief 인스턴싱할 메시. 빌보드는 널 값.
		 */
		const MeshAsset* mesh = nullptr;

		/**
		 * @brief 파티클 인스턴스의 크기 설정.
		 */
		ParticleSizeSettings sizeSettings{};

		/**
		 * @brief 파티클 인스턴스의 색상과 소멸 설정.
		 */
		ParticleAppearanceSettings appearanceSettings{};

		/**
		 * @brief 파편의 회전과 조명 설정.
		 */
		ParticleDebrisSettings debrisSettings{};

		/**
		 * @brief 빌보드 애니메이션 설정.
		 */
		ParticleAnimationSettings animationSettings{};
	};
}
