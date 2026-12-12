#pragma once

#include "../Core/Common.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @struct AnimationFrame
	 * @brief 키 프레임의 시각과 위치, 회전 및 크기 값을 정의합니다.
	 */
	struct AnimationFrame final
	{
		/**
		 * @brief 시간.
		 */
		F32 time = 0.0f;

		/**
		 * @brief 해당 애니메이션 트랙의 프레임별 위치 값 목록.
		 */
		std::array<F32, 3> position{};

		/**
		 * @brief 해당 애니메이션 트랙의 프레임별 회전 값 목록.
		 */
		std::array<F32, 4> rotation{};

		/**
		 * @brief 해당 애니메이션 트랙의 프레임별 스케일 값 목록.
		 */
		std::array<F32, 3> scale{};
	};

	/**
	 * @struct AnimationTransform
	 * @brief 대상 노드 경로와 해당 노드의 키 프레임 목록을 정의합니다.
	 */
	struct AnimationTransform final
	{
		/**
		 * @brief 경로.
		 */
		std::string path;

		/**
		 * @brief `frames` 목록.
		 */
		std::vector<AnimationFrame> frames;
	};

	/**
	 * @class AnimationAsset
	 * @brief 프레임과 변환 트랙을 보관하고 재생에 필요한 타이밍을 제공합니다.
	 */
	class AnimationAsset final : public Asset
	{
	public:
		/**
		 * @brief `AnimationAsset` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param path 경로
		 * @param name 이름
		 * @param length `length`
		 * @param frameRate 프레임 비율
		 * @param transforms `transforms`
		 */
		explicit AnimationAsset(
			std::filesystem::path             path,
			std::string                       name,
			F32                               length,
			F32                               frameRate,
			std::vector<AnimationTransform>&& transforms) noexcept;

		/**
		 * @brief 해당 애니메이션 에셋의 이름을 반환합니다.
		 * @return 해당 애니메이션 에셋의 이름에 대한 참조
		 */
		[[nodiscard]] const std::string& GetName() const noexcept;

		/**
		 * @brief `Length`를 반환합니다.
		 * @return `Length`
		 */
		[[nodiscard]] F32 GetLength() const noexcept;

		/**
		 * @brief 프레임 비율을 반환합니다.
		 * @return 프레임 비율
		 */
		[[nodiscard]] F32 GetFrameRate() const noexcept;

		/**
		 * @brief `Transforms`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const AnimationTransform> GetTransforms() const noexcept;

	private:
		/**
		 * @brief 해당 애니메이션 에셋의 이름.
		 */
		std::string name;

		/**
		 * @brief `length`.
		 */
		F32 length = 0.0f;

		/**
		 * @brief 프레임 비율.
		 */
		F32 frameRate = 0.0f;

		/**
		 * @brief `transforms` 목록.
		 */
		std::vector<AnimationTransform> transforms;
	};

	inline AnimationAsset::AnimationAsset(
		std::filesystem::path             path,
		std::string                       name,
		F32                               length,
		F32                               frameRate,
		std::vector<AnimationTransform>&& transforms) noexcept
		: Asset(std::move(path))
		, name(std::move(name))
		, length(length)
		, frameRate(frameRate)
		, transforms(std::move(transforms))
	{
	}

	inline const std::string& AnimationAsset::GetName() const noexcept
	{
		return name;
	}

	inline F32 AnimationAsset::GetLength() const noexcept
	{
		return length;
	}

	inline F32 AnimationAsset::GetFrameRate() const noexcept
	{
		return frameRate;
	}

	inline std::span<const AnimationTransform> AnimationAsset::GetTransforms() const noexcept
	{
		return transforms;
	}
}
