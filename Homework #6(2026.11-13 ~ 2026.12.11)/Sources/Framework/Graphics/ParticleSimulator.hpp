/**
 * @file
 * @brief GPU 파티클 시뮬레이션과 단발 효과의 생명주기 인터페이스를 선언합니다.
 */

#pragma once

#include <expected>
#include <optional>
#include <string>

#include <d3d12.h>
#include <wrl/client.h>

#include "../Actors/ComponentBase.hpp"

#include "../Core/Delegate.hpp"
#include "../Core/Types.hpp"

#include "../Math/Vector3D.hpp"

#include "GPUBuffer.hpp"
#include "GPUComputePipeline.hpp"

namespace TUK
{
	class GPUDevice;
	class ShaderAsset;

	/**
	 * @enum ParticleMode
	 * @brief 파티클 컴퓨트 셰이더에 전달할 방출 모드를 정의합니다.
	 * @note 열거형 값은 컴퓨트 셰이더의 방출 모드 값과 일치해야 합니다.
	 */
	enum class ParticleMode : U32
	{
		/**
		 * @brief 반복해서 상승하는 분수를 의미합니다.
		 */
		FOUNTAIN = 0,

		/**
		 * @brief 사방으로 흩어지는 단발 파편을 의미합니다.
		 */
		DEBRIS = 1,

		/**
		 * @brief 지정 방향으로 퍼지는 단발 연기를 의미합니다.
		 */
		SMOKE = 2,

		/**
		 * @brief 중심에서 연달아 방출되는 단발 폭발을 의미합니다.
		 */
		EXPLOSION = 3
	};

	/**
	 * @struct ParticleEmissionSettings
	 * @brief 방출기별 파티클 수와 수명 설정을 정의합니다.
	 */
	struct ParticleEmissionSettings final
	{
		/**
		 * @brief 방출기가 할당하고 갱신할 파티클 수.
		 */
		U32 particleCount = 0;

		/**
		 * @brief 개별 파티클 수명의 최솟값(초).
		 */
		F32 minLifetime = 0.0f;

		/**
		 * @brief 개별 파티클 수명의 최댓값(초).
		 */
		F32 maxLifetime = 0.0f;

		/**
		 * @brief 단발 효과가 종료될 때까지의 시간(초). 반복 모드에는 사용하지 않습니다.
		 */
		F32 burstDuration = 0.0f;

		/**
		 * @brief 중심 폭발의 수명(초). 0이면 다른 폭발 입자와 같은 범위를 사용합니다.
		 */
		F32 primaryLifetime = 0.0f;
	};

	/**
	 * @struct ParticleMotionSettings
	 * @brief 방출기별 초기 속도와 수직 가속도를 정의합니다.
	 */
	struct ParticleMotionSettings final
	{
		/**
		 * @brief 초기 수평 확산 속도의 최솟값.
		 */
		F32 minSpreadSpeed = 0.35f;

		/**
		 * @brief 초기 수평 확산 속도의 최댓값.
		 */
		F32 maxSpreadSpeed = 2.1f;

		/**
		 * @brief 초기 수직 속도의 최솟값.
		 */
		F32 minRiseSpeed = 4.8f;

		/**
		 * @brief 초기 수직 속도의 최댓값.
		 */
		F32 maxRiseSpeed = 6.4f;

		/**
		 * @brief Y축 수직 가속도. 음수는 아래 방향, 0은 가속도 없음.
		 */
		F32 gravity = -4.5f;

		/**
		 * @brief 중심 폭발 입자의 초기 수직 속도.
		 */
		F32 primaryRiseSpeed = 0.0f;
	};

	/**
	 * @struct ParticleFountainSettings
	 * @brief 분수의 초기 입자 상태를 정의합니다.
	 */
	struct ParticleFountainSettings final
	{
		/**
		 * @brief 첫 갱신 때 분산시킬 입자 수명의 비율. 0이면 함께 시작합니다.
		 */
		F32 initialAgeSpread = 1.0f;
	};

	/**
	 * @struct ParticleSmokeSettings
	 * @brief 포구 연기의 방출 시차와 전진 이동을 정의합니다.
	 */
	struct ParticleSmokeSettings final
	{
		/**
		 * @brief 같은 포구에서 방출되는 입자의 최대 시차(초).
		 */
		F32 maxSpawnDelay = 0.10f;

		/**
		 * @brief 발사 방향으로 감속하며 전진할 거리의 최솟값.
		 */
		F32 minForwardDistance = 0.7f;

		/**
		 * @brief 발사 방향으로 감속하며 전진할 거리의 최댓값.
		 */
		F32 maxForwardDistance = 1.55f;

		/**
		 * @brief 포구 방향 이동이 감속하는 비율.
		 */
		F32 forwardDamping = 5.0f;
	};

	/**
	 * @struct ParticleExplosionSettings
	 * @brief 주변 폭발의 배치 반경과 방출 간격을 정의합니다.
	 */
	struct ParticleExplosionSettings final
	{
		/**
		 * @brief 주변 폭발이 차례로 시작하는 기준 시간 구간(초).
		 */
		F32 sequenceDuration = 0.33f;

