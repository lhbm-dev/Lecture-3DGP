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
		 * @brief `Entered`를 지정합니다.
		 * @param value 새로 설정할 `Entered`
		 */
		void SetEntered(bool value) noexcept;

		/**
		 * @brief `Instantiate`를 처리합니다.
		 * @return 결과에 접근할 참조
		 */
		Entity& Instantiate();

		/**
		 * @brief `Instantiate`를 처리합니다.
		 * @param name 이름
		 * @return 결과에 접근할 참조
		 */
		Entity& Instantiate(std::string_view name);

		/**
		 * @brief `Instantiate`를 처리합니다.
		 * @param name 이름
		 * @param tag 태그
		 * @return 결과에 접근할 참조
		 */
		Entity& Instantiate(std::string_view name, std::string_view tag);

		/**
		 * @brief `Instantiate`를 처리합니다.
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @return 결과에 접근할 참조
		 */
		Entity& Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation);

		/**
		 * @brief `Instantiate`를 처리합니다.
		 * @param[in] position 위치
		 * @return 결과에 접근할 참조
		 */
		Entity& Instantiate(const Vector3D<F32>& position);

		/**
		 * @brief `Instantiate`를 처리합니다.
		 * @param[in] rotation 회전
		 * @return 결과에 접근할 참조
		 */
		Entity& Instantiate(const Quaternion<F32>& rotation);

		/**
		 * @brief `Instantiate`를 처리합니다.
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 결과에 접근할 참조
		 */
		Entity& Instantiate(Transform* parent);

		/**
		 * @brief `Instantiate`를 처리합니다.
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 결과에 접근할 참조
		 */
		Entity& Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation, Transform* parent);

		/**
		 * @brief `World`를 제거합니다.
		 * @param entity 엔티티
		 */
		void Destroy(Entity& entity) noexcept;

		/**
		 * @brief `World`를 제거합니다.
		 * @param entity 엔티티
		 */
		void Destroy(Entity* entity) noexcept;

		/**
		 * @brief 엔티티 목록을 제거합니다.
		 */
		void DestroyEntities();

		/**
		 * @brief 엔티티 목록을 초기화합니다.
		 */
		void ClearEntities();

		/**
		 * @brief 카메라를 추가합니다.
		 * @param camera 카메라
		 */
		void AddCamera(Camera& camera);

		/**
		 * @brief 카메라를 제거합니다.
		 * @param[in] camera 카메라
		 */
		void RemoveCamera(const Camera& camera);

		/**
		 * @brief 엔티티 이름을 기준으로 찾습니다.
		 * @param name 이름
		 * @return 처리 결과가 가리키는 대상의 포인터
		 * @retval 널 포인터 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		[[nodiscard]] Entity* FindEntityByName(std::string_view name) noexcept;

		/**
		 * @brief 엔티티 이름을 기준으로 찾습니다.
		 * @param name 이름
		 * @return 처리 결과가 가리키는 대상의 포인터
		 * @retval 널 포인터 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		[[nodiscard]] const Entity* FindEntityByName(std::string_view name) const noexcept;

		/**
		 * @brief 엔티티 목록 이름을 기준으로 찾습니다.
		 * @param name 이름
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] std::vector<Entity*> FindEntitiesByName(std::string_view name);

		/**
		 * @brief 엔티티 목록 이름을 기준으로 찾습니다.
		 * @param name 이름
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByName(std::string_view name) const;

		/**
		 * @brief 엔티티 태그를 기준으로 찾습니다.
		 * @param tag 태그
		 * @return 처리 결과가 가리키는 대상의 포인터
		 * @retval 널 포인터 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		[[nodiscard]] Entity* FindEntityByTag(std::string_view tag) noexcept;

		/**
		 * @brief 엔티티 태그를 기준으로 찾습니다.
		 * @param tag 태그
		 * @return 처리 결과가 가리키는 대상의 포인터
		 * @retval 널 포인터 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		[[nodiscard]] const Entity* FindEntityByTag(std::string_view tag) const noexcept;

		/**
		 * @brief 엔티티 목록 태그를 기준으로 찾습니다.
		 * @param tag 태그
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] std::vector<Entity*> FindEntitiesByTag(std::string_view tag);

		/**
		 * @brief 엔티티 목록 태그를 기준으로 찾습니다.
		 * @param tag 태그
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByTag(std::string_view tag) const;

		/**
		 * @brief 엔티티 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const std::unique_ptr<Entity>> GetEntities() const noexcept;

		/**
		 * @brief 해당 월드를 그릴 때 사용할 카메라 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 카메라 목록
		 */
		[[nodiscard]] std::span<Camera* const> GetCameras() noexcept;

		/**
		 * @brief 해당 월드를 그릴 때 사용할 카메라 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 카메라 목록
		 */
		[[nodiscard]] std::span<const Camera* const> GetCameras() const noexcept;

	private:
		/**
		 * @brief `Entered` 여부.
		 */
		bool isEntered = false;

		/**
		 * @brief 이 객체가 소유하는 엔티티 목록.
		 */
		std::vector<std::unique_ptr<Entity>> entities{};

		/**
		 * @brief `cameras`.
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
