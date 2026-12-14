/**
 * @file
 * @brief 계층적 3D 모델 구조와 GPU 렌더링 파트를 보관하는 `ModelAsset` 클래스를 선언합니다.
 */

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
		 * @brief 참조하는 메시 파일 이름.
		 */
		std::string meshName;

		/**
		 * @brief 참조하는 머티리얼 파일 이름.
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
		 * @brief 해당 노드의 인덱스.
		 */
		I32 index = 0;

		/**
		 * @brief 모델 계층에서 부모 노드를 가리키는 인덱스.
		 */
		I32 parentIndex = -1;

		/**
		 * @brief 해당 노드의 이름.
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
		 * @brief 노드에 연결된 메시·머티리얼 렌더러 참조 목록.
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
		 * @brief 참조하는 메시 파일 이름.
		 */
		std::string meshName;

		/**
		 * @brief 참조하는 머티리얼 파일 이름.
		 */
		std::string materialName;

		/**
		 * @brief 모델 루트 기준 로컬 누적 변환 행렬.
		 */
		Matrix4x4<F32> localToModel;
	};

	/**
	 * @struct ModelPart
	 * @brief 모델을 구성하는 메시와 머티리얼의 연결 정보를 정의합니다.
	 */
	struct ModelPart final
	{
		/**
		 * @brief 해당 하위 파트를 그릴 GPU 메시.
		 */
		GPUMesh mesh;

		/**
		 * @brief 해당 하위 파트의 표면을 표현할 머티리얼 에셋 포인터.
		 */
		const MaterialAsset* material;

		/**
		 * @brief 모델 루트 기준 로컬 누적 변환 행렬.
		 */
		Matrix4x4<F32> localToModel;
	};

	/**
	 * @class ModelAsset
	 * @brief 여러 하위 파트를 포함한 모델의 노드 계층과 렌더링 구성을 제공합니다.
	 */
	class ModelAsset : public Asset
	{
	public:
		ModelAsset() noexcept = default;
		~ModelAsset() noexcept override = default;

		/**
		 * @brief 모델 노드 계층 데이터를 바이너리 문자열로 직렬화합니다.
		 * @return 직렬화된 모델 데이터 문자열
		 */
		[[nodiscard]] std::string Serialize() const override;

		/**
		 * @brief 바이너리 문자열 뷰에서 모델 노드 계층과 에셋 참조를 역직렬화합니다.
		 * @param[in] text 직렬화된 모델 데이터가 담긴 문자열 뷰
		 * @return 역직렬화 성공 여부
		 */
		[[nodiscard]] bool Deserialize(std::string_view text) override;

		/**
		 * @brief 모델이 참조하는 메시와 머티리얼을 읽어들여 GPU 파트를 구성합니다.
		 * @param[in] device GPU 메시 버퍼를 생성할 그래픽 장치
		 * @param[in,out] assets 머티리얼 및 종속 에셋을 로드할 에셋 서브시스템
		 * @param[in] path 상대 리소스 경로 기준이 될 모델 파일 경로
		 * @return GPU 파트 구성 성공 여부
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
		 * @brief 모델 계층 노드 배열 뷰를 반환합니다.
		 * @return 모델 노드 배열의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const ModelNode> GetNodes() const noexcept;

		/**
		 * @brief 수집된 메시·머티리얼 에셋 참조 배열 뷰를 반환합니다.
		 * @return 모델 참조 배열의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const ModelReference> GetReferences() const noexcept;

		/**
		 * @brief 업로드가 완료된 GPU 렌더링 파트 배열 뷰를 반환합니다.
		 * @return 모델 파트 배열의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const ModelPart> GetParts() const noexcept;

	private:
		/**
		 * @brief 해당 모델 에셋의 이름.
		 */
		std::string name;

		/**
		 * @brief 모델을 구성하는 계층 노드 목록.
		 */
		std::vector<ModelNode> nodes;

		/**
		 * @brief 순회를 통해 수집된 에셋 참조 목록.
		 */
		std::vector<ModelReference> references;

		/**
		 * @brief 렌더링에 사용할 GPU 모델 파트 목록.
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