		/**
		 * @brief 주변 폭발의 시작에 덧붙일 최대 시차(초).
		 */
		F32 maxSpawnJitter = 0.035f;

		/**
		 * @brief 폭발 중심에서 주변 입자의 최초 위치까지의 최소 거리.
		 */
		F32 minInitialRadius = 1.1f;

		/**
		 * @brief 폭발 중심에서 주변 입자의 최초 위치까지의 최대 거리.
		 */
		F32 maxInitialRadius = 2.8f;
	};

	/**
	 * @class ParticleSimulator
	 * @brief 컴퓨트 셰이더로 파티클을 갱신하고 단발 효과의 수명을 관리하는 기능을 제공합니다.
	 */
	class ParticleSimulator final : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 첫 갱신에 앞서 컴퓨트 파이프라인과 파티클 버퍼를 준비할 때 호출됩니다.
		 * @param[in,out] context 그래픽 장치에 접근할 시스템 컨텍스트
		 */
		void OnStart(SystemContext& context) override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param[in,out] context 프레임 시간에 접근할 시스템 컨텍스트
		 */
		void OnUpdate(SystemContext& context) override;

		/**
		 * @brief 월드의 카메라 렌더링에 앞서 호출됩니다.
		 * @param[in,out] context 프레임 시간과 명령 버퍼에 접근할 시스템 컨텍스트
		 */
		void OnPreRender(SystemContext& context) override;

		/**
		 * @brief 파티클을 갱신하는 컴퓨트 셰이더를 반환합니다.
		 * @return 설정한 컴퓨트 셰이더, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const ShaderAsset* GetComputeShader() const noexcept;

		/**
		 * @brief 파티클을 갱신할 컴퓨트 셰이더를 설정합니다.
		 * @param[in] value 컴퓨트 파이프라인 생성에 사용할 셰이더
		 * @pre 첫 갱신 전에 호출해야 합니다.
		 */
		void SetComputeShader(const ShaderAsset* value) noexcept;

		/**
		 * @brief 파티클 방출 모드를 반환합니다.
		 * @return 현재 방출 모드
		 */
		[[nodiscard]] ParticleMode GetMode() const noexcept;

		/**
		 * @brief 파티클 방출 모드를 설정합니다.
		 * @param[in] value 파티클의 이동 및 반복 방식을 정할 모드
		 * @pre 첫 갱신 전에 유효한 방출 모드를 지정해야 합니다.
		 */
		void SetMode(ParticleMode value) noexcept;

		/**
		 * @brief 설정한 파티클 수와 수명을 반환합니다.
		 * @return 현재 방출 설정 참조
		 */
		[[nodiscard]] const ParticleEmissionSettings& GetEmissionSettings() const noexcept;

		/**
		 * @brief 방출기의 파티클 수와 수명을 설정합니다.
		 * @param[in] value 파티클 수, 개별 수명 범위와 단발 효과 재생 시간
		 * @pre 첫 갱신 전에 호출해야 합니다.
		 */
		void SetEmissionSettings(const ParticleEmissionSettings& value) noexcept;

		/**
		 * @brief 설정한 초기 속도와 중력을 반환합니다.
		 * @return 현재 이동 설정 참조
		 */
		[[nodiscard]] const ParticleMotionSettings& GetMotionSettings() const noexcept;

		/**
		 * @brief 방출기의 수평 확산과 초기 상승 속도, 중력을 설정합니다.
		 * @param[in] value 속도 범위와 Y축 수직 가속도
		 * @pre 첫 갱신 전에 호출해야 합니다.
		 */
		void SetMotionSettings(const ParticleMotionSettings& value) noexcept;

		/**
		 * @brief 분수의 초기 상태 설정을 반환합니다.
		 * @return 현재 분수의 초기 상태 설정 참조
		 */
		[[nodiscard]] const ParticleFountainSettings& GetFountainSettings() const noexcept;

		/**
		 * @brief 분수의 초기 상태 설정을 적용합니다.
		 * @param[in] value 새로 적용할 분수의 초기 상태 설정
		 * @pre 첫 갱신 전에 호출해야 합니다.
		 */
		void SetFountainSettings(const ParticleFountainSettings& value) noexcept;

		/**
		 * @brief 포구 연기의 방출과 전진 이동 설정을 반환합니다.
		 * @return 현재 포구 연기의 방출과 전진 이동 설정 참조
		 */
		[[nodiscard]] const ParticleSmokeSettings& GetSmokeSettings() const noexcept;

		/**
		 * @brief 포구 연기의 방출과 전진 이동 설정을 적용합니다.
		 * @param[in] value 새로 적용할 포구 연기의 방출과 전진 이동 설정
		 * @pre 첫 갱신 전에 호출해야 합니다.
		 */
		void SetSmokeSettings(const ParticleSmokeSettings& value) noexcept;

