/**
 * @file
 * @brief 플레이어와 적 제트기가 공유하는 이동 설정과 발사체 생성을 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

#include "Framework/Actors.hpp"

namespace TUK
{
	class MaterialAsset;
	class MeshAsset;
	class Transform;
}

class ProjectileController;

/**
 * @class JetControllerBase
 * @brief 플레이어와 적 제트기가 공유하는 이동 설정과 발사체 생성을 제공합니다.
 */
class JetControllerBase : public TUK::ComponentBase
{
public:
	using ComponentBase::ComponentBase;

	/**
	 * @brief 제트기의 기본 이동 속도를 반환합니다.
	 * @return 기본 이동 속도
	 */
	[[nodiscard]] TUK::F32 GetMoveSpeed() const noexcept;

	/**
	 * @brief 제트기의 기본 이동 속도를 설정합니다.
	 * @param[in] value 기본 이동 속도
	 */
	void SetMoveSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 제트기의 회전 속도를 반환합니다.
	 * @return 회전 속도
	 */
	[[nodiscard]] TUK::F32 GetRotationSpeed() const noexcept;

	/**
	 * @brief 제트기의 회전 속도를 설정합니다.
	 * @param[in] value 회전 속도
	 */
	void SetRotationSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 기체가 상승할 수 있는 최대 월드 고도를 반환합니다.
	 * @return 최대 상승 고도(월드 Y)
	 */
	[[nodiscard]] TUK::F32 GetMaxAltitude() const noexcept;

	/**
	 * @brief 기체가 상승할 수 있는 최대 월드 고도를 설정합니다.
	 * @param[in] value 새로 설정할 최대 상승 고도(월드 Y)
	 */
	void SetMaxAltitude(TUK::F32 value) noexcept;

	/**
	 * @brief 제트기가 발사하는 발사체의 비행 속도를 반환합니다.
	 * @return 발사체 비행 속도
	 */
	[[nodiscard]] TUK::F32 GetProjectileSpeed() const noexcept;

	/**
	 * @brief 제트기가 발사하는 발사체의 비행 속도를 설정합니다.
	 * @param[in] value 발사체 비행 속도
	 */
	void SetProjectileSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 제트기가 발사하는 발사체의 최대 수명을 반환합니다.
	 * @return 발사체 최대 수명(초)
	 */
	[[nodiscard]] TUK::F32 GetProjectileLifetime() const noexcept;

	/**
	 * @brief 제트기가 발사하는 발사체의 최대 수명을 설정합니다.
	 * @param[in] value 발사체 최대 수명(초)
	 */
	void SetProjectileLifetime(TUK::F32 value) noexcept;

	/**
	 * @brief 제트기가 발사하는 발사체의 Y축 중력 가속도를 반환합니다.
	 * @return 발사체 중력 가속도
	 */
	[[nodiscard]] TUK::F32 GetProjectileGravity() const noexcept;

	/**
	 * @brief 제트기가 발사하는 발사체의 Y축 중력 가속도를 설정합니다.
	 * @param[in] value 발사체 중력 가속도
	 */
	void SetProjectileGravity(TUK::F32 value) noexcept;

	/**
	 * @brief 지정한 메시와 머티리얼을 발사할 투사체에 연결합니다.
	 * @param[in] mesh 투사체 메시
	 * @param[in] material 투사체 머티리얼
	 */
	void SetProjectileAssets(const TUK::MeshAsset* mesh, const TUK::MaterialAsset* material) noexcept;

