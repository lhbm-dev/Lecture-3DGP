/**
 * @file
 * @brief 폭발 파티클의 이동과 크기 감쇠 소멸을 처리하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class Particle
 * @brief 시간에 따라 파티클의 상태를 갱신합니다.
 */
class Particle final : public TUK::Component
{
public:
	~Particle() override = default;

	/**
	 * @brief 속도 벡터를 반환합니다.
	 * @return 속도 벡터 참조
	 */
	[[nodiscard]] const TUK::Vector3D& GetVelocity() const;

	/**
	 * @brief 속도 벡터를 지정합니다.
	 * @param[in] newVelocity 속도 벡터
	 */
	void SetVelocity(const TUK::Vector3D& newVelocity);

	/**
	 * @brief 수명을 반환합니다.
	 * @return 수명
	 */
	[[nodiscard]] float GetLifetime() const;

	/**
	 * @brief 수명을 지정합니다.
	 * @param newLifetime 수명
	 */
	void SetLifetime(float newLifetime);

protected:
	/**
	 * @brief 소유 객체에 해당 컴포넌트가 연결된 직후 호출됩니다.
	 */
	void OnAttach() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

private:
	/**
	 * @brief 속도 벡터.
	 */
	TUK::Vector3D velocity{ TUK::Vector3D::GetZero() };

	/**
	 * @brief 수명.
	 */
	float lifetime{ 0.6f };

	/**
	 * @brief 경과 시간.
	 */
	float elapsedTime{ 0.0f };

	/**
	 * @brief 초기 스케일.
	 */
	TUK::Vector3D initialScale{ TUK::Vector3D::GetOne() };
};
