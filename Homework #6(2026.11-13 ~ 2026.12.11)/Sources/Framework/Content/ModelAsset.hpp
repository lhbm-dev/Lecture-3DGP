/**
 * @file
 * @brief 모델 에셋과 로컬 변환 및 메시·머티리얼 참조를 담는 계층 노드 형식을 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "Asset.hpp"

namespace TUK
{
	class MaterialAsset;
	class MeshAsset;

	/**
	 * @struct Submodel
	 * @brief 모델 계층의 로컬 변환과 메시 및 머티리얼 참조를 정의합니다.
	 */
	struct Submodel final
	{
		/**
		 * @brief 모델 계층에서 부모 노드를 가리키는 인덱스.
		 */
		I32 parentIndex = -1;

		/**
		 * @brief 모델 계층 내 해당 하위 모델 노드의 이름.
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
		 * @brief 해당 하위 모델을 그릴 메시.
		 */
		const MeshAsset* mesh = nullptr;

		/**
		 * @brief 해당 하위 모델의 표면을 표현할 머티리얼.
		 */
		const MaterialAsset* material = nullptr;
	};

	/**
	 * @class ModelAsset
	 * @brief 여러 서브모델을 포함한 모델의 계층과 시각적 구성을 제공합니다.
	 */
	class ModelAsset final : public Asset
	{
	public:
		/**
		 * @brief 지정한 원본 파일 경로와 하위 모델 목록으로 해당 모델 에셋을 생성합니다.
		 * @param[in] path 모델 에셋의 원본 파일 경로
		 * @param[in] parts 모델 계층을 구성하는 하위 모델 목록
		 */
		explicit ModelAsset(std::filesystem::path path, std::vector<Submodel>&& parts) noexcept;

		/**
		 * @brief 해당 모델을 구성하는 하위 모델 목록을 반환합니다.
		 * @return 해당 모델을 구성하는 하위 모델 목록
		 */
		[[nodiscard]] std::span<const Submodel> GetSubmodels() const noexcept;

	private:
		/**
		 * @brief 해당 모델을 구성하는 하위 모델 목록.
		 */
		std::vector<Submodel> submodels;
	};

	inline ModelAsset::ModelAsset(std::filesystem::path path, std::vector<Submodel>&& parts) noexcept
		: Asset(std::move(path))
		, submodels(std::move(parts))
	{
	}

	inline std::span<const Submodel> ModelAsset::GetSubmodels() const noexcept
	{
		return submodels;
	}
}
