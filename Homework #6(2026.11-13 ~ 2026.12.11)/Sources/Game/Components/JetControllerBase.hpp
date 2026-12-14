/**
 * @file
 * @brief 플레이어와 적 제트기가 공유하는 이동 설정과 발사체 생성을 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

#include "Framework/Objects.hpp"

namespace TUK
{
	class MaterialAsset;
	class MeshAsset;
	class Transform;
}

/**
 * @class JetControllerBase
 * @brief 플레이어와 적 제트기가 공유하는 이동 설정과 발사체 생성을 제공합니다.
 */
class JetControllerBase : public TUK::Component
{
public:
	JetControllerBase(const JetControllerBase&) = delete;
	JetControllerBase& operator=(const JetControllerBase&) = delete;

	JetControllerBase(JetControllerBase&&) = delete;
	JetControllerBase& operator=(JetControllerBase&&) = delete;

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
	 * @brief 기체 로컬 좌표의 총구 오프셋을 반환합니다.
	 * @return 총구 오프셋
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetMuzzleOffset() const noexcept;

	/**
	 * @brief 기체 로컬 좌표의 총구 오프셋을 설정합니다.
	 * @param[in] value 총구 오프셋
	 */
	void SetMuzzleOffset(const TUK::Vector3D<TUK::F32>& value) noexcept;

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

	/**
	 * @brief 제트기별 기본 속도와 총구 위치를 적용합니다.
	 * @param[in] owner 제트기 엔티티
	 * @param[in] initialMoveSpeed 기본 이동 속도
	 * @param[in] initialRotationSpeed 기본 회전 속도
	 * @param[in] initialMuzzleOffset 기체 로컬 좌표의 총구 오프셋
	 */
	JetControllerBase(
		TUK::Entity*                   owner,
		TUK::F32                       initialMoveSpeed,
		TUK::F32                       initialRotationSpeed,
		const TUK::Vector3D<TUK::F32>& initialMuzzleOffset) noexcept;

	/**
	 * @brief 해당 컴포넌트의 첫 갱신 직전에 호출됩니다.
	 * @param[in,out] context 발사체 에셋을 불러올 시스템 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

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
	 */
	void SpawnProjectile(
		const TUK::Vector3D<TUK::F32>&   position,
		const TUK::Quaternion<TUK::F32>& aimRotation,
		EProjectileSide                  side);

private:
	/**
	 * @brief 제트기의 기본 이동 속도.
	 */
	TUK::F32 moveSpeed = 0.0f;

	/**
	 * @brief 제트기의 회전 속도.
	 */
	TUK::F32 rotationSpeed = 0.0f;

	/**
	 * @brief 발사체 속도.
	 */
	TUK::F32 projectileSpeed = 160.0f;

	/**
	 * @brief 발사체 수명.
	 */
	TUK::F32 projectileLifetime = 5.0f;

	/**
	 * @brief 기체 로컬 좌표의 총구 오프셋.
	 */
	TUK::Vector3D<TUK::F32> muzzleOffset{};

	/**
	 * @brief 발사체를 그릴 메시.
	 */
	const TUK::MeshAsset* projectileMesh = nullptr;

	/**
	 * @brief 발사체를 그릴 머티리얼.
	 */
	const TUK::MaterialAsset* projectileMaterial = nullptr;
};
