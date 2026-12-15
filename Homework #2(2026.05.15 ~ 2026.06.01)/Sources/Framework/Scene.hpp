/**
 * @file
 * @brief 장면 내 게임 객체 수명과 카메라·조명·광선 피킹을 관리하는 장면 클래스를 선언합니다.
 */

#pragma once

#include <memory>
#include <span>
#include <string_view>
#include <vector>

#include "GameObject.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	class Camera;
	class Collider;
	class GameObject;
	class Light;
	class Transform;
	class Quaternion;

	/**
	 * @class Scene
	 * @brief 장면의 게임 객체를 관리하고 갱신 및 렌더링 순서를 조정합니다.
	 */
	class Scene
	{
	public:
		Scene() = default;
		virtual ~Scene() = default;

		Scene(const Scene&) = delete;
		Scene& operator=(const Scene&) = delete;

		Scene(Scene&&) = delete;
		Scene& operator=(Scene&&) = delete;

		/**
		 * @brief 장면 자원과 초기 게임 객체를 불러옵니다.
		 */
		void Load();

		/**
		 * @brief 장면에 속한 게임 객체와 자원을 해제합니다.
		 */
		void Unload();

		/**
		 * @brief 매 프레임 활성 게임 객체를 갱신하고 제거 대기 중인 객체를 처리합니다.
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		void Update(float deltaTime);

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 * @param fixedDeltaTime 고정 갱신 단계의 시간 간격
		 */
		void FixedUpdate(float fixedDeltaTime);

		/**
		 * @brief 활성 카메라와 조명 정보를 설정하고 장면의 렌더러를 실행합니다.
		 */
		void Render();

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate();

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @return 생성한 게임 객체를 가리키는 포인터
		 * @retval nullptr 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		GameObject* Instantiate(const Vector3D& position, const Quaternion& rotation);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] position 위치
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const Vector3D& position);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] rotation 회전
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const Quaternion& rotation);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(Transform* parent);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @param[in] parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 게임 객체를 가리키는 포인터
		 * @retval nullptr 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		GameObject* Instantiate(const Vector3D& position, const Quaternion& rotation, Transform* parent);

		/**
		 * @brief 지정한 게임 객체를 제거 대기 목록에 등록합니다.
		 * @param[in] newGameObject 제거할 게임 객체
		 */
		void Destroy(GameObject* newGameObject);

		/**
		 * @brief 카메라를 추가합니다.
		 * @param[in] newCamera 장면에 등록할 카메라
		 */
		void AddCamera(Camera* newCamera);

		/**
		 * @brief 카메라를 제거합니다.
		 * @param[in] newCamera 장면에서 해제할 카메라
		 */
		void RemoveCamera(Camera* newCamera);

		/**
		 * @brief 조명을 추가합니다.
		 * @param[in] newLight 장면에 등록할 조명
		 */
		void AddLight(Light* newLight);

		/**
		 * @brief 조명을 제거합니다.
		 * @param[in] newLight 장면에서 해제할 조명
		 */
		void RemoveLight(Light* newLight);

		/**
		 * @brief 지정한 광선과 교차하는 가장 가까운 게임 객체를 찾습니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 방향
		 * @param[out] distance 가장 가까운 교차 지점까지의 거리를 저장할 포인터
		 * @return 광선과 교차한 게임 객체 포인터
		 * @retval nullptr 교차한 게임 객체가 없는 경우
		 */
		[[nodiscard]] GameObject* Pick(const Vector3D& rayOrigin, const Vector3D& rayDir, float* distance = nullptr);

		/**
		 * @brief 현재 장면에서 이름이 일치하는 첫 객체를 찾습니다.
		 * @param name 이름
		 * @return 장면 또는 월드가 소유하는 객체를 가리키는 비소유 포인터
		 * @retval nullptr 일치하는 객체가 없는 경우
		 */
		[[nodiscard]] GameObject* FindObjectByName(std::wstring_view name);

		/**
		 * @brief 객체 태그를 기준으로 찾습니다.
		 * @param tag 태그
		 * @return 처리 결과가 가리키는 대상의 포인터
		 * @retval nullptr 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		[[nodiscard]] GameObject* FindObjectByTag(std::wstring_view tag);

		/**
		 * @brief 게임 객체 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const std::unique_ptr<GameObject>> GetGameObjects() const noexcept;

		/**
		 * @brief 장면에 등록된 카메라 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<Camera* const> GetCameras();

		/**
		 * @brief 장면에 등록된 카메라 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const Camera* const> GetCameras() const;

		/**
		 * @brief 장면에 등록된 조명 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<Light* const> GetLights();

		/**
		 * @brief 장면에 등록된 조명 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const Light* const> GetLights() const;

	protected:
		/**
		 * @brief 해당 장면을 불러오는 단계에서 호출됩니다.
		 */
		virtual void OnLoad() = 0;

		/**
		 * @brief 해당 장면을 내리는 단계에서 호출됩니다.
		 */
		virtual void OnUnload() = 0;

	private:
		/**
		 * @brief 제거 대기 큐에 등록된 게임 객체들을 일괄 파괴합니다.
		 */
		void ProcessDestroyQueue();

	protected:
		/**
		 * @brief 장면이 로드되었는지 여부.
		 */
		bool isLoaded{ false };

		/**
		 * @brief 이 객체가 소유하는 게임 객체 목록.
		 */
		std::vector<std::unique_ptr<GameObject>> gameObjects;

		/**
		 * @brief 제거 큐 목록.
		 */
		std::vector<GameObject*> destroyQueue;

		/**
		 * @brief 장면에 등록된 카메라 목록.
		 */
		std::vector<Camera*> cameras;

		/**
		 * @brief 장면에 등록된 조명 목록.
		 */
		std::vector<Light*> lights;
	};
}
