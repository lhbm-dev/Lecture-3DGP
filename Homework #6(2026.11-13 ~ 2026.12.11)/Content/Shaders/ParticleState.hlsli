/**
 * @file
 * @brief 파티클 갱신과 그리기가 공유하는 상태 레이아웃을 선언합니다.
 */

/**
 * @struct ParticleState
 * @brief 컴퓨트와 정점 단계에서 공유하는 파티클 상태를 정의합니다.
 */
struct ParticleState
{
	/**
	 * @brief 방출기 기준 위치와 생성 후 경과 시간.
	 */
	float4 positionAge;

	/**
	 * @brief 현재 속도와 전체 수명.
	 */
	float4 velocityLifetime;
};
