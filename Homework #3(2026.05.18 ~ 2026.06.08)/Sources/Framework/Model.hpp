/**
 * @file
 * @brief 계층적 3D 모델 노드 구조와 렌더링 참조를 보관하는 `Model` 리소스 클래스를 선언합니다.
 */

#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "Quaternion.hpp"
#include "Resource.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	class GameObject;
	class Material;
	class Mesh;
	class Scene;
	class Transform;

	/**
	 * @struct ModelRendererData
	 * @brief 모델 노드에 연결할 렌더러 참조를 정의합니다.
	 */
	struct ModelRendererData final
	{
		/**
		 * @brief 참조하는 메시 에셋 이름.
		 */
		std::wstring meshName;

		/**
		 * @brief 참조하는 머티리얼 에셋 이름.
		 */
		std::wstring materialName;

		/**
		 * @brief 로드된 메시 리소스 포인터.
		 */
		Mesh* mesh{ nullptr };

		/**
		 * @brief 로드된 머티리얼 리소스 포인터.
		 */
		Material* material{ nullptr };
	};

	/**
	 * @struct ModelNodeData
	 * @brief 모델 노드의 변환과 계층 정보를 정의합니다.
	 */
	struct ModelNodeData final
	{
		/**
		 * @brief 모델 계층 노드의 이름.
		 */
		std::wstring name;

		/**
		 * @brief 모델 계층에서 부모 노드를 가리키는 인덱스.
		 */
		int32_t parentIndex{ -1 };

		/**
		 * @brief 부모 기준 로컬 위치.
		 */
		Vector3D localPosition{ Vector3D::GetZero() };

		/**
		 * @brief 부모 기준 로컬 회전.
		 */
		Quaternion localRotation{ Quaternion::GetIdentity() };

		/**
		 * @brief 부모 기준 로컬 스케일.
		 */
		Vector3D localScale{ Vector3D::GetOne() };

		/**
		 * @brief 해당 노드에 연결된 메시·머티리얼 렌더러 참조 목록.
		 */
		std::vector<ModelRendererData> renderers;
	};

	/**
	 * @class Model
	 * @brief 파일에서 읽은 모델의 노드 계층과 렌더링 구성을 보관합니다.
	 */
	class Model final : public Resource
	{
	public:
		Model() = default;
		~Model() override = default;

		/**
		 * @brief 파일 경로에서 모델 계층 데이터와 종속 리소스를 읽어 초기화합니다.
		 * @return 모델 데이터 로드 성공 여부
		 */
		bool Load() override;

		/**
		 * @brief 보관 중인 모델 노드 계층과 이름을 해제합니다.
		 */
		void Unload() override;

		/**
		 * @brief 모델 이름을 반환합니다.
		 * @return 모델 이름 상수 참조
		 */
		[[nodiscard]] const std::wstring& GetModelName() const noexcept;

		/**
		 * @brief 모델을 구성하는 계층 노드 데이터 목록을 반환합니다.
		 * @return 모델 노드 데이터 목록 상수 참조
		 */
		[[nodiscard]] const std::vector<ModelNodeData>& GetNodes() const noexcept;

	private:
		/**
		 * @brief 메시 이름을 바탕으로 메시 리소스 파일 경로를 구성합니다.
		 * @param[in] newMeshName 메시 파일 이름 뷰
		 * @return 지정한 메시 이름에 대응하는 메시 파일 경로
		 */
		[[nodiscard]] std::wstring BuildMeshPath(std::wstring_view newMeshName) const;

		/**
		 * @brief 머티리얼 이름을 바탕으로 머티리얼 리소스 파일 경로를 구성합니다.
		 * @param[in] newMaterialName 머티리얼 파일 이름 뷰
		 * @return 지정한 머티리얼 이름에 대응하는 머티리얼 파일 경로
		 */
		[[nodiscard]] std::wstring BuildMaterialPath(std::wstring_view newMaterialName) const;

	private:
		/**
		 * @brief 모델의 이름.
		 */
		std::wstring modelName;

		/**
		 * @brief 모델을 구성하는 계층 노드 데이터 목록.
		 */
		std::vector<ModelNodeData> nodes;
	};
}
