/**
 * @file
 * @brief 폭발 효과 파티클의 중력 가속 이동과 자동 소멸을 담당하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class ExplodeParticle
 * @brief 폭발 효과의 파티클 상태를 갱신합니다.
 */
class ExplodeParticle : public TUK::Component
{
public:
	ExplodeParticle() = default;
	~ExplodeParticle() override = default;

	/**
	 * @brief 속도 벡터를 지정합니다.
	 * @param[in] newVelocity 속도 벡터
	 */
	void SetVelocity(const TUK::Vector3D& newVelocity) noexcept;

	/**
	 * @brief 수명을 지정합니다.
	 * @param newLifeTime 수명
	 */
	void SetLifeTime(float newLifeTime) noexcept;

	/**
	 * @brief 중력 가속도를 지정합니다.
	 * @param newGravity 파티클에 적용할 중력 가속도
	 */
	void SetGravity(float newGravity) noexcept;

protected:
	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 * @param deltaTime 이전 갱신 이후 경과 시간
	 */
	void OnUpdate(float deltaTime) override;

private:
	/**
	 * @brief 속도 벡터.
	 */
	TUK::Vector3D velocity{ TUK::Vector3D::GetZero() };

	/**
	 * @brief 수명.
	 */
	float lifeTime{ 0.6f };

	/**
	 * @brief 경과 시간.
	 */
	float elapsedTime{ 0.0f };

	/**
	 * @brief 파티클에 적용할 중력 가속도.
	 */
	float gravity{ -18.0f };
};
