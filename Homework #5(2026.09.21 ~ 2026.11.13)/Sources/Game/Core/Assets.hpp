/**
 * @file
 * @brief 게임 코드에서 공용 에셋 서브시스템에 접근하는 함수를 선언합니다.
 */

#pragma once

#include "Framework/Resources.hpp"

namespace Assets
{
	/**
	 * @brief 게임 코드에서 사용할 에셋 서브시스템을 연결합니다.
	 * @param[in,out] subsystem 연결할 에셋 서브시스템 포인터
	 */
	void Initialize(TUK::AssetSubsystem* subsystem) noexcept;

	/**
	 * @brief 연결된 에셋 서브시스템 참조를 해제합니다.
	 */
	void Release() noexcept;

	/**
	 * @brief 현재 연결된 에셋 서브시스템을 반환합니다.
	 * @return 에셋 서브시스템 포인터
	 * @retval nullptr 초기화되지 않았거나 해제된 경우
	 */
	[[nodiscard]] TUK::AssetSubsystem* GetSubsystem() noexcept;

	/**
	 * @brief 지정한 경로의 에셋을 로드하거나 캐시에서 조회합니다.
	 * @tparam TAsset 로드하거나 조회할 에셋 타입
	 * @param[in] path 로드하거나 조회할 에셋 파일 경로
	 * @return 에셋 서브시스템이 관리하는 에셋 포인터
	 * @retval nullptr 서브시스템이 없거나 에셋 로드에 실패한 경우
	 */
	template <std::derived_from<TUK::Asset> TAsset>
	[[nodiscard]] const TAsset* LoadAsset(const std::filesystem::path& path);

	/**
	 * @brief 지정한 경로의 에셋을 에셋 서브시스템에서 언로드합니다.
	 * @param[in] path 언로드할 에셋 파일 경로
	 */
	void UnloadAsset(const std::filesystem::path& path);

	/**
	 * @brief 로드된 모든 에셋을 에셋 서브시스템에서 언로드합니다.
	 */
	void UnloadAllAssets() noexcept;
}

template <std::derived_from<TUK::Asset> TAsset>
inline const TAsset* Assets::LoadAsset(const std::filesystem::path& path)
{
	TUK::AssetSubsystem* subsystem = GetSubsystem();
	return subsystem ? subsystem->LoadAsset<TAsset>(path) : nullptr;
}
