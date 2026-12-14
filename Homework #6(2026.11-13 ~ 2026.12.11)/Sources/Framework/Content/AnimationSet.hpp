/**
 * @file
 * @brief 재생 이름으로 애니메이션 클립을 등록하고 조회하는 인터페이스를 선언합니다.
 */

#pragma once

#include <functional>
#include <map>
#include <string>
#include <string_view>

namespace TUK
{
	class AnimationClip;

	/**
	 * @class AnimationSet
	 * @brief 재생 이름으로 애니메이션 클립을 등록하고 조회하는 기능을 제공합니다.
	 * @note 등록된 클립의 수명은 호출자가 보장해야 합니다.
	 */
	class AnimationSet final
	{
	public:
		/**
		 * @brief 이름에 클립을 연결합니다.
		 * @param[in] name 클립을 재생할 때 사용할 이름
		 * @param[in] clip 연결할 비소유 클립 포인터
		 * @return 클립 등록 성공 여부
		 * @retval false 이름이 비었거나 중복되거나 클립이 `nullptr`인 경우
		 */
		bool AddClip(std::string_view name, const AnimationClip* clip);

		/**
		 * @brief 재생 이름으로 클립을 찾습니다.
		 * @param[in] name 찾을 클립의 재생 이름
		 * @return 연결된 클립의 비소유 포인터
		 * @retval nullptr 일치하는 이름의 클립이 없는 경우
		 */
		[[nodiscard]] const AnimationClip* FindClipByName(std::string_view name) const noexcept;

	private:
		/**
		 * @brief 재생 이름과 비소유 클립 포인터의 대응 목록.
		 */
		std::map<std::string, const AnimationClip*, std::less<>> clips;
	};

	inline bool AnimationSet::AddClip(std::string_view name, const AnimationClip* clip)
	{
		return !name.empty() && clip && clips.try_emplace(std::string(name), clip).second;
	}

	inline const AnimationClip* AnimationSet::FindClipByName(std::string_view name) const noexcept
	{
		const auto it = clips.find(name);
		return it == clips.end() ? nullptr : it->second;
	}
}
