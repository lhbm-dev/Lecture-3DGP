/**
 * @file
 * @brief 컴파일된 셰이더 리플렉션과 메타데이터 파일 적용 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ShaderAssetImporter.hpp"

#include "../Graphics/GPUShader.hpp"
#include "../Graphics/MeshVertex.hpp"

#include "ShaderAsset.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 지정한 문자가 공백 문자인지 확인합니다.
		 * @param[in] ch 확인할 문자
		 * @return 지정한 문자의 아스키 공백 여부
		 */
		constexpr bool IsAsciiWhitespace(char ch) noexcept
		{
			return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
		}

		/**
		 * @brief UTF-8 BOM과 문자열 양끝의 공백 문자를 제거한 뷰를 반환합니다.
		 * @param[in] text 공백을 제거할 문자열 뷰
		 * @return 앞뒤 공백이 제거된 문자열 뷰
		 */
		std::string_view Trim(std::string_view text) noexcept
		{
			constexpr std::string_view UTF8_BOM = "\xEF\xBB\xBF";
			if (text.starts_with(UTF8_BOM))
			{
				text.remove_prefix(UTF8_BOM.size());
			}
			while (!text.empty() && IsAsciiWhitespace(text.front()))
			{
				text.remove_prefix(1);
			}
			while (!text.empty() && IsAsciiWhitespace(text.back()))
			{
				text.remove_suffix(1);
			}

			return text;
		}

		/**
		 * @brief 이름-값 매핑 테이블에서 지정한 이름에 대응하는 값을 찾습니다.
		 * @tparam TValue 매핑 대상 열거형 또는 값 타입
		 * @tparam N 매핑 테이블 항목 개수
		 * @param[in] name 조회할 키 이름
		 * @param[in] table 이름과 값이 쌍으로 저장된 조회 테이블
		 * @param[out] out 찾은 값을 기록할 출력 변수
		 * @return 일치하는 항목을 찾았는지 여부
		 */
		template <class TValue, USize N>
		bool TryMapValue(
			std::string_view                                          name,
			const std::array<std::pair<std::string_view, TValue>, N>& table,
			TValue&                                                   out) noexcept
		{
			for (const auto& [key, value] : table)
			{
				if (key == name)
				{
					out = value;
					return true;
				}
			}

			return false;
		}

		/**
		 * @brief 첫 번째 렌더 타깃에 알파 블렌딩 설정을 적용합니다.
		 * @param[in,out] blendState 알파 블렌딩 설정을 기록할 블렌드 상태 서술자
		 */
		void ApplyAlphaBlend(D3D12_BLEND_DESC& blendState) noexcept
		{
			D3D12_RENDER_TARGET_BLEND_DESC& blendTarget = blendState.RenderTarget[0];
			blendTarget.BlendEnable = TRUE;
			blendTarget.SrcBlend = D3D12_BLEND_SRC_ALPHA;
			blendTarget.DestBlend = D3D12_BLEND_INV_SRC_ALPHA;
			blendTarget.BlendOp = D3D12_BLEND_OP_ADD;
			blendTarget.SrcBlendAlpha = D3D12_BLEND_ONE;
			blendTarget.DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA;
			blendTarget.BlendOpAlpha = D3D12_BLEND_OP_ADD;
			blendTarget.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
		}

		/**
		 * @brief 셰이더 메타데이터의 단일 키-값 항목을 파이프라인 상태 설정에 반영합니다.
		 * @param[in] key 메타데이터 항목 이름
		 * @param[in] value 메타데이터 항목 값 문자열
		 * @param[in,out] rasterizerState 갱신할 래스터라이저 상태
		 * @param[in,out] blendState 갱신할 블렌드 상태
		 * @param[in,out] depthStencilState 갱신할 깊이·스텐실 상태
		 * @param[in,out] primitive 갱신할 프리미티브 토폴로지
		 */
		void ApplyMetadataEntry(
			std::string_view          key,
			std::string_view          value,
			D3D12_RASTERIZER_DESC&    rasterizerState,
			D3D12_BLEND_DESC&         blendState,
			D3D12_DEPTH_STENCIL_DESC& depthStencilState,
			D3D_PRIMITIVE_TOPOLOGY&   primitive) noexcept
		{
			static constexpr std::array<std::pair<std::string_view, D3D12_CULL_MODE>, 3> CULL_MODES{
				{ { "Back", D3D12_CULL_MODE_BACK },
				  { "Front", D3D12_CULL_MODE_FRONT },
				  { "None", D3D12_CULL_MODE_NONE } }
			};
			static constexpr std::array<std::pair<std::string_view, D3D12_FILL_MODE>, 2> FILL_MODES{
				{ { "Solid", D3D12_FILL_MODE_SOLID }, { "Wireframe", D3D12_FILL_MODE_WIREFRAME } }
			};
			static constexpr std::array<std::pair<std::string_view, D3D12_COMPARISON_FUNC>, 8> DEPTH_FUNCS{
				{ { "Never", D3D12_COMPARISON_FUNC_NEVER },
				  { "Less", D3D12_COMPARISON_FUNC_LESS },
				  { "Equal", D3D12_COMPARISON_FUNC_EQUAL },
				  { "LessEqual", D3D12_COMPARISON_FUNC_LESS_EQUAL },
				  { "Greater", D3D12_COMPARISON_FUNC_GREATER },
				  { "NotEqual", D3D12_COMPARISON_FUNC_NOT_EQUAL },
				  { "GreaterEqual", D3D12_COMPARISON_FUNC_GREATER_EQUAL },
				  { "Always", D3D12_COMPARISON_FUNC_ALWAYS } }
			};
			static constexpr std::array<std::pair<std::string_view, D3D_PRIMITIVE_TOPOLOGY>, 5> TOPOLOGIES{
				{ { "TriangleList", D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST },
				  { "TriangleStrip", D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP },
				  { "LineList", D3D_PRIMITIVE_TOPOLOGY_LINELIST },
				  { "LineStrip", D3D_PRIMITIVE_TOPOLOGY_LINESTRIP },
				  { "PointList", D3D_PRIMITIVE_TOPOLOGY_POINTLIST } }
			};

			if (key == "cull")
			{
				TryMapValue(value, CULL_MODES, rasterizerState.CullMode);
			}
			else if (key == "fill")
			{
				TryMapValue(value, FILL_MODES, rasterizerState.FillMode);
			}
			else if (key == "depth")
			{
				if (value == "Off")
				{
					depthStencilState.DepthEnable = FALSE;
				}
				else if (value == "On")
				{
					depthStencilState.DepthEnable = TRUE;
					depthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS;
				}
				else if (TryMapValue(value, DEPTH_FUNCS, depthStencilState.DepthFunc))
				{
					depthStencilState.DepthEnable = TRUE;
				}
			}
			else if (key == "depthWrite")
			{
				if (value == "Off")
				{
					depthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ZERO;
				}
				else if (value == "On")
				{
					depthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
				}
			}
			else if (key == "blend")
			{
				if (value == "Alpha")
				{
					ApplyAlphaBlend(blendState);
				}
				else if (value == "Opaque")
				{
					blendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
				}
			}
			else if (key == "topology")
			{
				TryMapValue(value, TOPOLOGIES, primitive);
			}
		}

		/**
		 * @brief 컴파일된 셰이더와 쌍을 이루는 메타데이터 파일을 읽어 셰이더 에셋에 적용합니다.
		 * @param[in] csoPath 컴파일된 셰이더 파일 경로
		 * @param[in,out] asset 렌더링 상태를 설정할 셰이더 에셋
		 */
		void ApplyShaderMetadata(const std::filesystem::path& csoPath, ShaderAsset& asset) noexcept
		{
			D3D12_RASTERIZER_DESC rasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
			rasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
			rasterizerState.CullMode = D3D12_CULL_MODE_BACK;
			D3D12_BLEND_DESC         blendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
			D3D12_DEPTH_STENCIL_DESC depthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);
			D3D_PRIMITIVE_TOPOLOGY   primitive = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

			std::filesystem::path shaderNamePath = csoPath.stem();
			if (shaderNamePath.has_extension())
			{
				shaderNamePath = shaderNamePath.stem();
			}

			const std::filesystem::path metaPath = csoPath.parent_path() / (shaderNamePath.string() + ".meta");
			std::ifstream               metaFile(metaPath);
			if (metaFile)
			{
				std::string line;
				while (std::getline(metaFile, line))
				{
					const std::string_view trimmed = Trim(line);
					const USize            separator = trimmed.find('=');
					if (separator == std::string_view::npos)
					{
						continue;
					}

					const std::string_view key = Trim(trimmed.substr(0, separator));
					const std::string_view value = Trim(trimmed.substr(separator + 1));
					ApplyMetadataEntry(key, value, rasterizerState, blendState, depthStencilState, primitive);
				}
			}

			asset.SetRasterizerState(rasterizerState);
			asset.SetBlendState(blendState);
			asset.SetDepthStencilState(depthStencilState);
			asset.SetPrimitive(primitive);
		}
	}

	std::expected<std::unique_ptr<ShaderAsset>, std::string> ShaderAssetImporter::Import(
		const std::filesystem::path& path) const
	{
		if (path.extension() != ".cso")
		{
			return std::unexpected("셰이더 로더에는 .cso 파일이 필요합니다.");
		}

		Microsoft::WRL::ComPtr<IDxcUtils> utils;
		if (FAILED(DxcCreateInstance(CLSID_DxcUtils, IID_PPV_ARGS(&utils))))
		{
			return std::unexpected("IDxcUtils 인스턴스 생성에 실패했습니다.");
		}

		Microsoft::WRL::ComPtr<IDxcBlobEncoding> dxcBlob;
		if (FAILED(utils->LoadFile(path.c_str(), nullptr, dxcBlob.GetAddressOf())))
		{
			return std::unexpected("셰이더 파일 로드에 실패했습니다.");
		}

		const DxcBuffer reflectionBuffer{ .Ptr = dxcBlob->GetBufferPointer(),
										  .Size = dxcBlob->GetBufferSize(),
										  .Encoding = DXC_CP_ACP };

		Microsoft::WRL::ComPtr<ID3D12ShaderReflection> reflection;
		if (FAILED(utils->CreateReflection(&reflectionBuffer, IID_PPV_ARGS(&reflection))))
		{
			return std::unexpected("셰이더 리플렉션 생성에 실패했습니다.");
		}

		D3D12_SHADER_DESC shaderDescription{};
		if (FAILED(reflection->GetDesc(&shaderDescription)))
		{
			return std::unexpected("셰이더 리플렉션 정보를 가져오지 못했습니다.");
		}

		std::vector<D3D12_INPUT_ELEMENT_DESC> inputElements;
		if (D3D12_SHVER_GET_TYPE(shaderDescription.Version) == D3D12_SHVER_VERTEX_SHADER)
		{
			inputElements.reserve(shaderDescription.InputParameters);
			for (U32 i = 0; i < shaderDescription.InputParameters; ++i)
			{
				D3D12_SIGNATURE_PARAMETER_DESC parameterDescription{};
				if (FAILED(reflection->GetInputParameterDesc(i, &parameterDescription)))
				{
					return std::unexpected("정점 셰이더 입력 파라미터 정보를 가져오지 못했습니다.");
				}

				if (parameterDescription.SystemValueType != D3D_NAME_UNDEFINED)
				{
					continue;
				}

				const D3D12_INPUT_ELEMENT_DESC* matchedElement = nullptr;
				for (const D3D12_INPUT_ELEMENT_DESC& candidate : MESH_VERTEX_INPUT_ELEMENTS)
				{
					if (std::strcmp(candidate.SemanticName, parameterDescription.SemanticName) == 0 &&
						candidate.SemanticIndex == parameterDescription.SemanticIndex)
					{
						matchedElement = &candidate;
						break;
					}
				}

				if (!matchedElement)
				{
					return std::unexpected(
						std::format(
							"지원하지 않는 정점 입력 시맨틱입니다: {}{}",
							parameterDescription.SemanticName ? parameterDescription.SemanticName : "",
							parameterDescription.SemanticIndex));
				}

				inputElements.push_back(*matchedElement);
			}
		}

		auto asset = std::make_unique<ShaderAsset>(path, GPUShader(std::move(dxcBlob)));
		asset->SetInputElements(std::move(inputElements));
		ApplyShaderMetadata(path, *asset);

		return asset;
	}
}
