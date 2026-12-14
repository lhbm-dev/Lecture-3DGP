/**
 * @file
 * @brief 컴파일된 GPU 셰이더와 원본 경로 메타데이터를 보관하는 `ShaderAsset` 클래스를 선언합니다.
 */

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
		 * @brief 컴파일된 셰이더와 원본 파일 경로로 셰이더 에셋을 초기화합니다.
		 * @param[in,out] shader 소유권을 이전할 GPU 셰이더 객체
		 * @param[in] sourcePath 셰이더 원본 파일 경로
		 */
		ShaderAsset(GPUShader shader, std::filesystem::path sourcePath = {}) noexcept;
		~ShaderAsset() noexcept override = default;

		/**
		 * @brief 셰이더 에셋 정보를 바이너리 문자열로 직렬화합니다.
		 * @return 직렬화된 셰이더 에셋 문자열
		 */
		[[nodiscard]] std::string Serialize() const override;

		/**
		 * @brief 바이너리 문자열 뷰에서 셰이더 에셋을 역직렬화합니다.
		 * @param[in] text 직렬화된 셰이더 에셋 문자열 뷰
		 * @return 역직렬화 성공 여부
		 */
		[[nodiscard]] bool Deserialize(std::string_view text) override;

		ShaderAsset(const ShaderAsset&) = delete;
		ShaderAsset& operator=(const ShaderAsset&) = delete;

		ShaderAsset(ShaderAsset&&) noexcept = default;
		ShaderAsset& operator=(ShaderAsset&&) noexcept = default;

		/**
		 * @brief 컴파일된 GPU 셰이더 참조를 반환합니다.
		 * @return GPU 셰이더 상수 참조
		 */
		[[nodiscard]] const GPUShader& GetShader() const noexcept;

		/**
		 * @brief 셰이더 원본 파일 경로를 반환합니다.
		 * @return 원본 파일 경로 상수 참조
		 */
		[[nodiscard]] const std::filesystem::path& GetSourcePath() const noexcept;

	private:
		/**
		 * @brief 컴파일된 GPU 셰이더 객체.
		 */
		std::optional<GPUShader> shader;

		/**
		 * @brief 셰이더 원본 HLSL 파일 경로.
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
