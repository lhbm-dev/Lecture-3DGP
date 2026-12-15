/**
 * @file
 * @brief 애니메이션 재생 상태 갱신과 본 변환 행렬 계산을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Animator.hpp"

#include "AnimationClip.hpp"
#include "GameObject.hpp"
#include "MathF.hpp"
#include "ResourceSystem.hpp"
#include "TimeSystem.hpp"
#include "Transform.hpp"

namespace TUK
{
	void Animator::Play(AnimationClip* clip, bool loop)
	{
		if (currentClip == clip && isPlaying)
		{
			return;
		}

		currentClip = clip;
		isLooping = loop;
		currentTime = 0.0f;
		isPlaying = (currentClip != nullptr);
	}

	void Animator::Stop()
	{
		isPlaying = false;
		currentTime = 0.0f;
	}

	void Animator::Pause()
	{
		isPlaying = false;
	}

	void Animator::Resume()
	{
		if (currentClip != nullptr)
		{
			isPlaying = true;
		}
	}

	bool Animator::IsPlaying() const noexcept
	{
		return isPlaying;
	}

	AnimationClip* Animator::GetCurrentClip() const noexcept
	{
		return currentClip;
	}

	void Animator::OnAwake()
	{
		RefreshNodeMap();
	}

	void Animator::OnUpdate()
	{
		if (!isPlaying || currentClip == nullptr)
		{
			return;
		}

		currentTime += TimeSystem::GetInstance().GetDeltaTime();

		float duration{ currentClip->GetDuration() };
		if (currentTime >= duration)
		{
			if (isLooping)
			{
				currentTime = std::fmod(currentTime, duration);
			}
			else
			{
				currentTime = duration;
				isPlaying = false;
			}
		}

		ApplyAnimation(currentTime);
	}

	void Animator::OnDisable()
	{
		Stop();
	}

	void Animator::RefreshNodeMap()
	{
		nodeMap.clear();

		GameObject* const owner{ GetOwner() };
		Transform* const  rootTransform{ owner->GetComponent<Transform>() };

		auto traverse = [&](this auto& self, Transform* current) -> void
		{
			if (current == nullptr)
			{
				return;
			}

			this->nodeMap[current->GetOwner()->GetName()] = current;

			for (Transform* child : current->GetChildren())
			{
				self(child);
			}
		};

		traverse(rootTransform);
	}

	void Animator::ApplyAnimation(float time)
	{
		if (currentClip == nullptr)
		{
			return;
		}

		for (const AnimationTrack& track : currentClip->GetTracks())
		{
			if (track.keyframes.empty())
			{
				continue;
			}

			Transform* targetTransform{ nullptr };

			if (track.nodeName == L"Self")
			{
				targetTransform = GetOwner()->GetComponent<Transform>();
			}
			else
			{
				auto it{ nodeMap.find(track.nodeName) };
				if (it != nodeMap.end())
				{
					targetTransform = it->second;
				}
			}

			if (targetTransform == nullptr)
			{
				continue;
			}

			if (HasPositionChanged(track.keyframes))
			{
				targetTransform->SetLocalPosition(InterpolatePosition(track.keyframes, time));
			}

			if (HasScaleChanged(track.keyframes))
			{
				targetTransform->SetLocalScale(InterpolateScale(track.keyframes, time));
			}

			if (HasRotationChanged(track.keyframes))
			{
				targetTransform->SetLocalRotation(InterpolateRotation(track.keyframes, time));
			}
		}
	}

	bool Animator::HasPositionChanged(std::span<const KeyframeData> keys) const
	{
		if (keys.size() <= 1)
		{
			return false;
		}

		const Vector3D& first{ keys.front().position };
		for (std::size_t i{ 1 }; i < keys.size(); ++i)
		{
			if (Vector3D::Distance(first, keys[i].position) > 0.001f)
			{
				return true;
			}
		}

		return false;
	}

	bool Animator::HasRotationChanged(std::span<const KeyframeData> keys) const
	{
		if (keys.size() <= 1)
		{
			return false;
		}

		const Quaternion& first{ keys.front().rotation };
		for (std::size_t i{ 1 }; i < keys.size(); ++i)
		{
			if (Quaternion::Angle(first, keys[i].rotation) > 0.001f)
			{
				return true;
			}
		}

		return false;
	}

	bool Animator::HasScaleChanged(std::span<const KeyframeData> keys) const
	{
		if (keys.size() <= 1)
		{
			return false;
		}

		const Vector3D& first{ keys.front().scale };
		for (std::size_t i{ 1 }; i < keys.size(); ++i)
		{
			if (Vector3D::Distance(first, keys[i].scale) > 0.001f)
			{
				return true;
			}
		}

		return false;
	}

	Vector3D Animator::InterpolatePosition(std::span<const KeyframeData> keys, float time) const
	{
		if (keys.empty())
		{
			return Vector3D::GetZero();
		}

		if (keys.size() == 1 || time <= keys.front().time)
		{
			return keys.front().position;
		}

		if (time >= keys.back().time)
		{
			return keys.back().position;
		}

		for (std::size_t i{ 0 }; i < keys.size() - 1; ++i)
		{
			const KeyframeData& curr{ keys[i] };
			const KeyframeData& next{ keys[i + 1] };

			if (time >= curr.time && time < next.time)
			{
				const float t{ (time - curr.time) / (next.time - curr.time) };
				return Vector3D::Lerp(curr.position, next.position, t);
			}
		}

		return keys.back().position;
	}

	Quaternion Animator::InterpolateRotation(std::span<const KeyframeData> keys, float time) const
	{
		if (keys.empty())
		{
			return Quaternion::GetIdentity();
		}

		if (keys.size() == 1 || time <= keys.front().time)
		{
			return keys.front().rotation;
		}

		if (time >= keys.back().time)
		{
			return keys.back().rotation;
		}

		for (std::size_t i{ 0 }; i < keys.size() - 1; ++i)
		{
			const KeyframeData& curr{ keys[i] };
			const KeyframeData& next{ keys[i + 1] };

			if (time >= curr.time && time < next.time)
			{
				const float t{ (time - curr.time) / (next.time - curr.time) };
				return Quaternion::Slerp(curr.rotation, next.rotation, t);
			}
		}

		return keys.back().rotation;
	}

	Vector3D Animator::InterpolateScale(std::span<const KeyframeData> keys, float time) const
	{
		if (keys.empty())
		{
			return Vector3D::GetOne();
		}

		if (keys.size() == 1 || time <= keys.front().time)
		{
			return keys.front().scale;
		}

		if (time >= keys.back().time)
		{
			return keys.back().scale;
		}

		for (std::size_t i{ 0 }; i < keys.size() - 1; ++i)
		{
			const KeyframeData& curr{ keys[i] };
			const KeyframeData& next{ keys[i + 1] };

			if (time >= curr.time && time < next.time)
			{
				const float t{ (time - curr.time) / (next.time - curr.time) };
				return Vector3D::Lerp(curr.scale, next.scale, t);
			}
		}

		return keys.back().scale;
	}
}
