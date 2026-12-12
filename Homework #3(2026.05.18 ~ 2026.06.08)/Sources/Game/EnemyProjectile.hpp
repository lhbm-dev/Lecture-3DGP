#pragma once

#include "Framework/Framework.hpp"

/**
 * @class EnemyProjectile
 * @brief 적이 발사한 투사체의 이동 및 충돌을 처리합니다.
 */
class EnemyProjectile final : public TUK::Component
{
public:
	EnemyProjectile() = default;
	~EnemyProjectile() override = default;

	/**
	 * @brief 방향을 지정합니다.
	 * @param[in] newDirection 방향
	 */
	void SetDirection(const TUK::Vector3D& newDirection) noexcept;

	/**
	 * @brief 속도를 지정합니다.
	 * @param newSpeed 속도
	 */
	void SetSpeed(float newSpeed) noexcept;

	/**
	 * @brief 수명을 지정합니다.
	 * @param newLifeTime 수명
	 */
	void SetLifeTime(float newLifeTime) noexcept;

protected:
	/**
	 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
	 */
	void OnAwake() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

	/**
	 * @brief `CollisionEnter`를 알리는 이벤트에 대응합니다.
	 * @param other 연산 또는 비교에 사용할 상대 값
	 */
	void OnCollisionEnter(TUK::Collider* other) override;

private:
	/**
	 * @brief 방향.
	 */
	TUK::Vector3D direction{ TUK::Vector3D::GetForward() };

	/**
	 * @brief 속도.
	 */
	float speed{ 30.0f };

	/**
	 * @brief 수명.
	 */
	float lifeTime{ 2.0f };

	/**
	 * @brief 경과 시간.
	 */
	float elapsedTime{ 0.0f };
};
