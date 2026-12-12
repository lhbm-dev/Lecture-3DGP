#pragma once

#include <filesystem>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <directxtk12/VertexTypes.h>

#include "Framework/Graphics/GPUMesh.hpp"

#include "Framework/Math/Matrix4x4.hpp"
#include "Framework/Math/Quaternion.hpp"
#include "Framework/Math/Vector3D.hpp"

#include "Asset.hpp"
#include "MaterialAsset.hpp"

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @struct ModelRendererReference
	 * @brief 모델 렌더러에 필요한 자원 참조를 정의합니다.
	 */
	struct ModelRendererReference final
	{
		/**
		 * @brief 메쉬 이름.
		 */
		std::string meshName;

		/**
		 * @brief 머터리얼 이름.
		 */
		std::string materialName;
	};

	/**
	 * @struct ModelNode
	 * @brief 모델 계층 한 노드의 변환과 참조를 정의합니다.
	 */
	struct ModelNode final
	{
		/**
		 * @brief 인덱스.
		 */
		I32 index = 0;

		/**
		 * @brief 모델 계층에서 부모 노드를 가리키는 인덱스.
		 */
		I32 parentIndex = -1;

		/**
		 * @brief 해당 모델 에셋의 이름.
		 */
		std::string name;

		/**
		 * @brief 부모 기준 로컬 위치.
		 */
		Vector3D<F32> localPosition{ 0.0f, 0.0f, 0.0f };

		/**
		 * @brief 부모 기준 로컬 회전.
		 */
		Quaternion<F32> localRotation{ 0.0f, 0.0f, 0.0f, 1.0f };

		/**
		 * @brief 부모 기준 로컬 스케일.
		 */
		Vector3D<F32> localScale{ 1.0f, 1.0f, 1.0f };

		/**
		 * @brief `renderers` 목록.
		 */
		std::vector<ModelRendererReference> renderers;
	};

	/**
	 * @struct ModelReference
	 * @brief 모델 파일이 사용하는 외부 에셋 참조를 정의합니다.
	 */
	struct ModelReference final
	{
		/**
		 * @brief 메쉬 이름.
		 */
		std::string meshName;

		/**
		 * @brief 머터리얼 이름.
		 */
		std::string materialName;

		/**
		 * @brief 로컬 to 모델.
		 */
		Matrix4x4<F32> localToModel;
	};

	/**
	 * @struct ModelPart
	 * @brief 모델을 구성하는 메쉬와 머터리얼의 연결 정보를 정의합니다.
	 */
	struct ModelPart final
	{
		/**
		 * @brief 해당 하위 모델을 그릴 메시.
		 */
		GPUMesh mesh;

		/**
		 * @brief 해당 하위 모델의 표면을 표현할 머터리얼.
		 */
		const MaterialAsset* material;

		/**
		 * @brief 로컬 to 모델.
		 */
		Matrix4x4<F32> localToModel;
	};

	/**
	 * @class ModelAsset
	 * @brief 여러 서브모델을 포함한 모델의 계층과 시각적 구성을 제공합니다.
	 */
	class ModelAsset : public Asset
	{
	public:
		ModelAsset() noexcept = default;
		~ModelAsset() noexcept override = default;

		/**
		 * @brief `Serialize`를 처리합니다.
		 * @return 해당 애셋의 내용을 직렬화한 문자열
		 */
		[[nodiscard]] std::string Serialize() const override;

		/**
		 * @brief `Deserialize`를 처리합니다.
		 * @param text 텍스트
		 * @return 입력 데이터에서 해당 에셋을 역직렬화했는지 여부
		 */
		[[nodiscard]] bool Deserialize(std::string_view text) override;

		/**
		 * @brief `ModelAsset`를 그래픽 장치에 업로드합니다.
		 * @param[in] device 장치
		 * @param assets 에셋 목록
		 * @param[in] path 경로
		 * @return 에셋 렌더링 데이터의 그래픽 장치 준비 성공 여부
		 */
		[[nodiscard]] bool Upload(const GPUDevice& device, AssetSubsystem& assets, const std::filesystem::path& path);

		ModelAsset(const ModelAsset&) = delete;
		ModelAsset& operator=(const ModelAsset&) = delete;

		ModelAsset(ModelAsset&&) noexcept = default;
		ModelAsset& operator=(ModelAsset&&) noexcept = default;

		/**
		 * @brief 해당 모델 에셋의 이름을 반환합니다.
		 * @return 해당 모델 에셋의 이름을 가리키는 문자열 뷰
		 */
		[[nodiscard]] std::string_view GetName() const noexcept;

		/**
		 * @brief `Nodes`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const ModelNode> GetNodes() const noexcept;

		/**
		 * @brief `References`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const ModelReference> GetReferences() const noexcept;

		/**
		 * @brief `Parts`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const ModelPart> GetParts() const noexcept;

	private:
		/**
		 * @brief 해당 모델 에셋의 이름.
		 */
		std::string name;

		/**
		 * @brief `nodes` 목록.
		 */
		std::vector<ModelNode> nodes;

		/**
		 * @brief `references` 목록.
		 */
		std::vector<ModelReference> references;

		/**
		 * @brief `parts` 목록.
		 */
		std::vector<ModelPart> parts;
	};

	inline std::string_view ModelAsset::GetName() const noexcept
	{
		return name;
	}

	inline std::span<const ModelNode> ModelAsset::GetNodes() const noexcept
	{
		return nodes;
	}

	inline std::span<const ModelReference> ModelAsset::GetReferences() const noexcept
	{
		return references;
	}

	inline std::span<const ModelPart> ModelAsset::GetParts() const noexcept
	{
		return parts;
	}
}
