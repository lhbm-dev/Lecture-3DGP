/**
 * @file
 * @brief 키 프레임과 변환 트랙을 보관하는 애니메이션 에셋 클래스를 선언합니다.
 */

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
		 * @brief 노드의 시간별 키 프레임 목록.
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
		 * @brief 지정한 이름, 재생 길이, 프레임 속도와 변환 트랙으로 애니메이션 에셋을 생성합니다.
		 * @param[in] path 에셋의 원본 파일 경로
		 * @param[in] name 애니메이션 클립 이름
		 * @param[in] length 초 단위의 전체 재생 길이
		 * @param[in] frameRate 초당 프레임 수
		 * @param[in,out] transforms 이동할 노드별 변환 키 프레임 트랙 목록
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
		 * @brief 애니메이션 전체 재생 길이를 반환합니다.
		 * @return 초 단위의 전체 재생 길이
		 */
		[[nodiscard]] F32 GetLength() const noexcept;

		/**
		 * @brief 초당 프레임 수를 반환합니다.
		 * @return 초당 프레임 수
		 */
		[[nodiscard]] F32 GetFrameRate() const noexcept;

		/**
		 * @brief 노드의 변환 트랙 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const AnimationTransform> GetTransforms() const noexcept;

	private:
		/**
		 * @brief 해당 애니메이션 에셋의 이름.
		 */
		std::string name;

		/**
		 * @brief 초 단위의 애니메이션 전체 재생 길이.
		 */
		F32 length = 0.0f;

		/**
		 * @brief 초당 프레임 수.
		 */
		F32 frameRate = 0.0f;

		/**
		 * @brief 노드별 변환 키 프레임 트랙 목록.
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
