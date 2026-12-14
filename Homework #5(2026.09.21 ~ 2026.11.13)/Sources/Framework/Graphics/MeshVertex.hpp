/**
 * @file
 * @brief 메시 정점 속성 구조체와 Direct3D 12 입력 레이아웃 서술자를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector2D.hpp"
#include "../Math/Vector3D.hpp"

namespace TUK
{
	/**
	 * @struct MeshVertex
	 * @brief 메시 입력 레이아웃에서 사용하는 정점 속성을 정의합니다.
	 */
	struct MeshVertex final
	{
		/**
		 * @brief 메시의 로컬 좌표계에서 해당 정점의 위치.
		 */
		Vector3D<F32> position{};

		/**
		 * @brief 표면의 법선 벡터.
		 */
		Vector3D<F32> normal{};

		/**
		 * @brief 색상.
		 */
		ColorRGBA<F32> color{};

		/**
		 * @brief 텍스처 좌표.
		 */
		Vector2D<F32> textureCoordinate{};
	};

	inline constexpr std::array<D3D12_INPUT_ELEMENT_DESC, 4> MESH_VERTEX_INPUT_ELEMENTS{
		D3D12_INPUT_ELEMENT_DESC{ "POSITION",
								  0,
								  DXGI_FORMAT_R32G32B32_FLOAT,
								  0,
								  static_cast<U32>(offsetof(MeshVertex, position)),
								  D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
								  0 },
		D3D12_INPUT_ELEMENT_DESC{ "NORMAL",
								  0,
								  DXGI_FORMAT_R32G32B32_FLOAT,
								  0,
								  static_cast<U32>(offsetof(MeshVertex, normal)),
								  D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
								  0 },
		D3D12_INPUT_ELEMENT_DESC{ "COLOR",
								  0,
								  DXGI_FORMAT_R32G32B32A32_FLOAT,
								  0,
								  static_cast<U32>(offsetof(MeshVertex, color)),
								  D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
								  0 },
		D3D12_INPUT_ELEMENT_DESC{ "TEXCOORD",
								  0,
								  DXGI_FORMAT_R32G32_FLOAT,
								  0,
								  static_cast<U32>(offsetof(MeshVertex, textureCoordinate)),
								  D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
								  0 }
	};
}
