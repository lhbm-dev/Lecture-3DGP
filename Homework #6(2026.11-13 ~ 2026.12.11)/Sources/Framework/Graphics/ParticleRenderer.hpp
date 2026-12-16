/**
 * @file
 * @brief GPU 파티클 갱신 및 인스턴스 렌더링 인터페이스를 선언합니다.
 */

#pragma once

#include <expected>
#include <optional>
#include <string>

#include <wrl/client.h>

#include "../Core/Delegate.hpp"
#include "../Core/Types.hpp"

#include "../Actors/ComponentBase.hpp"

#include "GPUBuffer.hpp"
#include "GPUComputePipeline.hpp"
#include "GPUGraphicsPipeline.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUCommandBuffer;
	class GPUDevice;
	class MeshAsset;
	class TextureAsset;

	/**
	 * @class ParticleRenderer
	 * @brief 소유 액터를 기준으로 불꽃 또는 파편 파티클을 갱신하고 렌더링하는 기능을 제공합니다.
	 */
	class ParticleRenderer final : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 첫 갱신에 앞서 렌더링 자원을 준비할 때 호출됩니다.
		 * @param[in,out] context 에셋과 그래픽 장치에 접근할 시스템 컨텍스트
		 */
		void OnStart(SystemContext& context) override;

		/**
		 * @brief 매 프레임마다 호출되며 단발성 파편 효과가 끝나면 소유 액터를 제거합니다.
		 * @param[in,out] context 프레임 시간에 접근할 시스템 컨텍스트
		 */
		void OnUpdate(SystemContext& context) override;

		/**
		 * @brief 월드의 각 카메라 렌더링 단계에서 호출됩니다.
		 * @param[in,out] context 프레임 정보와 명령 버퍼에 접근할 시스템 컨텍스트
		 */
		void OnRender(SystemContext& context) override;

		/**
		 * @brief 초기화 전에 단발성 파편 효과에 사용할 리소스와 콜백을 설정합니다.
		 * @param[in] mesh 각 파편 인스턴스에 사용할 메시
		 * @param[in] baseColor 각 파편의 기본색 텍스처
		 * @param[in] roughness 각 파편 표면의 거칠기 텍스처
		 * @param[in] onComplete 파편 효과가 제거될 때 호출할 선택 콜백
		 * @pre 첫 갱신 전에 유효한 메시와 텍스처를 전달해야 합니다.
		 */
		void SetDebrisEffect(
			const MeshAsset* mesh,
			const TextureAsset* baseColor,
			const TextureAsset* roughness,
			Action<> onComplete) noexcept;

	private:
		/**
		 * @brief 파티클 셰이더로 파이프라인을 만들고 파티클 상태 버퍼를 할당합니다.
		 * @param[in,out] assets 셰이더를 불러올 에셋 서브시스템
		 * @param[in] device GPU 자원을 생성할 그래픽 장치
		 * @return 자원 생성에 성공하면 빈 결과, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> CreateResources(AssetSubsystem* assets, const GPUDevice& device);

		/**
		 * @brief 현재 파티클 모드에 맞는 인스턴스 그리기 명령을 기록합니다.
		 * @param[in,out] commands 렌더링 명령을 기록할 버퍼
		 */
		void DrawParticles(GPUCommandBuffer& commands) const;

		/**
		 * @brief 파티클 쓰기 버퍼와 시뮬레이션 상수를 바인딩하는 루트 서명.
		 */
		Microsoft::WRL::ComPtr<ID3D12RootSignature> computeRootSignature;

		/**
		 * @brief 파티클 상태를 갱신할 컴퓨트 파이프라인.
		 */
		std::optional<GPUComputePipeline> computePipeline;

		/**
		 * @brief 현재 파티클 모드의 인스턴스를 그릴 그래픽 파이프라인.
		 */
		std::optional<GPUGraphicsPipeline> graphicsPipeline;

		/**
		 * @brief 파티클별 위치, 속도와 수명을 보관하는 GPU 버퍼.
		 */
		std::optional<GPUBuffer> particleBuffer;

		/**
		 * @brief 시뮬레이션이 마지막으로 기록된 프레임 번호.
		 */
		std::optional<U32> lastSimulatedFrame;

		/**
		 * @brief 파편 인스턴스에 사용할 메시.
		 */
		const MeshAsset* debrisMesh = nullptr;

		/**
		 * @brief 파편 표면의 기본색 텍스처.
		 */
		const TextureAsset* debrisBaseColor = nullptr;

		/**
		 * @brief 파편 표면의 거칠기 텍스처.
		 */
		const TextureAsset* debrisRoughness = nullptr;

		/**
		 * @brief 파편 방출 후 경과한 시간(초).
		 */
		F32 burstAge = 0.0f;

		/**
		 * @brief 파편 효과를 제거할 때 호출할 콜백.
		 */
		Action<> onBurstComplete;
	};
}
