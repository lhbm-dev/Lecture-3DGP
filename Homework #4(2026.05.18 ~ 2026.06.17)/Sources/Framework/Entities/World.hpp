/**
 * @file
 * @brief 엔티티와 활성 카메라를 관리하는 `World` 클래스를 선언합니다.
 */

#pragma once

#include <memory>
#include <memory_resource>
#include <span>
#include <string_view>
#include <vector>

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#define TUK_FRAMEWORK_WORLD using World::World

namespace TUK
{
	class Camera;
	class Entity;
	class Transform;

	/**
	 * @class World
	 * @brief 엔티티, 활성 카메라와 광원을 보관하며 월드의 갱신 및 렌더링 순서를 관리합니다.
	 */
	class World
	{
	public:
		World() noexcept = default;
		virtual ~World() noexcept = default;

		World(const World&) = delete;
		World& operator=(const World&) = delete;

		World(World&&) = delete;
		World& operator=(World&&) = delete;

		/**
		 * @brief 해당 월드에 들어갈 때 호출됩니다.
		 */
		virtual void OnEnter();

		/**
		 * @brief 해당 월드를 벗어날 때 호출됩니다.
		 */
		virtual void OnExit();

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 */
		virtual void OnFixedUpdate();

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate();

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 */
		virtual void OnLateUpdate();

		/**
		 * @brief 해당 월드에 진입한 상태인지 확인합니다.
		 * @return 해당 월드의 진입 여부
		 */
		[[nodiscard]] bool IsEntered() const noexcept;

		/**
		 * @brief 해당 월드의 진입 상태를 설정합니다.
		 * @param[in] value 설정할 진입 여부
		 */
		void SetEntered(bool value) noexcept;

		/**
		 * @brief 기본 설정으로 새 엔티티를 생성해 해당 월드에 추가합니다.
		 * @return 생성된 엔티티 참조
		 */
		Entity& Instantiate();

		/**
		 * @brief 지정한 이름으로 새 엔티티를 생성해 해당 월드에 추가합니다.
		 * @param[in] name 설정할 엔티티 이름
		 * @return 생성된 엔티티 참조
		 */
		Entity& Instantiate(std::string_view name);

		/**
		 * @brief 지정한 이름과 태그로 새 엔티티를 생성해 해당 월드에 추가합니다.
		 * @param[in] name 설정할 엔티티 이름
		 * @param[in] tag 설정할 엔티티 태그
		 * @return 생성된 엔티티 참조
		 */
		Entity& Instantiate(std::string_view name, std::string_view tag);

		/**
		 * @brief 지정한 로컬 위치와 회전을 갖는 `Transform` 포함 엔티티를 생성합니다.
		 * @param[in] position 초기 로컬 위치
		 * @param[in] rotation 초기 로컬 회전
		 * @return 생성된 엔티티 참조
		 */
		Entity& Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 로컬 위치를 갖는 `Transform` 포함 엔티티를 생성합니다.
		 * @param[in] position 초기 로컬 위치
		 * @return 생성된 엔티티 참조
		 */
		Entity& Instantiate(const Vector3D<F32>& position);

		/**
		 * @brief 지정한 로컬 회전을 갖는 `Transform` 포함 엔티티를 생성합니다.
		 * @param[in] rotation 초기 로컬 회전
		 * @return 생성된 엔티티 참조
		 */
		Entity& Instantiate(const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 부모 변환 아래에 배치되는 `Transform` 포함 엔티티를 생성합니다.
		 * @param[in,out] parent 연결할 부모 변환 포인터
		 * @return 생성된 엔티티 참조
		 */
		Entity& Instantiate(Transform* parent);

		/**
		 * @brief 지정한 로컬 위치·회전 및 부모 변환을 갖는 `Transform` 포함 엔티티를 생성합니다.
		 * @param[in] position 초기 로컬 위치
		 * @param[in] rotation 초기 로컬 회전
		 * @param[in,out] parent 연결할 부모 변환 포인터
		 * @return 생성된 엔티티 참조
		 */
		Entity& Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation, Transform* parent);

		/**
		 * @brief 지정한 엔티티에 제거를 요청합니다.
		 * @param[in,out] entity 제거할 엔티티 참조
		 */
		void Destroy(Entity& entity) noexcept;

		/**
		 * @brief 지정한 엔티티 포인터가 유효하면 제거를 요청합니다.
		 * @param[in,out] entity 제거할 엔티티 포인터
		 */
		void Destroy(Entity* entity) noexcept;

		/**
		 * @brief 제거가 요청된 엔티티와 컴포넌트를 정리합니다.
		 */
		void DestroyEntities();

		/**
		 * @brief 해당 월드의 모든 엔티티를 즉시 제거하고 목록을 비웁니다.
		 */
		void ClearEntities();

		/**
		 * @brief 해당 월드의 렌더링에 참여할 카메라를 등록합니다.
		 * @param[in,out] camera 등록할 카메라 참조
		 */
		void AddCamera(Camera& camera);