		/**
		 * @brief 주변 폭발의 방출과 배치 설정을 반환합니다.
		 * @return 현재 주변 폭발의 방출과 배치 설정 참조
		 */
		[[nodiscard]] const ParticleExplosionSettings& GetExplosionSettings() const noexcept;

		/**
		 * @brief 주변 폭발의 방출과 배치 설정을 적용합니다.
		 * @param[in] value 새로 적용할 주변 폭발의 방출과 배치 설정
		 * @pre 첫 갱신 전에 호출해야 합니다.
		 */
		void SetExplosionSettings(const ParticleExplosionSettings& value) noexcept;

		/**
		 * @brief 방향성 방출에 사용하는 진행 방향을 반환합니다.
		 * @return 정규화된 월드 공간 진행 방향 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetLaunchDirection() const noexcept;

		/**
		 * @brief 방향성 방출에 사용할 초기 진행 방향을 설정합니다.
		 * @param[in] value 방출기의 월드 공간 진행 방향
		 */
		void SetLaunchDirection(const Vector3D<F32>& value) noexcept;

		/**
		 * @brief 단발 효과가 끝날 때 사용할 콜백을 반환합니다.
		 * @return 현재 완료 콜백 참조, 설정된 콜백이 없으면 빈 콜백
		 */
		[[nodiscard]] const Action<>& GetOnComplete() const noexcept;

		/**
		 * @brief 단발 효과가 종료될 때 호출할 콜백을 설정합니다.
		 * @param[in] callback 소유 액터의 파괴를 예약한 뒤 호출할 콜백
		 */
		void SetOnComplete(Action<> callback) noexcept;

		/**
		 * @brief 파티클 상태를 보관하는 GPU 버퍼를 반환합니다.
		 * @return 할당된 상태 버퍼, 준비되지 않았으면 널 값
		 * @note 렌더링 시 먼저 IsReady()를 확인해야 합니다. 버퍼는 콜백 사이에 COMMON 상태로 유지됩니다.
		 */
		[[nodiscard]] const GPUBuffer* GetParticleBuffer() const noexcept;

		/**
		 * @brief 방출기에 설정한 파티클 수를 반환합니다.
		 * @return 할당하고 갱신할 파티클 수
		 */
		[[nodiscard]] U32 GetParticleCount() const noexcept;

		/**
		 * @brief 렌더링에 사용할 파티클 상태가 준비되었는지 확인합니다.
		 * @return 버퍼를 할당하고 첫 갱신 명령을 기록했는지 여부
		 */
		[[nodiscard]] bool IsReady() const noexcept;

	private:
		/**
		 * @brief 컴퓨트 파이프라인과 파티클 상태 버퍼를 생성합니다.
		 * @param[in] device GPU 자원을 생성할 그래픽 장치
		 * @return 생성에 성공하면 빈 결과, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> CreateResources(const GPUDevice& device);

		/**
		 * @brief 파티클 상태를 갱신하는 컴퓨트 셰이더.
		 */
		const ShaderAsset* computeShader = nullptr;

		/**
		 * @brief 파티클의 이동 및 반복 방식을 정하는 방출 모드.
		 */
		ParticleMode mode = ParticleMode::FOUNTAIN;

		/**
		 * @brief 방출기가 사용할 파티클 수와 수명 설정.
		 */
		ParticleEmissionSettings emissionSettings{};

		/**
		 * @brief 방출에 적용할 초기 속도와 수직 가속도.
		 */
		ParticleMotionSettings motionSettings{};

		/**
		 * @brief 분수의 초기 상태 설정.
		 */
		ParticleFountainSettings fountainSettings{};

		/**
		 * @brief 포구 연기의 방출과 전진 이동 설정.
		 */
		ParticleSmokeSettings smokeSettings{};

		/**
		 * @brief 주변 폭발의 방출과 배치 설정.
		 */
		ParticleExplosionSettings explosionSettings{};

		/**
		 * @brief 방향성 방출에 사용하는 정규화된 월드 공간 방향.
		 */
		Vector3D<F32> launchDirection{};

		/**
		 * @brief 상태 버퍼와 시뮬레이션 상수를 바인딩하는 컴퓨트 루트 시그니처.
		 */
		Microsoft::WRL::ComPtr<ID3D12RootSignature> computeRootSignature;

		/**
		 * @brief 파티클 상태를 갱신하는 컴퓨트 파이프라인.
		 */
		std::optional<GPUComputePipeline> computePipeline;

		/**
		 * @brief 파티클별 위치, 속도와 수명을 보관하는 GPU 버퍼.
		 */
		std::optional<GPUBuffer> particleBuffer;

		/**
		 * @brief 마지막으로 갱신 명령을 기록한 프레임 번호.
		 */
		std::optional<U32> lastSimulatedFrame;

		/**
		 * @brief 단발 효과의 방출 후 경과한 시간(초).
		 */
		F32 burstAge = 0.0f;

		/**
		 * @brief 단발 효과를 종료할 때 호출할 콜백.
		 */
		Action<> onBurstComplete;
	};
}
