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
		 * @brief 메쉬 이름.
		 */
		std::wstring meshName;

		/**
		 * @brief 머터리얼 이름.
		 */
		std::wstring materialName;

		/**
		 * @brief 메쉬.
		 */
		Mesh* mesh{ nullptr };

		/**
		 * @brief 머터리얼.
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
		 * @brief 이름.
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
		 * @brief `renderers` 목록.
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
		 * @brief `Model`를 로드합니다.
		 * @return 입력에서 모델 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief `Model`를 언로드합니다.
		 */
		void Unload() override;

		/**
		 * @brief 모델 이름을 반환합니다.
		 * @return 모델 이름 참조
		 */
		[[nodiscard]] const std::wstring& GetModelName() const noexcept;

		/**
		 * @brief `Nodes`를 반환합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] const std::vector<ModelNodeData>& GetNodes() const noexcept;

	private:
		/**
		 * @brief 메쉬 경로를 구성합니다.
		 * @param newMeshName 메쉬 이름
		 * @return 지정한 메시 이름에 대응하는 메시 파일 경로
		 */
		[[nodiscard]] std::wstring BuildMeshPath(std::wstring_view newMeshName) const;

		/**
		 * @brief 머터리얼 경로를 구성합니다.
		 * @param newMaterialName 머터리얼 이름
		 * @return 지정한 머티리얼 이름에 대응하는 머티리얼 파일 경로
		 */
		[[nodiscard]] std::wstring BuildMaterialPath(std::wstring_view newMaterialName) const;

	private:
		/**
		 * @brief 모델 이름.
		 */
		std::wstring modelName;

		/**
		 * @brief `nodes` 목록.
		 */
		std::vector<ModelNodeData> nodes;
	};
}