		/**
		 * @brief 해당 월드의 렌더링 목록에서 지정한 카메라를 해제합니다.
		 * @param[in] camera 해제할 카메라 상수 참조
		 */
		void RemoveCamera(const Camera& camera);

		/**
		 * @brief 지정한 이름과 일치하고 유효한 첫 번째 엔티티를 조회합니다.
		 * @param[in] name 검색할 엔티티 이름
		 * @return 일치하는 엔티티의 비소유 포인터
		 * @retval nullptr 조건에 맞는 유효한 엔티티가 없는 경우
		 */
		[[nodiscard]] Entity* FindEntityByName(std::string_view name) noexcept;

		/**
		 * @brief 지정한 이름과 일치하고 유효한 첫 번째 엔티티를 조회합니다.
		 * @param[in] name 검색할 엔티티 이름
		 * @return 일치하는 엔티티의 비소유 상수 포인터
		 * @retval nullptr 조건에 맞는 유효한 엔티티가 없는 경우
		 */
		[[nodiscard]] const Entity* FindEntityByName(std::string_view name) const noexcept;

		/**
		 * @brief 지정한 이름과 일치하고 유효한 모든 엔티티를 조회합니다.
		 * @param[in] name 검색할 엔티티 이름
		 * @return 일치하는 엔티티 포인터 목록
		 */
		[[nodiscard]] std::vector<Entity*> FindEntitiesByName(std::string_view name);

		/**
		 * @brief 지정한 이름과 일치하고 유효한 모든 엔티티를 조회합니다.
		 * @param[in] name 검색할 엔티티 이름
		 * @return 일치하는 엔티티 상수 포인터 목록
		 */
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByName(std::string_view name) const;

		/**
		 * @brief 지정한 태그와 일치하고 유효한 첫 번째 엔티티를 조회합니다.
		 * @param[in] tag 검색할 엔티티 태그
		 * @return 일치하는 엔티티의 비소유 포인터
		 * @retval nullptr 조건에 맞는 유효한 엔티티가 없는 경우
		 */
		[[nodiscard]] Entity* FindEntityByTag(std::string_view tag) noexcept;

		/**
		 * @brief 지정한 태그와 일치하고 유효한 첫 번째 엔티티를 조회합니다.
		 * @param[in] tag 검색할 엔티티 태그
		 * @return 일치하는 엔티티의 비소유 상수 포인터
		 * @retval nullptr 조건에 맞는 유효한 엔티티가 없는 경우
		 */
		[[nodiscard]] const Entity* FindEntityByTag(std::string_view tag) const noexcept;

		/**
		 * @brief 지정한 태그와 일치하고 유효한 모든 엔티티를 조회합니다.
		 * @param[in] tag 검색할 엔티티 태그
		 * @return 일치하는 엔티티 포인터 목록
		 */
		[[nodiscard]] std::vector<Entity*> FindEntitiesByTag(std::string_view tag);

		/**
		 * @brief 지정한 태그와 일치하고 유효한 모든 엔티티를 조회합니다.
		 * @param[in] tag 검색할 엔티티 태그
		 * @return 일치하는 엔티티 상수 포인터 목록
		 */
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByTag(std::string_view tag) const;

		/**
		 * @brief 해당 월드가 소유하는 엔티티 목록의 읽기 전용 뷰를 반환합니다.
		 * @return 내부 엔티티 소유 포인터 배열에 대한 뷰
		 */
		[[nodiscard]] std::span<const std::unique_ptr<Entity>> GetEntities() const noexcept;

		/**
		 * @brief 해당 월드를 그릴 때 사용할 카메라 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 카메라 포인터 뷰
		 */
		[[nodiscard]] std::span<Camera* const> GetCameras() noexcept;

		/**
		 * @brief 해당 월드를 그릴 때 사용할 카메라 목록의 읽기 전용 뷰를 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 카메라 상수 포인터 뷰
		 */
		[[nodiscard]] std::span<const Camera* const> GetCameras() const noexcept;

	private:
		/**
		 * @brief 월드 진입 콜백이 이미 실행되었는지 여부.
		 */
		bool isEntered = false;

		/**
		 * @brief 해당 월드가 소유하는 엔티티 목록.
		 */
		std::vector<std::unique_ptr<Entity>> entities{};

		/**
		 * @brief 해당 월드의 렌더링에 참여하는 카메라 목록.
		 */
		std::vector<Camera*> cameras{};
	};

	inline void World::OnEnter()
	{
	}

	inline void World::OnExit()
	{
	}

	inline void World::OnFixedUpdate()
	{
	}

	inline void World::OnUpdate()
	{
	}

	inline void World::OnLateUpdate()
	{
	}

	inline bool World::IsEntered() const noexcept
	{
		return isEntered;
	}

	inline void World::SetEntered(bool value) noexcept
	{
		isEntered = value;
	}

	inline std::span<const std::unique_ptr<Entity>> World::GetEntities() const noexcept
	{
		return entities;
	}

	inline std::span<Camera* const> World::GetCameras() noexcept
	{
		return cameras;
	}

	inline std::span<const Camera* const> World::GetCameras() const noexcept
	{
		return cameras;
	}
}
