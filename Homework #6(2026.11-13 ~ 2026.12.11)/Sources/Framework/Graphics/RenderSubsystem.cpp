/**
 * @file
 * @brief 창별 스왑 체인 관리와 프레임 렌더링 명령 기록 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "RenderSubsystem.hpp"

#include <array>
#include <cstring>

#include "../Core/Logger.hpp"
#include "../Core/Types.hpp"

#include "../Actors/Actor.hpp"

#include "../Platform/Display.hpp"
#include "../Platform/DisplayEvents.hpp"

#include "GPUTexture2D.hpp"
#include "LightBase.hpp"

namespace TUK
{
	namespace
	{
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

			return { makeSampler(D3D12_FILTER_MIN_MAG_MIP_LINEAR, D3D12_TEXTURE_ADDRESS_MODE_WRAP, 0),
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
			std::array<CD3DX12_ROOT_PARAMETER1, GPUCommandBuffer::TERRAIN_DECAL_ROOT_SLOT + 1> parameters{};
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

	std::expected<void, std::string> RenderSubsystem::BindLights(
		const Matrix4x4<F32>& view,
		std::span<const LightBase* const> lights)
	{
		std::array<LightConstants, LightConstants::MAX_LIGHT_COUNT> constants{};
		U32                                                         lightCount = 1;
		bool                                                        hasMainLight = false;

		constants.front() = {
			.direction = { -0.5f, -1.0f, 0.5f },
			.ambientColor = { 0.15f, 0.15f, 0.15f, 1.0f }
		};

		for (const LightBase* light : lights)
		{
			const Actor*  owner = light->GetOwner();
			const bool    isActive = light->IsEnabled() && !light->IsDestroyed() &&
			                         owner->IsEnabled() && !owner->IsDestroyed();

			if (!isActive)
			{
				continue;
			}

			const LightType lightType = light->GetLightType();
			if (lightType == LightType::DIRECTIONAL)
			{
				if (!hasMainLight)
				{
					constants.front() = light->GetLightConstants();
					hasMainLight = true;
				}
			}
			else if (lightType == LightType::POINT && lightCount < LightConstants::MAX_LIGHT_COUNT)
			{
				LightConstants lightConstants = light->GetLightConstants();
				const bool     canUsePointLight = lightConstants.range > 0.0f && lightConstants.intensity > 0.0f;

				if (canUsePointLight)
				{
					lightConstants.position = view.MultiplyPoint(lightConstants.position);
					constants[lightCount] = lightConstants;
					++lightCount;
				}
			}

			if (hasMainLight && lightCount == LightConstants::MAX_LIGHT_COUNT)
			{
				break;
			}
		}

		// LightBuffer의 배열 끝에 셰이더가 순회할 광원 수를 기록합니다.
		constexpr USize COUNT_OFFSET = sizeof(LightConstants) * LightConstants::MAX_LIGHT_COUNT;

		std::array<Byte, COUNT_OFFSET + sizeof(U32)> bytes;
		std::memcpy(bytes.data(), constants.data(), COUNT_OFFSET);
		std::memcpy(bytes.data() + COUNT_OFFSET, &lightCount, sizeof(lightCount));
		return GetGPUCommandBuffer().SetGraphicsConstants(LightConstants::ROOT_SLOT, std::span<const Byte>{ bytes });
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
		if (auto result = commandBuffer->Reset(); !result)
		{
			LOG_ERROR("{}", result.error());
			return SystemStatus::FAILURE;
		}

		for (auto& [display, swapChain] : swapChains)
		{
			const GPUTarget     target = swapChain.GetGPUCurrentTarget();
			const GPUTexture2D& backBuffer = target.GetGPUTexture2D();

			commandBuffer->Transition(backBuffer, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
			commandBuffer->SetGPUTarget(target);

			onRender.Broadcast(context);

			commandBuffer->Transition(backBuffer, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
		}

		if (auto result = commandBuffer->Submit(); !result)
		{
			LOG_CRITICAL("GPU 명령 버퍼 제출에 실패했습니다: {}", result.error());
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

	void RenderSubsystem::OnShutdown([[maybe_unused]] SystemContext& context)
	{
		onRender.Clear();
		swapChains.clear();
		commandBuffer.reset();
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
