/**
 * @file
 * @brief 창별 스왑 체인 관리와 프레임 렌더링 명령 기록 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "RenderSubsystem.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>
#include <vector>

#ifdef _DEBUG
	#include <directx/d3d12sdklayers.h>
#endif

#include "../Actors/Actor.hpp"
#include "../Actors/Terrain.hpp"
#include "../Actors/Transform.hpp"
#include "../Actors/WorldBase.hpp"

#include "../Content/AssetSubsystem.hpp"
#include "../Content/MaterialAsset.hpp"
#include "../Content/MeshAsset.hpp"
#include "../Content/ShaderAsset.hpp"

#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "../Math/BoundingBox.hpp"

#include "../Platform/Display.hpp"
#include "../Platform/DisplayEvents.hpp"

#include "GPUMesh.hpp"
#include "GPUTarget.hpp"
#include "GPUTexture2D.hpp"
#include "LightBase.hpp"
#include "MeshRenderer.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 주 방향광 깊이 텍스처의 한 변 크기.
		 */
		constexpr U32 DIRECTIONAL_SHADOW_SIZE = 2048;

		/**
		 * @struct SceneLightConstants
		 * @brief 카메라 패스에서 사용할 광원과 그림자 상수 레이아웃을 정의합니다.
		 */
		struct alignas(16) SceneLightConstants
		{
			/**
			 * @brief 첫 슬롯의 주 방향광과 뒤따르는 점광원 목록.
			 */
			std::array<LightConstants, LightConstants::MAX_LIGHT_COUNT> lights{};

			/**
			 * @brief 셰이더가 순회할 광원 수.
			 */
			U32 lightCount = 1;

			/**
			 * @brief 주 방향광의 깊이 텍스처를 사용할지 나타내는 값.
			 */
			U32 directionalShadowEnabled = 0;

			/**
			 * @brief 월드 좌표를 광원의 클립 공간으로 변환하는 행렬.
			 */
			alignas(16) Matrix4x4<F32> shadowViewProjection{};
		};

		// LitInput.hlsli의 b4 상수 버퍼와 같은 오프셋을 유지합니다.
		static_assert(sizeof(LightConstants) == 64);
		static_assert(offsetof(SceneLightConstants, lightCount) == sizeof(SceneLightConstants::lights));
		static_assert(offsetof(SceneLightConstants, directionalShadowEnabled) == sizeof(SceneLightConstants::lights) + 4);
		static_assert(offsetof(SceneLightConstants, shadowViewProjection) == sizeof(SceneLightConstants::lights) + 16);

		/**
		 * @struct ShadowCaster
		 * @brief 깊이 패스에 제출할 메시와 좌표 범위를 정의합니다.
		 */
		struct ShadowCaster
		{
			/**
			 * @brief 깊이를 기록할 원본 삼각형 메시.
			 */
			const GPUMesh* mesh;

			/**
			 * @brief 로컬 좌표를 월드 공간으로 변환하는 행렬.
			 */
			Matrix4x4<F32> world;

			/**
			 * @brief 광원 뷰 공간에서 메시를 감싸는 경계 상자.
			 */
			BoundingBox lightBounds;
		};

		/**
		 * @brief 조명 계산에 사용할 수 있는 광원인지 확인합니다.
		 * @param[in] light 활성 상태를 확인할 광원
		 * @return 광원과 소유 액터가 활성 상태이면 참
		 */
		[[nodiscard]] bool IsLightActive(const LightBase& light) noexcept
		{
			const Actor* owner = light.GetOwner();
			return light.IsEnabled() && !light.IsDestroyed() && owner->IsEnabled() && !owner->IsDestroyed();
		}

		/**
		 * @brief 등록 순서로 첫 번째 활성 방향광을 찾습니다.
		 * @param[in] lights 월드에 등록된 광원 목록
		 * @return 주 방향광, 활성 방향광이 없으면 널 값
		 */
		[[nodiscard]] const LightBase* FindMainDirectionalLight(std::span<const LightBase* const> lights) noexcept
		{
			for (const LightBase* light : lights)
			{
				if (light->GetLightType() == LightType::DIRECTIONAL && IsLightActive(*light))
				{
					return light;
				}
			}

			return nullptr;
		}

		/**
		 * @brief 지정한 머티리얼이 불투명 삼각형의 깊이를 기록하는지 확인합니다.
		 * @param[in] material 메시를 그릴 때 사용하는 머티리얼
		 * @return 그림자 깊이 패스에 제출할 수 있으면 참
		 */
		[[nodiscard]] bool IsOpaqueShadowMaterial(const MaterialAsset& material) noexcept
		{
			const ShaderAsset* shader = material.GetVertexShader();
			if (!shader || material.GetFillMode() != D3D12_FILL_MODE_SOLID)
			{
				return false;
			}

			const D3D_PRIMITIVE_TOPOLOGY primitive = material.GetPrimitive();
			const bool hasTriangles = primitive == D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST ||
			                          primitive == D3D_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST;
			const auto& depth = shader->GetDepthStencilState();
			return hasTriangles && depth.DepthEnable && depth.DepthWriteMask == D3D12_DEPTH_WRITE_MASK_ALL &&
			       !shader->GetBlendState().RenderTarget[0].BlendEnable;
		}

		/**
		 * @brief 디버그 빌드에서 D3D12 디버그 계층을 활성화하고 DXGI 팩토리를 생성합니다.
		 * @return 생성된 DXGI 팩토리, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<Microsoft::WRL::ComPtr<IDXGIFactory6>, std::string> CreateDXGIFactory()
		{
			UINT factoryFlags = 0;

#ifdef _DEBUG
			Microsoft::WRL::ComPtr<ID3D12Debug> debugController;
			if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(debugController.GetAddressOf()))))
			{
				debugController->EnableDebugLayer();
				factoryFlags |= DXGI_CREATE_FACTORY_DEBUG;
			}
#endif

			Microsoft::WRL::ComPtr<IDXGIFactory6> dxgiFactory;
			if (FAILED(CreateDXGIFactory2(factoryFlags, IID_PPV_ARGS(dxgiFactory.GetAddressOf()))))
			{
				return std::unexpected("DXGI 팩토리 생성에 실패했습니다.");
			}

			return dxgiFactory;
		}

		/**
		 * @brief 모든 그래픽 파이프라인이 공유하는 정적 샘플러 설정 목록을 생성합니다.
		 * @return 정적 샘플러 설명 배열
		 */
		[[nodiscard]] constexpr std::array<D3D12_STATIC_SAMPLER_DESC, 3> CreateSharedSamplers() noexcept
		{
			const auto makeSampler = [](D3D12_FILTER filter, D3D12_TEXTURE_ADDRESS_MODE addressMode, U32 shaderRegister)
			{
				return D3D12_STATIC_SAMPLER_DESC{ .Filter = filter,
												  .AddressU = addressMode,
												  .AddressV = addressMode,
												  .AddressW = addressMode,
												  .MipLODBias = 0.0f,
												  .MaxAnisotropy = 1,
												  .ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER,
												  .BorderColor = D3D12_STATIC_BORDER_COLOR_OPAQUE_BLACK,
												  .MinLOD = 0.0f,
												  .MaxLOD = D3D12_FLOAT32_MAX,
												  .ShaderRegister = shaderRegister,
												  .RegisterSpace = 0,
												  .ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL };
			};

			return { makeSampler(D3D12_FILTER_MIN_MAG_MIP_POINT, D3D12_TEXTURE_ADDRESS_MODE_WRAP, 0),
					 makeSampler(D3D12_FILTER_MIN_MAG_MIP_LINEAR, D3D12_TEXTURE_ADDRESS_MODE_CLAMP, 1),
					 makeSampler(D3D12_FILTER_MIN_MAG_MIP_POINT, D3D12_TEXTURE_ADDRESS_MODE_CLAMP, 2) };
		}

		/**
		 * @brief 프레임워크 공용 루트 시그니처를 직렬화하고 생성합니다.
		 * @param[in,out] d3dDevice 루트 시그니처를 생성할 Direct3D 12 장치
		 * @return 생성된 루트 시그니처, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<Microsoft::WRL::ComPtr<ID3D12RootSignature>, std::string> CreateSharedRootSignature(
			ID3D12Device& d3dDevice)
		{
			constexpr U32                                                         CONSTANT_BUFFER_SLOT_COUNT = 3;
			std::array<CD3DX12_ROOT_PARAMETER1, GPUCommandBuffer::DIRECTIONAL_SHADOW_ROOT_SLOT + 1> parameters{};
			for (U32 index = 0; index < CONSTANT_BUFFER_SLOT_COUNT; ++index)
			{
				parameters[index].InitAsConstantBufferView(
					index,
					0,
					D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC_WHILE_SET_AT_EXECUTE);
			}

			CD3DX12_DESCRIPTOR_RANGE1 textureRange{};
			textureRange.Init(D3D12_DESCRIPTOR_RANGE_TYPE_SRV, GPUCommandBuffer::TEXTURE_SLOT_COUNT, 0);
			parameters[CONSTANT_BUFFER_SLOT_COUNT].InitAsDescriptorTable(1, &textureRange, D3D12_SHADER_VISIBILITY_PIXEL);

			CD3DX12_DESCRIPTOR_RANGE1 decalRange{};
			decalRange.Init(
				D3D12_DESCRIPTOR_RANGE_TYPE_SRV,
				1 + TerrainDecalResources::MAX_GROUPS,
				GPUCommandBuffer::TERRAIN_DECAL_REGISTER);
			parameters[GPUCommandBuffer::TERRAIN_DECAL_ROOT_SLOT].InitAsDescriptorTable(
				1,
				&decalRange,
				D3D12_SHADER_VISIBILITY_PIXEL);
			parameters[GPUCommandBuffer::ROOT_CONSTANT_SLOT].InitAsConstants(
				GPUCommandBuffer::ROOT_CONSTANT_COUNT,
				CONSTANT_BUFFER_SLOT_COUNT,
				0,
				D3D12_SHADER_VISIBILITY_PIXEL);

			parameters[GPUCommandBuffer::TERRAIN_HEIGHT_ROOT_SLOT].InitAsShaderResourceView(
				GPUCommandBuffer::TEXTURE_SLOT_COUNT,
				0,
				D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC,
				D3D12_SHADER_VISIBILITY_DOMAIN);

			parameters[LightConstants::ROOT_SLOT].InitAsConstantBufferView(
				LightConstants::SHADER_REGISTER,
				0,
				D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC_WHILE_SET_AT_EXECUTE,
				D3D12_SHADER_VISIBILITY_ALL);

			parameters[GPUCommandBuffer::PARTICLE_STATE_ROOT_SLOT].InitAsShaderResourceView(
				0,
				1,
				D3D12_ROOT_DESCRIPTOR_FLAG_DATA_VOLATILE,
				D3D12_SHADER_VISIBILITY_VERTEX);

			CD3DX12_DESCRIPTOR_RANGE1 shadowRange{};
			shadowRange.Init(D3D12_DESCRIPTOR_RANGE_TYPE_SRV, 1, 0, GPUCommandBuffer::DIRECTIONAL_SHADOW_REGISTER_SPACE);
			parameters[GPUCommandBuffer::DIRECTIONAL_SHADOW_ROOT_SLOT].InitAsDescriptorTable(
				1,
				&shadowRange,
				D3D12_SHADER_VISIBILITY_PIXEL);

			const auto samplers = CreateSharedSamplers();

			CD3DX12_VERSIONED_ROOT_SIGNATURE_DESC rootSignatureDescription{};
			rootSignatureDescription.Init_1_1(
				static_cast<U32>(parameters.size()),
				parameters.data(),
				static_cast<U32>(samplers.size()),
				samplers.data(),
				D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);

			Microsoft::WRL::ComPtr<ID3DBlob> serializedBlob;
			Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;
			const HRESULT                    serializeResult = D3DX12SerializeVersionedRootSignature(
				&rootSignatureDescription,
				D3D_ROOT_SIGNATURE_VERSION_1_1,
				serializedBlob.GetAddressOf(),
				errorBlob.GetAddressOf());
			if (FAILED(serializeResult))
			{
				std::string message = std::format(
					"공유 루트 시그니처 직렬화에 실패했습니다. HRESULT: 0x{:08X}",
					static_cast<U32>(serializeResult));
				if (errorBlob && errorBlob->GetBufferSize() > 0)
				{
					const char* text = static_cast<const char*>(errorBlob->GetBufferPointer());
					USize       length = errorBlob->GetBufferSize();
					if (text[length - 1] == '\0')
					{
						--length;
					}

					message += '\n';
					message.append(text, length);
				}

				return std::unexpected(std::move(message));
			}

			Microsoft::WRL::ComPtr<ID3D12RootSignature> d3dRootSignature;
			const HRESULT                               createResult = d3dDevice.CreateRootSignature(
				0,
				serializedBlob->GetBufferPointer(),
				serializedBlob->GetBufferSize(),
				IID_PPV_ARGS(d3dRootSignature.GetAddressOf()));
			if (FAILED(createResult))
			{
				return std::unexpected(
					std::format(
						"공유 루트 시그니처 생성에 실패했습니다. HRESULT: 0x{:08X}",
						static_cast<U32>(createResult)));
			}

			return d3dRootSignature;
		}
	}

	std::optional<Matrix4x4<F32>> RenderSubsystem::RenderDirectionalShadowMap(
		SystemContext& context,
		const WorldBase& world)
	{
		GPUCommandBuffer& commands = GetGPUCommandBuffer();
		if (commands.GetActiveTargetFormat() == DXGI_FORMAT_UNKNOWN)
		{
			return std::nullopt;
		}

		const LightBase* mainLight = FindMainDirectionalLight(world.GetLights());
		if (!mainLight)
		{
			return std::nullopt;
		}

		const LightConstants light = mainLight->GetLightConstants();
		if (!(light.intensity > 0.0f) || light.direction.IsZero())
		{
			return std::nullopt;
		}

		const Vector3D<F32> direction = light.direction.GetNormalized();
		const Vector3D<F32> vertical = Vector3D<F32>::GetUp();
		const Vector3D<F32> up = std::abs(direction.Dot(vertical)) > 0.99f ? Vector3D<F32>::GetRight() : vertical;
		const auto          lightBasis = Matrix4x4<F32>::LookAt(Vector3D<F32>::GetZero(), direction, up);

		std::optional<BoundingBox> receiverBounds;
		std::vector<ShadowCaster>  casters;
		casters.reserve(std::ranges::size(world.GetActors()));

		for (const Actor* actor : world.GetActors())
		{
			if (!actor->IsEnabled() || actor->IsDestroyed())
			{
				continue;
			}

			const auto& worldMatrix = actor->GetTransform()->GetWorldMatrix();
			const auto  localToLight = worldMatrix * lightBasis;

			for (const ComponentBase* component : actor->GetComponents())
			{
				const bool isRenderable = component->IsStarted() && component->IsEnabled() && !component->IsDestroyed();
				if (!isRenderable)
				{
					continue;
				}

				const auto* renderer = dynamic_cast<const MeshRenderer*>(component);
				if (!renderer || !renderer->GetMaterial())
				{
					continue;
				}

				if (const MeshAsset* mesh = renderer->GetMesh())
				{
					if (IsOpaqueShadowMaterial(*renderer->GetMaterial()))
					{
						const BoundingBox bounds(mesh->GetBoundsCenter(), mesh->GetBoundsExtents());
						casters.push_back({ &mesh->GetGPUMesh(), worldMatrix, bounds.GetTransformed(localToLight) });
					}
					continue;
				}

				const Terrain* terrain = actor->GetComponent<Terrain>();
				if (!terrain || !terrain->IsValid())
				{
					continue;
				}

				const F32 halfWidth = terrain->GetLocalWidth() * 0.5f;
				const F32 halfDepth = terrain->GetLocalDepth() * 0.5f;
				const F32 height = terrain->GetHeightScale();
				const auto bounds = BoundingBox::CreateFromMinMax(
					{ -halfWidth, std::min(0.0f, height), -halfDepth },
					{ halfWidth, std::max(0.0f, height), halfDepth }).GetTransformed(localToLight);
				receiverBounds = receiverBounds ? BoundingBox::CreateMerged(*receiverBounds, bounds) : bounds;
			}
		}

		if (!receiverBounds || casters.empty())
		{
			return std::nullopt;
		}

		const Vector3D<F32> center = receiverBounds->GetCenter();
		const Vector3D<F32> extents = receiverBounds->GetExtents();
		const F32           texelSize = 2.0f * std::max(extents.GetX(), extents.GetY()) / DIRECTIONAL_SHADOW_SIZE;
		const F32           padding = std::max(1.0f, 2.0f * texelSize);
		const Vector3D<F32> receiverMin = center - extents - Vector3D<F32>::GetOne() * padding;
		const Vector3D<F32> receiverMax = center + extents + Vector3D<F32>::GetOne() * padding;
		F32                 nearest = receiverMin.GetZ();

		// 지형에 닿는 광선과 겹치는 메시만 남깁니다. 화면 밖의 메시도 그림자를 드리울 수 있습니다.
		std::erase_if(
			casters,
			[&](const ShadowCaster& caster)
			{
				const auto casterMin = caster.lightBounds.GetCenter() - caster.lightBounds.GetExtents();
				const auto casterMax = caster.lightBounds.GetCenter() + caster.lightBounds.GetExtents();
				const bool overlapsX = casterMax.GetX() >= receiverMin.GetX() && casterMin.GetX() <= receiverMax.GetX();
				const bool overlapsY = casterMax.GetY() >= receiverMin.GetY() && casterMin.GetY() <= receiverMax.GetY();
				return !overlapsX || !overlapsY || casterMin.GetZ() > receiverMax.GetZ();
			});

		if (casters.empty())
		{
			return std::nullopt;
		}

		for (const ShadowCaster& caster : casters)
		{
			const F32 front = caster.lightBounds.GetCenter().GetZ() - caster.lightBounds.GetExtents().GetZ();
			nearest = std::min(nearest, front - padding);
		}

		constexpr F32 NEAR_PLANE = 1.0f;
		const CameraConstants lightCamera{
			.view = lightBasis * Matrix4x4<F32>::Translate({ 0.0f, 0.0f, NEAR_PLANE - nearest }),
			.projection = Matrix4x4<F32>::Ortho(
				receiverMin.GetX(),
				receiverMax.GetX(),
				receiverMin.GetY(),
				receiverMax.GetY(),
				NEAR_PLANE,
				receiverMax.GetZ() - nearest + NEAR_PLANE)
		};

		if (!directionalShadowTarget)
		{
			auto target = CreateDirectionalShadowTarget(context);
			if (!target)
			{
				LOG_ERROR("주 방향광 그림자 자원을 준비하지 못했습니다: {}", target.error());
				return std::nullopt;
			}

			directionalShadowTarget.emplace(std::move(*target));
		}

		const auto cameraUploaded = commands.SetGraphicsConstants(lightCamera);
		if (!cameraUploaded)
		{
			LOG_ERROR("그림자 패스의 광원 행렬을 바인딩하지 못했습니다: {}", cameraUploaded.error());
			return std::nullopt;
		}

		const auto& target = *directionalShadowTarget;
		const auto  dsv = target.dsvHeap->GetCPUDescriptorHandleForHeapStart();
		auto&       commandList = commands.GetD3DCommandList();

		constexpr F32            SIZE = static_cast<F32>(DIRECTIONAL_SHADOW_SIZE);
		constexpr D3D12_VIEWPORT VIEWPORT{ 0.0f, 0.0f, SIZE, SIZE, 0.0f, 1.0f };
		constexpr D3D12_RECT     SCISSOR{ 0, 0, DIRECTIONAL_SHADOW_SIZE, DIRECTIONAL_SHADOW_SIZE };

		commands.Transition(target.depth, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_DEPTH_WRITE);
		commandList.OMSetRenderTargets(0, nullptr, FALSE, &dsv);
		commandList.ClearDepthStencilView(dsv, D3D12_CLEAR_FLAG_DEPTH, GPUTarget::DEPTH_CLEAR_VALUE, 0, 0, nullptr);
		commandList.RSSetViewports(1, &VIEWPORT);
		commandList.RSSetScissorRects(1, &SCISSOR);
		commands.SetGPUGraphicsPipeline(target.pipeline);
		commands.SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		bool isComplete = true;
		for (const ShadowCaster& caster : casters)
		{
			const auto uploaded = commands.SetGraphicsConstants(ObjectConstants{ .world = caster.world });
			if (!uploaded)
			{
				LOG_ERROR("그림자 패스의 메시 변환을 바인딩하지 못했습니다: {}", uploaded.error());
				isComplete = false;
				break;
			}

			commands.SetVertexBuffer(0, caster.mesh->GetD3DVertexBufferView());
			commands.SetIndexBuffer(caster.mesh->GetD3DIndexBufferView());
			commands.DrawIndexedInstanced(caster.mesh->GetIndexCount(), 1);
		}

		commands.RestoreGPUTarget();
		commands.Transition(target.depth, D3D12_RESOURCE_STATE_DEPTH_WRITE, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
		if (!isComplete)
		{
			return std::nullopt;
		}

		return lightCamera.view * lightCamera.projection;
	}

	const GPUTexture2D* RenderSubsystem::GetDirectionalShadowMap() const noexcept
	{
		return directionalShadowTarget ? &directionalShadowTarget->depth : nullptr;
	}

	std::expected<RenderSubsystem::DirectionalShadowTarget, std::string> RenderSubsystem::CreateDirectionalShadowTarget(
		SystemContext& context)
	{
		AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
		if (!assets)
		{
			return std::unexpected("셰이더를 불러올 에셋 서브시스템을 찾지 못했습니다.");
		}

		const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>("Content/Shaders/ShadowDepth.vert.cso");
		if (!vertex)
		{
			return std::unexpected("그림자 패스의 정점 셰이더를 불러오지 못했습니다.");
		}

		constexpr auto DEPTH_FORMAT = DXGI_FORMAT_D32_FLOAT;
		auto description = vertex->CreatePipelineDescription(DXGI_FORMAT_UNKNOWN);
		description.VS = vertex->GetGPUShader().GetD3DBytecode();
		description.NumRenderTargets = 0;
		description.DSVFormat = DEPTH_FORMAT;
		description.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
		description.RasterizerState.DepthBias = 1;
		description.RasterizerState.SlopeScaledDepthBias = 1.0f;
		auto pipeline = device->CreateGraphicsPipeline(description);
		if (!pipeline)
		{
			return std::unexpected(pipeline.error());
		}

		ID3D12Device& d3dDevice = device->GetD3DDevice();
		const CD3DX12_HEAP_PROPERTIES HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
		const auto TEXTURE_DESCRIPTION = CD3DX12_RESOURCE_DESC::Tex2D(
			DXGI_FORMAT_R32_TYPELESS,
			DIRECTIONAL_SHADOW_SIZE,
			DIRECTIONAL_SHADOW_SIZE,
			1,
			1,
			1,
			0,
			D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL);
		const CD3DX12_CLEAR_VALUE CLEAR_VALUE(DEPTH_FORMAT, GPUTarget::DEPTH_CLEAR_VALUE, 0);
		Microsoft::WRL::ComPtr<ID3D12Resource> depth;
		const HRESULT TEXTURE_RESULT = d3dDevice.CreateCommittedResource(
			&HEAP_PROPERTIES,
			D3D12_HEAP_FLAG_NONE,
			&TEXTURE_DESCRIPTION,
			D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
			&CLEAR_VALUE,
			IID_PPV_ARGS(depth.GetAddressOf()));
		if (FAILED(TEXTURE_RESULT))
		{
			return std::unexpected("주 방향광 깊이 텍스처를 생성하지 못했습니다.");
		}

		const D3D12_DESCRIPTOR_HEAP_DESC HEAP_DESCRIPTION{
			.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV,
			.NumDescriptors = 1
		};
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvHeap;
		const HRESULT HEAP_RESULT = d3dDevice.CreateDescriptorHeap(&HEAP_DESCRIPTION, IID_PPV_ARGS(dsvHeap.GetAddressOf()));
		if (FAILED(HEAP_RESULT))
		{
			return std::unexpected("주 방향광의 깊이 스텐실 뷰를 준비하지 못했습니다.");
		}

		const D3D12_DEPTH_STENCIL_VIEW_DESC DEPTH_VIEW{
			.Format = DEPTH_FORMAT,
			.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D,
			.Flags = D3D12_DSV_FLAG_NONE,
			.Texture2D = { .MipSlice = 0 }
		};
		d3dDevice.CreateDepthStencilView(depth.Get(), &DEPTH_VIEW, dsvHeap->GetCPUDescriptorHandleForHeapStart());
		return DirectionalShadowTarget{ GPUTexture2D(std::move(depth)), std::move(dsvHeap), std::move(*pipeline) };
	}

	std::expected<void, std::string> RenderSubsystem::BindLights(
		const Matrix4x4<F32>& view,
		std::span<const LightBase* const> lights,
		const std::optional<Matrix4x4<F32>>& shadowViewProjection)
	{
		SceneLightConstants constants{};
		constants.lights.front() = {
			.direction = { -0.5f, -1.0f, 0.5f },
			.ambientColor = { 0.15f, 0.15f, 0.15f, 1.0f }
		};

		const LightBase* mainLight = FindMainDirectionalLight(lights);
		if (mainLight)
		{
			constants.lights.front() = mainLight->GetLightConstants();
		}

		if (mainLight && shadowViewProjection)
		{
			constants.shadowViewProjection = *shadowViewProjection;
			constants.directionalShadowEnabled = 1;
		}

		for (const LightBase* light : lights)
		{
			if (constants.lightCount == LightConstants::MAX_LIGHT_COUNT)
			{
				break;
			}

			if (light->GetLightType() != LightType::POINT || !IsLightActive(*light))
			{
				continue;
			}

			LightConstants lightConstants = light->GetLightConstants();
			const bool     canUsePointLight = lightConstants.range > 0.0f && lightConstants.intensity > 0.0f;
			if (!canUsePointLight)
			{
				continue;
			}

			lightConstants.position = view.MultiplyPoint(lightConstants.position);
			constants.lights[constants.lightCount] = lightConstants;
			++constants.lightCount;
		}

		return GetGPUCommandBuffer().SetGraphicsConstants(LightConstants::ROOT_SLOT, constants);
	}

	bool RenderSubsystem::BeginEdgeBlur(SystemContext& context)
	{
		ASSERT_FMT(activeBackBuffer && activeEdgeBlurTarget, "현재 디스플레이 렌더 타깃이 없습니다.");

		const auto BACK_BUFFER_DESC = activeBackBuffer->GetGPUTexture2D().GetD3DResource().GetDesc();
		auto& target = *activeEdgeBlurTarget;
		if (target)
		{
			const auto SCENE_DESC = target->sceneColor.GetD3DResource().GetDesc();
			const bool SIZE_MATCHES = SCENE_DESC.Width == BACK_BUFFER_DESC.Width &&
				SCENE_DESC.Height == BACK_BUFFER_DESC.Height;
			if (!SIZE_MATCHES || SCENE_DESC.Format != BACK_BUFFER_DESC.Format)
			{
				target.reset();
			}
		}

		if (!target)
		{
			target = CreateEdgeBlurTarget(context, BACK_BUFFER_DESC);
			if (!target)
			{
				return false;
			}
		}

		const GPUTarget sceneTarget(GPUTargetCreateInfo{
			.texture = &target->sceneColor,
			.rtvHandle = target->rtvHeap->GetCPUDescriptorHandleForHeapStart(),
			.dsvHandle = activeBackBuffer->GetD3DDSVHandle(),
			.format = BACK_BUFFER_DESC.Format
		});
		commandBuffer->Transition(
			target->sceneColor,
			D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
			D3D12_RESOURCE_STATE_RENDER_TARGET);
		commandBuffer->SetGPUTarget(sceneTarget);
		return true;
	}

	void RenderSubsystem::EndEdgeBlur(const D3D12_RECT& region, F32 strength)
	{
		ASSERT_FMT(activeBackBuffer && activeEdgeBlurTarget && *activeEdgeBlurTarget,
			"가장자리 블러의 장면 컬러 타깃이 없습니다.");

		EdgeBlurTarget&     target = **activeEdgeBlurTarget;
		const GPUTexture2D& scene = target.sceneColor;
		commandBuffer->SetGPUTarget(*activeBackBuffer);
		commandBuffer->Transition(scene, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);

		const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> TEXTURES{ &scene };
		const auto BOUND = commandBuffer->BindTextures(TEXTURES);
		if (!BOUND)
		{
			LOG_ERROR("가장자리 블러에 장면 텍스처를 바인딩하지 못했습니다: {}", BOUND.error());

			const GPUTexture2D& backBuffer = activeBackBuffer->GetGPUTexture2D();
			commandBuffer->Transition(
				scene,
				D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
				D3D12_RESOURCE_STATE_COPY_SOURCE);
			commandBuffer->Transition(backBuffer, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_DEST);

			const CD3DX12_TEXTURE_COPY_LOCATION SOURCE(&scene.GetD3DResource(), 0U);
			const CD3DX12_TEXTURE_COPY_LOCATION DESTINATION(&backBuffer.GetD3DResource(), 0U);
			const CD3DX12_BOX BOX(region.left, region.top, region.right, region.bottom);
			commandBuffer->GetD3DCommandList().CopyTextureRegion(
				&DESTINATION,
				static_cast<U32>(region.left),
				static_cast<U32>(region.top),
				0,
				&SOURCE,
				&BOX);

			commandBuffer->Transition(scene, D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
			commandBuffer->Transition(backBuffer, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_RENDER_TARGET);
			return;
		}

		const F32 WIDTH = static_cast<F32>(region.right - region.left);
		const F32 HEIGHT = static_cast<F32>(region.bottom - region.top);
		const CD3DX12_VIEWPORT VIEWPORT(static_cast<F32>(region.left), static_cast<F32>(region.top), WIDTH, HEIGHT);
		const F32 CONSTANTS[]{ WIDTH, HEIGHT, strength };

		commandBuffer->SetViewport(VIEWPORT);
		commandBuffer->SetScissorRect(region);
		commandBuffer->SetGPUGraphicsPipeline(target.pipeline);
		commandBuffer->SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		commandBuffer->SetGraphicsRootConstants(GPUCommandBuffer::ROOT_CONSTANT_SLOT, std::as_bytes(std::span(CONSTANTS)));
		commandBuffer->Draw(3);

		if (!target.hasLoggedDraw)
		{
			Logger::Log(Logger::Category::INFO, L"가장자리 블러의 첫 합성 명령을 기록했습니다.");
			target.hasLoggedDraw = true;
		}
	}

	std::optional<RenderSubsystem::EdgeBlurTarget> RenderSubsystem::CreateEdgeBlurTarget(
		SystemContext& context,
		const D3D12_RESOURCE_DESC& backBufferDescription)
	{
		AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
		if (!assets)
		{
			return std::nullopt;
		}

		const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>("Content/Shaders/EdgeBlur.vert.cso");
		const ShaderAsset* pixel = assets->LoadAsset<ShaderAsset>("Content/Shaders/EdgeBlur.frag.cso");
		if (!vertex || !pixel)
		{
			return std::nullopt;
		}

		auto pipelineDescription = vertex->CreatePipelineDescription(backBufferDescription.Format);
		pipelineDescription.VS = vertex->GetGPUShader().GetD3DBytecode();
		pipelineDescription.PS = pixel->GetGPUShader().GetD3DBytecode();
		auto pipeline = device->CreateGraphicsPipeline(pipelineDescription);
		if (!pipeline)
		{
			LOG_ERROR("가장자리 블러 파이프라인을 생성하지 못했습니다: {}", pipeline.error());
			return std::nullopt;
		}

		ID3D12Device& d3dDevice = device->GetD3DDevice();
		const CD3DX12_HEAP_PROPERTIES HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
		const auto DESCRIPTION = CD3DX12_RESOURCE_DESC::Tex2D(
			backBufferDescription.Format,
			backBufferDescription.Width,
			backBufferDescription.Height,
			1,
			1,
			1,
			0,
			D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET);

		Microsoft::WRL::ComPtr<ID3D12Resource> sceneColor;
		const HRESULT TEXTURE_RESULT = d3dDevice.CreateCommittedResource(
			&HEAP_PROPERTIES,
			D3D12_HEAP_FLAG_NONE,
			&DESCRIPTION,
			D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
			nullptr,
			IID_PPV_ARGS(sceneColor.GetAddressOf()));
		if (FAILED(TEXTURE_RESULT))
		{
			LOG_ERROR("가장자리 블러의 장면 컬러 텍스처를 생성하지 못했습니다.");
			return std::nullopt;
		}

		const D3D12_DESCRIPTOR_HEAP_DESC HEAP_DESCRIPTION{
			.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV,
			.NumDescriptors = 1
		};
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvHeap;
		const HRESULT HEAP_RESULT = d3dDevice.CreateDescriptorHeap(&HEAP_DESCRIPTION, IID_PPV_ARGS(rtvHeap.GetAddressOf()));
		if (FAILED(HEAP_RESULT))
		{
			LOG_ERROR("가장자리 블러의 렌더 타깃 뷰를 준비하지 못했습니다.");
			return std::nullopt;
		}

		d3dDevice.CreateRenderTargetView(sceneColor.Get(), nullptr, rtvHeap->GetCPUDescriptorHandleForHeapStart());
		return EdgeBlurTarget{ GPUTexture2D(std::move(sceneColor)), std::move(rtvHeap), std::move(*pipeline) };
	}

	SystemStatus RenderSubsystem::OnStartup([[maybe_unused]] SystemContext& context)
	{
		auto newDevice = CreateDevice();
		if (!newDevice)
		{
			LOG_CRITICAL("GPU 디바이스 생성에 실패했습니다: {}", newDevice.error());
			return SystemStatus::FAILURE;
		}

		device = std::move(*newDevice);

		auto newCommandBuffer = device->CreateCommandBuffer();
		if (!newCommandBuffer)
		{
			LOG_ERROR("GPU 명령 버퍼 생성에 실패했습니다: {}", newCommandBuffer.error());
			return SystemStatus::FAILURE;
		}

		commandBuffer = std::move(*newCommandBuffer);

		auto newFence = device->CreateFence();
		if (!newFence)
		{
			LOG_ERROR("GPU 펜스 생성에 실패했습니다: {}", newFence.error());
			return SystemStatus::FAILURE;
		}

		fence = std::move(*newFence);

		return SystemStatus::CONTINUE;
	}

	SystemStatus RenderSubsystem::OnPreTick([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus RenderSubsystem::OnTick([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus RenderSubsystem::OnPostTick(SystemContext& context)
	{
		const auto resetResult = commandBuffer->Reset();
		if (!resetResult)
		{
			LOG_ERROR("{}", resetResult.error());
			return SystemStatus::FAILURE;
		}

		for (auto& [display, swapChain] : swapChains)
		{
			const GPUTarget     target = swapChain.GetGPUCurrentTarget();
			const GPUTexture2D& backBuffer = target.GetGPUTexture2D();

			commandBuffer->Transition(backBuffer, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
			commandBuffer->SetGPUTarget(target);

			activeBackBuffer = &target;
			activeEdgeBlurTarget = &edgeBlurTargets[display];
			onRender.Broadcast(context);
			activeEdgeBlurTarget = nullptr;
			activeBackBuffer = nullptr;

			commandBuffer->Transition(backBuffer, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
		}

		const auto submitResult = commandBuffer->Submit();
		if (!submitResult)
		{
			LOG_CRITICAL("GPU 명령 버퍼 제출에 실패했습니다: {}", submitResult.error());
			return SystemStatus::FAILURE;
		}

		for (auto& swapChain : swapChains | std::views::values)
		{
			swapChain.Present();
		}

		fence->Signal(*device);
		fence->Wait();

		return SystemStatus::CONTINUE;
	}

	bool RenderSubsystem::PrepareMeshDecalPipeline(SystemContext& context)
	{
		if (meshDecalPipeline)
		{
			return true;
		}

		AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
		if (!assets || !device)
		{
			return false;
		}

		const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>("Content/Shaders/DecalMesh.vert.cso");
		const ShaderAsset* pixel = assets->LoadAsset<ShaderAsset>("Content/Shaders/DecalMesh.frag.cso");
		if (!vertex || !pixel)
		{
			LOG_ERROR("메시 데칼 셰이더를 불러오지 못했습니다.");
			return false;
		}

		D3D12_GRAPHICS_PIPELINE_STATE_DESC description = vertex->CreatePipelineDescription(MESH_DECAL_TARGET_FORMAT);
		description.VS = vertex->GetGPUShader().GetD3DBytecode();
		description.PS = pixel->GetGPUShader().GetD3DBytecode();
		description.RasterizerState.DepthBias = -2;

		D3D12_RENDER_TARGET_BLEND_DESC& blend = description.BlendState.RenderTarget[0];
		blend.BlendEnable = TRUE;
		blend.SrcBlend = D3D12_BLEND_ZERO;
		blend.DestBlend = D3D12_BLEND_SRC_COLOR;
		blend.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_RED | D3D12_COLOR_WRITE_ENABLE_GREEN |
									  D3D12_COLOR_WRITE_ENABLE_BLUE;

		auto created = device->CreateGraphicsPipeline(description);
		if (!created)
		{
			LOG_ERROR("메시 데칼 파이프라인을 생성하지 못했습니다: {}", created.error());
			return false;
		}

		meshDecalPipeline.emplace(std::move(*created));
		return true;
	}

	const GPUGraphicsPipeline* RenderSubsystem::GetMeshDecalPipeline() const noexcept
	{
		return meshDecalPipeline ? &*meshDecalPipeline : nullptr;
	}

	const GPUGraphicsPipeline* RenderSubsystem::GetTrailPipeline(SystemContext& context, DXGI_FORMAT format)
	{
		if (format == DXGI_FORMAT_UNKNOWN || !device)
		{
			return nullptr;
		}

		AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
		if (!assets)
		{
			return nullptr;
		}

		const auto [entry, inserted] = trailPipelines.try_emplace(format);
		auto& pipeline = entry->second;
		if (!inserted)
		{
			return pipeline ? &*pipeline : nullptr;
		}

		const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>("Content/Shaders/Trail.vert.cso");
		const ShaderAsset* pixel = assets->LoadAsset<ShaderAsset>("Content/Shaders/Trail.frag.cso");
		if (!vertex || !pixel)
		{
			LOG_ERROR("트레일 셰이더를 불러오지 못했습니다.");
			return nullptr;
		}

		auto description = vertex->CreatePipelineDescription(format);
		description.VS = vertex->GetGPUShader().GetD3DBytecode();
		description.PS = pixel->GetGPUShader().GetD3DBytecode();

		auto created = device->CreateGraphicsPipeline(description);
		if (!created)
		{
			LOG_ERROR("트레일 파이프라인을 생성하지 못했습니다: {}", created.error());
			return nullptr;
		}

		return &pipeline.emplace(std::move(*created));
	}

	void RenderSubsystem::OnShutdown([[maybe_unused]] SystemContext& context)
	{
		onRender.Clear();
		edgeBlurTargets.clear();
		swapChains.clear();
		commandBuffer.reset();
		meshDecalPipeline.reset();
		trailPipelines.clear();
		directionalShadowTarget.reset();
		fence.reset();
		device.reset();
	}

	void RenderSubsystem::OnDisplayCreate(const DisplayCreateEvent& event)
	{
		const Display* display = event.display;
		if (!display)
		{
			return;
		}

		DXGI_SWAP_CHAIN_DESC1 description{};
		description.Width = display->GetClientSize().GetX();
		description.Height = display->GetClientSize().GetY();
		description.BufferCount = 2;
		description.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		description.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		description.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
		description.SampleDesc.Count = 1;

		auto result = device->CreateSwapChain(display, description);
		if (!result)
		{
			LOG_ERROR("GPU 스왑체인 생성에 실패했습니다: {}", result.error());
			return;
		}

		swapChains.emplace(display->GetID(), std::move(*result));
	}

	void RenderSubsystem::OnDisplayClose(const DisplayCloseEvent& event)
	{
		const Display* display = event.display;
		if (!display)
		{
			return;
		}

		if (const auto result = swapChains.find(display->GetID()); result != swapChains.end())
		{
			edgeBlurTargets.erase(display->GetID());
			swapChains.erase(result);
		}
	}

	std::expected<GPUDevice, std::string> RenderSubsystem::CreateDevice() const
	{
		auto dxgiFactory = CreateDXGIFactory();
		if (!dxgiFactory)
		{
			return std::unexpected(std::move(dxgiFactory.error()));
		}

		for (UINT adapterIndex = 0;; ++adapterIndex)
		{
			Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter;
			if (FAILED((*dxgiFactory)->EnumAdapters1(adapterIndex, adapter.GetAddressOf())))
			{
				break;
			}

			DXGI_ADAPTER_DESC1 adapterDescription{};
			adapter->GetDesc1(&adapterDescription);
			if (adapterDescription.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
			{
				continue;
			}

			Microsoft::WRL::ComPtr<ID3D12Device> d3dDevice;
			if (FAILED(
					D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_12_0, IID_PPV_ARGS(d3dDevice.GetAddressOf()))))
			{
				continue;
			}

			D3D12_COMMAND_QUEUE_DESC queueDescription{};
			queueDescription.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
			queueDescription.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;
			queueDescription.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
			queueDescription.NodeMask = 0;

			Microsoft::WRL::ComPtr<ID3D12CommandQueue> d3dCommandQueue;
			if (FAILED(d3dDevice->CreateCommandQueue(&queueDescription, IID_PPV_ARGS(d3dCommandQueue.GetAddressOf()))))
			{
				return std::unexpected("D3D12 명령 큐 생성에 실패했습니다.");
			}

			auto rootSignature = CreateSharedRootSignature(*d3dDevice.Get());
			if (!rootSignature)
			{
				return std::unexpected(std::move(rootSignature.error()));
			}

			return GPUDevice(
				GPUDeviceCreateInfo{ .dxgiFactory = std::move(*dxgiFactory),
									 .d3dDevice = std::move(d3dDevice),
									 .d3dCommandQueue = std::move(d3dCommandQueue),
									 .d3dRootSignature = std::move(*rootSignature) });
		}

		return std::unexpected("GPU 디바이스 생성에 실패했습니다.");
	}
}
