#pragma once

#include <cassert>
#include <filesystem>
#include <optional>
#include <utility>

#include "Framework/Graphics/GPUShader.hpp"

#include "Asset.hpp"

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class ShaderAsset
	 * @brief 컴파일된 셰이더와 파이프라인을 구성하는 데 필요한 메타데이터를 제공합니다.
	 */
	class ShaderAsset : public Asset
	{
	public:
		ShaderAsset() noexcept = default;
		/**
		 * @brief `ShaderAsset` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param shader 셰이더
		 * @param sourcePath 원본 경로
		 */
		ShaderAsset(GPUShader shader, std::filesystem::path sourcePath = {}) noexcept;
		~ShaderAsset() noexcept override = default;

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

		ShaderAsset(const ShaderAsset&) = delete;
		ShaderAsset& operator=(const ShaderAsset&) = delete;

		ShaderAsset(ShaderAsset&&) noexcept = default;
		ShaderAsset& operator=(ShaderAsset&&) noexcept = default;

		/**
		 * @brief 셰이더를 반환합니다.
		 * @return 셰이더 참조
		 */
		[[nodiscard]] const GPUShader& GetShader() const noexcept;

		/**
		 * @brief 원본 경로를 반환합니다.
		 * @return 원본 경로 참조
		 */
		[[nodiscard]] const std::filesystem::path& GetSourcePath() const noexcept;

	private:
		/**
		 * @brief 셰이더.
		 */
		std::optional<GPUShader> shader;

		/**
		 * @brief 원본 경로.
		 */
		std::filesystem::path sourcePath;
	};

	inline const GPUShader& ShaderAsset::GetShader() const noexcept
	{
		assert(shader);
		return *shader;
	}

	inline ShaderAsset::ShaderAsset(GPUShader shader, std::filesystem::path sourcePath) noexcept
		: shader(std::move(shader))
		, sourcePath(std::move(sourcePath))
	{
	}
	inline const std::filesystem::path& ShaderAsset::GetSourcePath() const noexcept
	{
		return sourcePath;
	}
}
