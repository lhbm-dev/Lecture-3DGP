/**
 * @file
 * @brief 피격된 메시 표면에 그을음 텍스처를 합성하는 인터페이스를 선언합니다.
 */

#pragma once

#include <array>
#include <expected>
#include <string>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"

namespace TUK
{
	class AssetSubsystem;
	class TextureAsset;
	struct Ray;
}

/**
 * @class ImpactScorchRenderer
 * @brief 피격으로 생긴 그을음을 메시의 로컬 표면에 유지하고 렌더링합니다.
 */
class ImpactScorchRenderer final : public TUK::ComponentBase
{
public:
	/**
	 * @brief 기본 메시 표면 그을음 크기.
	 */
	static constexpr TUK::F32 DEFAULT_MARK_SIZE = 1.45f;

	using ComponentBase::ComponentBase;

	/**
	 * @brief 그을음 텍스처를 메시의 색상에 합성할 파이프라인을 생성합니다.
	 * @param[in,out] assets 셰이더 에셋을 불러올 서브시스템
	 * @param[in] device 파이프라인을 생성할 그래픽 장치
	 * @return 생성한 파이프라인, 실패하면 오류 메시지
	 */
	[[nodiscard]] static std::expected<TUK::GPUGraphicsPipeline, std::string> CreatePipeline(
		TUK::AssetSubsystem* assets,
		const TUK::GPUDevice& device);

	/**
	 * @brief 피격 광선과 교차한 대상의 메시 표면에 그을음을 추가합니다.
	 * @param[in,out] target 피격된 액터
	 * @param[in] ray 피격을 일으킨 광선
	 * @param[in] texture 그을음 텍스처
	 * @param[in] pipeline 그을음 렌더링에 사용할 파이프라인
	 * @param[in] markSize 월드 단위 그을음 크기
	 * @pre 텍스처와 파이프라인은 해당 스테이지의 렌더링 중 유효해야 합니다.
	 */
	static void PlaceMark(
		TUK::Actor* target,
		const TUK::Ray& ray,
		const TUK::TextureAsset* texture,
		const TUK::GPUGraphicsPipeline& pipeline,
		TUK::F32 markSize = DEFAULT_MARK_SIZE);

	/**
	 * @brief 현재 카메라 기준 직교 투영 축으로 대상 메시 계층 표면에 그을음을 투영합니다.
	 * @param[in,out] target 그을음을 붙일 루트 액터
	 * @param[in] worldCenter 투영 중심의 월드 좌표
	 * @param[in] cameraRight 카메라의 월드 오른쪽 단위 벡터
	 * @param[in] cameraUp 카메라의 월드 위쪽 단위 벡터
	 * @param[in] cameraForward 카메라의 월드 시선 방향 단위 벡터
	 * @param[in] texture 그을음 텍스처
	 * @param[in] pipeline 그을음 렌더링에 사용할 파이프라인
	 * @param[in] markSize 월드 단위 그을음 크기
	 */
	static void PlaceOrthographicMark(
		TUK::Actor* target,
		const TUK::Vector3D<TUK::F32>& worldCenter,
		const TUK::Vector3D<TUK::F32>& cameraRight,
		const TUK::Vector3D<TUK::F32>& cameraUp,
		const TUK::Vector3D<TUK::F32>& cameraForward,
		const TUK::TextureAsset* texture,
		const TUK::GPUGraphicsPipeline& pipeline,
		TUK::F32 markSize);

	/**
	 * @brief 소유 액터의 메시 표면을 렌더링할 때 호출됩니다.
	 * @param[in,out] context 렌더링 명령 버퍼에 접근할 시스템 컨텍스트
	 */
	void OnRender(TUK::SystemContext& context) override;

private:
	/**
	 * @brief 메시 하나에 유지할 최대 그을음 수.
	 */
	static constexpr TUK::U32 MAX_MARKS = 4;

	/**
	 * @struct Mark
	 * @brief 메시 로컬 공간에서 그을음을 투영할 위치와 축을 정의합니다.
	 */
	struct Mark final
	{
		/**
		 * @brief 그을음 중심의 메시 로컬 위치.
		 */
		TUK::Vector4D<TUK::F32> center{};

		/**
		 * @brief 가로 투영축과 로컬 너비의 역수.
		 */
		TUK::Vector4D<TUK::F32> horizontal{};

		/**
		 * @brief 세로 투영축과 로컬 높이의 역수.
		 */
		TUK::Vector4D<TUK::F32> vertical{};

		/**
		 * @brief 피격 표면의 법선과 로컬 투영 깊이의 절반.
		 */
		TUK::Vector4D<TUK::F32> normalDepth{};
	};

	static_assert(sizeof(Mark) == 16 * sizeof(TUK::F32));

	/**
	 * @brief 현재 메시 표면에 남은 그을음의 투영 상수 목록.
	 */
	std::array<Mark, MAX_MARKS> marks{};

	/**
	 * @brief 각 그을음 슬롯에 대응하는 텍스처 에셋.
	 */
	std::array<const TUK::TextureAsset*, MAX_MARKS> markTextures{};

	/**
	 * @brief 다음 피격으로 갱신할 그을음 슬롯.
	 */
	TUK::U32 nextMark = 0;

	/**
	 * @brief 스테이지가 소유한 그을음 그래픽 파이프라인.
	 */
	const TUK::GPUGraphicsPipeline* pipeline = nullptr;
};