	/**
	 * @brief 기체 로컬 좌표의 총구 오프셋을 반환합니다.
	 * @return 총구 오프셋
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetMuzzleOffset() const noexcept;

	/**
	 * @brief 기체 로컬 좌표의 총구 오프셋을 설정합니다.
	 * @param[in] value 총구 오프셋
	 */
	void SetMuzzleOffset(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 포구 섬광 빌보드의 한 변 길이를 반환합니다.
	 * @return 포구 섬광 빌보드의 한 변 길이(월드 단위)
	 */
	[[nodiscard]] TUK::F32 GetMuzzleFlashSize() const noexcept;

	/**
	 * @brief 다음 발사부터 적용할 섬광 빌보드의 한 변 길이를 설정합니다.
	 * @param[in] value 포구 섬광 빌보드의 한 변 길이(월드 단위)
	 */
	void SetMuzzleFlashSize(TUK::F32 value) noexcept;

	/**
	 * @brief 포구 섬광의 재생 시간을 반환합니다.
	 * @return 포구 섬광의 재생 시간(초)
	 */
	[[nodiscard]] TUK::F32 GetMuzzleFlashDuration() const noexcept;

	/**
	 * @brief 다음 발사부터 적용할 섬광 재생 시간을 설정합니다.
	 * @param[in] value 포구 섬광의 재생 시간(초)
	 */
	void SetMuzzleFlashDuration(TUK::F32 value) noexcept;

	/**
	 * @brief 포구 섬광 점광원의 초기 밝기를 반환합니다.
	 * @return 포구 섬광 점광원의 초기 밝기
	 */
	[[nodiscard]] TUK::F32 GetMuzzleFlashLightIntensity() const noexcept;

	/**
	 * @brief 다음 발사부터 적용할 점광원의 초기 밝기를 설정합니다.
	 * @param[in] value 포구 섬광 점광원의 초기 밝기
	 */
	void SetMuzzleFlashLightIntensity(TUK::F32 value) noexcept;

	/**
	 * @brief 포구 섬광 크기에 곱할 점광원 범위 배율을 반환합니다.
	 * @return 포구 섬광 크기에 곱할 점광원 범위 배율
	 */
	[[nodiscard]] TUK::F32 GetMuzzleFlashLightRangeScale() const noexcept;

	/**
	 * @brief 다음 발사부터 섬광 크기에 곱할 점광원 범위 배율을 설정합니다.
	 * @param[in] value 포구 섬광 크기에 곱할 점광원 범위 배율
	 */
	void SetMuzzleFlashLightRangeScale(TUK::F32 value) noexcept;

	/**
	 * @brief 포구 섬광 점광원의 색상을 반환합니다.
	 * @return 점광원의 RGBA 색상
	 */
	[[nodiscard]] const TUK::ColorRGBA<TUK::F32>& GetMuzzleFlashLightColor() const noexcept;

	/**
	 * @brief 다음 발사부터 적용할 점광원 색상을 설정합니다.
	 * @param[in] value 점광원의 RGBA 색상
	 */
	void SetMuzzleFlashLightColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept;

	/**
	 * @brief 포구 섬광 점광원의 밝기 감쇠 지수를 반환합니다.
	 * @return 밝기 계산에서 남은 재생 비율에 적용하는 지수
	 */
	[[nodiscard]] TUK::F32 GetMuzzleFlashLightFadeExponent() const noexcept;

	/**
	 * @brief 다음 발사부터 적용할 밝기 감쇠 지수를 설정합니다.
	 * @param[in] value 밝기 감쇠 지수. 클수록 재생 초반에 밝기가 더 빠르게 줄어듭니다.
	 * @note 유한한 양수만 적용합니다.
	 */
	void SetMuzzleFlashLightFadeExponent(TUK::F32 value) noexcept;

protected:
	/**
	 * @enum EProjectileSide
	 * @brief 발사체의 소속을 정의합니다.
	 */
	enum class EProjectileSide
	{
		/**
		 * @brief 플레이어 제트기의 발사체를 의미합니다.
		 */
		PLAYER,

		/**
		 * @brief 적 제트기의 발사체를 의미합니다.
		 */
		ENEMY
	};

	JetControllerBase(
		TUK::Actor*                    owner,
		TUK::F32                       initialMoveSpeed,
		TUK::F32                       initialRotationSpeed,
		const TUK::Vector3D<TUK::F32>& initialMuzzleOffset) noexcept;

	/**
	 * @brief 기체 변환을 기준으로 총구의 월드 위치를 계산합니다.
	 * @param[in] transform 기체 변환
	 * @return 총구의 월드 위치
	 */
	[[nodiscard]] TUK::Vector3D<TUK::F32> GetMuzzleWorldPosition(const TUK::Transform* transform) const noexcept;

	/**
	 * @brief 지정한 위치와 방향으로 소속에 맞는 발사체를 생성합니다.
	 * @param[in] position 발사 위치
	 * @param[in] aimRotation 발사 방향의 회전
	 * @param[in] side 발사체의 소속
	 * @param[in] emitFlash 발사 위치에서 포구 섬광을 생성할지 여부
	 */
	void SpawnProjectile(
		const TUK::Vector3D<TUK::F32>&   position,
		const TUK::Quaternion<TUK::F32>& aimRotation,
		EProjectileSide                  side,
		bool                             emitFlash = true);

	/**
	 * @brief 공통 외형과 충돌 설정을 적용한 발사체를 생성합니다.
	 * @param[in] position 발사 위치
	 * @param[in] aimRotation 발사 방향의 회전
	 * @param[in] side 발사체의 소속
	 * @return 생성된 발사체 제어 컴포넌트, 에셋이 없으면 널 포인터
	 */
	[[nodiscard]] ProjectileController* CreateProjectile(
		const TUK::Vector3D<TUK::F32>&   position,
		const TUK::Quaternion<TUK::F32>& aimRotation,
		EProjectileSide                  side);

private:
	/**
	 * @brief 기본 최대 상승 고도(월드 Y).
	 */
	static constexpr TUK::F32 DEFAULT_MAX_FLIGHT_ALTITUDE = 88.0f;

	/**
	 * @brief 추적탄 점광원을 부착할 발사 주기(발).
	 */
	static constexpr TUK::U32 TRACER_SHOT_INTERVAL = 5;

	/**
	 * @brief 포구의 월드 위치에 섬광 빌보드와 점광원을 생성합니다.
	 * @param[in] position 포구의 월드 위치
	 */
	void SpawnMuzzleFlash(const TUK::Vector3D<TUK::F32>& position);

	/**
	 * @brief 제트기의 기본 이동 속도.
	 */
	TUK::F32 moveSpeed = 0.0f;

	/**
	 * @brief 제트기의 회전 속도.
	 */
	TUK::F32 rotationSpeed = 0.0f;

	/**
	 * @brief 기체가 상승할 수 있는 최대 월드 고도.
	 */
	TUK::F32 maxAltitude = DEFAULT_MAX_FLIGHT_ALTITUDE;

	/**
	 * @brief 발사체 속도.
	 */
	TUK::F32 projectileSpeed = 160.0f;

	/**
	 * @brief 발사체 수명.
	 */
	TUK::F32 projectileLifetime = 5.0f;

	/**
	 * @brief 발사체 Y축 중력 가속도.
	 */
	TUK::F32 projectileGravity = -9.81f;

	/**
	 * @brief 기체 로컬 좌표의 총구 오프셋.
	 */
	TUK::Vector3D<TUK::F32> muzzleOffset{};

	/**
	 * @brief 포구 섬광 빌보드의 한 변 길이(월드 단위).
	 */
	TUK::F32 muzzleFlashSize = 8.5f;

	/**
	 * @brief 포구 섬광의 재생 시간(초).
	 */
	TUK::F32 muzzleFlashDuration = 0.12f;

	/**
	 * @brief 포구 섬광 점광원의 초기 밝기.
	 */
	TUK::F32 muzzleFlashLightIntensity = 21.0f;

	/**
	 * @brief 포구 섬광 크기에 곱할 점광원 범위 배율.
	 */
	TUK::F32 muzzleFlashLightRangeScale = 3.0f;

	/**
	 * @brief 포구 섬광 점광원의 RGBA 색상.
	 */
	TUK::ColorRGBA<TUK::F32> muzzleFlashLightColor{ 1.0f, 0.74f, 0.38f, 1.0f };

	/**
	 * @brief 밝기 계산에서 남은 재생 비율에 적용하는 지수.
	 */
	TUK::F32 muzzleFlashLightFadeExponent = 2.0f;

	/**
	 * @brief 발사체를 그릴 메시.
	 */
	const TUK::MeshAsset* projectileMesh = nullptr;

	/**
	 * @brief 발사체를 그릴 머티리얼.
	 */
	const TUK::MaterialAsset* projectileMaterial = nullptr;

	/**
	 * @brief 추적탄 주기를 계산하기 위해 누적한 발사 횟수.
	 */
	TUK::U32 firedShotCount = 0;
};
