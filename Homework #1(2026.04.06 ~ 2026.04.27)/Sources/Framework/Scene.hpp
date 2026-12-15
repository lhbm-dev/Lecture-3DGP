/**
 * @file
 * @brief 장면의 객체·카메라 수명과 갱신·렌더링 순서를 관리하는 장면 클래스를 선언합니다.
 */

#pragma once

#include "Object.hpp"

namespace TUK
{
	class Camera;

	/**
	 * @class Scene
	 * @brief 장면의 게임 객체를 관리하고 갱신 및 렌더링 순서를 조정합니다.
	 */
	class Scene
	{
	public:
		virtual ~Scene() = default;

		/**
		 * @brief 해당 장면을 그리는 데 등록된 카메라 목록을 반환합니다.
		 * @return 해당 장면에 등록된 카메라 목록
		 */
		[[nodiscard]] const std::vector<Camera*>& GetCameras() const;

		/**
		 * @brief 지정한 카메라를 해당 장면의 렌더링 목록에 추가합니다.
		 * @param[in] newCamera 해당 장면을 그리는 데 사용할 카메라
		 */
		void AddCamera(Camera* newCamera);

		/**
		 * @brief 지정한 카메라를 해당 장면의 렌더링 목록에서 제거합니다.
		 * @param[in] newCamera 해당 장면에서 더 이상 사용하지 않을 카메라
		 */
		void RemoveCamera(Camera* newCamera);

		/**
		 * @brief 해당 장면에 등록된 객체 목록을 반환합니다.
		 * @return 해당 장면에 등록된 객체 목록
		 */
		[[nodiscard]] const std::vector<std::unique_ptr<Object>>& GetObjects() const;

		/**
		 * @brief 새 객체를 생성해 해당 장면에 추가합니다.
		 * @return 해당 장면에 추가한 객체
		 */
		Object* AddObject();

		/**
		 * @brief 지정한 객체를 해당 장면에서 제거합니다.
		 * @param[in] inputObject 해당 장면에서 제거할 객체
		 */
		void RemoveObject(Object* inputObject);

		/**
		 * @brief 장면의 초기 객체와 리소스를 불러옵니다.
		 */
		void Load();

		/**
		 * @brief 장면에 속한 객체와 컴포넌트를 갱신합니다.
		 */
		void Update();

		/**
		 * @brief 등록된 카메라 시점별로 장면의 객체를 렌더링합니다.
		 */
		void Render();

		/**
		 * @brief 장면에 속한 객체와 자원을 정리하고 내립니다.
		 */
		void Unload();

	protected:
		/**
		 * @brief 해당 장면을 불러오는 단계에서 호출됩니다.
		 */
		virtual void OnLoad();

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate();

		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 */
		virtual void OnRender();

		/**
		 * @brief 해당 장면을 내리는 단계에서 호출됩니다.
		 */
		virtual void OnUnload();

	private:
		/**
		 * @brief 해당 장면을 그리는 데 등록된 카메라 목록.
		 */
		std::vector<Camera*> cameras;

		/**
		 * @brief 해당 장면에 등록된 객체 목록.
		 */
		std::vector<std::unique_ptr<Object>> objects;
	};

	inline void Scene::OnLoad()
	{
	}

	inline void Scene::OnUpdate()
	{
	}

	inline void Scene::OnRender()
	{
	}

	inline void Scene::OnUnload()
	{
	}
}
