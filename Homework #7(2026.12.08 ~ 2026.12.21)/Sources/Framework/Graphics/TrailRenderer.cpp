/**
 * @file
 * @brief 트레일의 위치 기록, 수명 갱신과 투명 렌더링을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TrailRenderer.hpp"

#include <algorithm>
#include <array>

#include "../Actors/Actor.hpp"
#include "../Actors/Transform.hpp"
#include "../Actors/WorldBase.hpp"

#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "../Math/Mathf.hpp"

#include "../Platform/TimeSubsystem.hpp"

#include "GPUCommandBuffer.hpp"
#include "RenderSubsystem.hpp"

namespace TUK
{
	void TrailRenderer::OnLateUpdate(SystemContext& context)
	{
		const TimeSubsystem* clock = context.GetEngineSubsystem<TimeSubsystem>();
		if (!clock)
		{
			return;
		}

		UpdateClock(*clock);
		if (!emitting || time <= 0.0f)
		{
			return;
		}

		const Vector3D<F32> POSITION = GetTransform()->GetWorldPosition();
		if (startsNewSegment || points.empty())
		{
			AppendPoint(POSITION);
			return;
		}

		const F32 DISTANCE_SQUARED = (POSITION - points.back().position).GetSqrMagnitude();
		if (DISTANCE_SQUARED <= Mathf::EPSILON * Mathf::EPSILON)
		{
			liveHead.reset();
			return;
		}

		if (DISTANCE_SQUARED >= minVertexDistance * minVertexDistance)
		{
			AppendPoint(POSITION);
			return;
		}

		if (!liveHead || (POSITION - liveHead->position).GetSqrMagnitude() > Mathf::EPSILON * Mathf::EPSILON)
		{
			liveHead = TrailPoint{ POSITION, elapsedTime };
		}
	}

	void TrailRenderer::OnDisable(SystemContext&)
	{
		Clear();
	}

	bool TrailRenderer::IsEmitting() const noexcept
	{
		return emitting;
	}

	void TrailRenderer::SetEmitting(bool value) noexcept
	{
		if (emitting == value)
		{
			return;
		}

		emitting = value;
		if (emitting)
		{
			startsNewSegment = true;
		}
	}

	void TrailRenderer::AddPosition(const Vector3D<F32>& position)
	{
		if (const TimeSubsystem* clock = GetSystemContext().GetEngineSubsystem<TimeSubsystem>())
		{
			UpdateClock(*clock);
		}

		if (time > 0.0f)
		{
			AppendPoint(position);
		}
	}

	U32 TrailRenderer::GetPositionCount() const noexcept
	{
		return static_cast<U32>(points.size()) + (liveHead ? 1u : 0u);
	}

	void TrailRenderer::Clear() noexcept
	{
		points.clear();
		liveHead.reset();
		startsNewSegment = true;
	}

	F32 TrailRenderer::GetTime() const noexcept
	{
		return time;
	}

	void TrailRenderer::SetTime(F32 value) noexcept
	{
		time = std::max(0.0f, value);
		if (time == 0.0f)
		{
			Clear();
		}
	}

	F32 TrailRenderer::GetMinVertexDistance() const noexcept
	{
		return minVertexDistance;
	}

	void TrailRenderer::SetMinVertexDistance(F32 value) noexcept
	{
		minVertexDistance = std::max(0.0f, value);
	}

	F32 TrailRenderer::GetStartWidth() const noexcept
	{
		return startWidth;
	}

	void TrailRenderer::SetStartWidth(F32 value) noexcept
	{
		startWidth = std::max(0.0f, value);
	}

	F32 TrailRenderer::GetEndWidth() const noexcept
	{
		return endWidth;
	}

	void TrailRenderer::SetEndWidth(F32 value) noexcept
	{
		endWidth = std::max(0.0f, value);
	}

	const ColorRGBA<F32>& TrailRenderer::GetStartColor() const noexcept
	{
		return startColor;
	}

	void TrailRenderer::SetStartColor(const ColorRGBA<F32>& value) noexcept
	{
		startColor = value;
	}

	const ColorRGBA<F32>& TrailRenderer::GetEndColor() const noexcept
	{
		return endColor;
	}

	void TrailRenderer::SetEndColor(const ColorRGBA<F32>& value) noexcept
	{
		endColor = value;
	}

	void TrailRenderer::UpdateClock(const TimeSubsystem& clock) noexcept
	{
		const U32 FRAME = clock.GetFrameCount();
		if (lastFrame != FRAME)
		{
			lastFrame = FRAME;
			elapsedTime += clock.GetDeltaTime();
		}

		while (!points.empty() && elapsedTime - points.front().timestamp >= time)
		{
			points.pop_front();
		}

		if (liveHead && elapsedTime - liveHead->timestamp >= time)
		{
			liveHead.reset();
		}
	}

	void TrailRenderer::AppendPoint(const Vector3D<F32>& position)
	{
		if (liveHead && (startsNewSegment || points.empty()))
		{
			points.push_back(*liveHead);
		}

		liveHead.reset();
		const bool IS_SAME_POSITION = !points.empty() &&
			(position - points.back().position).GetSqrMagnitude() <= Mathf::EPSILON * Mathf::EPSILON;
		if (!startsNewSegment && IS_SAME_POSITION)
		{
			return;
		}

		points.push_back({ position, elapsedTime, startsNewSegment });
		startsNewSegment = false;

		while (points.size() > POINT_CAPACITY)
		{
			points.pop_front();
		}
	}

	void TrailRenderer::DrawWorld(const WorldBase& world, SystemContext& context)
	{
		RenderSubsystem* render = context.GetEngineSubsystem<RenderSubsystem>();
		if (!render)
		{
			return;
		}

		for (const Actor* actor : world.GetActors())
		{
			if (!actor->IsEnabled() || actor->IsDestroyed())
			{
				continue;
			}

			const TrailRenderer* trail = actor->GetComponent<TrailRenderer>();
			if (trail && trail->IsEnabled())
			{
				trail->Draw(*render, context);
			}
		}
	}

	void TrailRenderer::Draw(RenderSubsystem& render, SystemContext& context) const
	{
		if (GetPositionCount() < 2 || time <= 0.0f)
		{
			return;
		}

		GPUCommandBuffer& commands = render.GetGPUCommandBuffer();
		const GPUGraphicsPipeline* pipeline = render.GetTrailPipeline(context, commands.GetActiveTargetFormat());
		if (!pipeline)
		{
			return;
		}

		/**
		 * @struct TrailConstants
		 * @brief 트레일 셰이더에 전달할 중심선과 외형을 정의합니다.
		 */
		struct TrailConstants
		{
			/**
			 * @brief 한 구간에 포함된 중심선 점의 수.
			 */
			U32 pointCount = 0;

			/**
			 * @brief 최신 위치에서 사용할 폭.
			 */
			F32 startWidth = 0.0f;

			/**
			 * @brief 꼬리 끝에서 사용할 폭.
			 */
			F32 endWidth = 0.0f;

			/**
			 * @brief 색상 벡터를 상수 버퍼 레지스터 경계에 맞추는 패딩.
			 */
			F32 padding = 0.0f;

			/**
			 * @brief 최신 위치에서 사용할 색상.
			 */
			DirectX::XMFLOAT4 startColor{};

			/**
			 * @brief 꼬리 끝에서 사용할 색상.
			 */
			DirectX::XMFLOAT4 endColor{};

			/**
			 * @brief 중심선 점의 월드 위치와 수명에 따른 불투명도.
			 */
			std::array<DirectX::XMFLOAT4, POINT_CAPACITY + 1> points{};
		};

		static_assert(sizeof(TrailConstants) == (POINT_CAPACITY + 4) * 16);

		TrailConstants constants;
		constants.startWidth = startWidth;
		constants.endWidth = endWidth;
		constants.startColor = { startColor.GetR(), startColor.GetG(), startColor.GetB(), startColor.GetA() };
		constants.endColor = { endColor.GetR(), endColor.GetG(), endColor.GetB(), endColor.GetA() };

		const auto drawSegment = [&]()
		{
			if (constants.pointCount < 2)
			{
				return;
			}

			constexpr U32 TRAIL_CONSTANT_SLOT = 2;
			const auto    RESULT = commands.SetGraphicsConstants(TRAIL_CONSTANT_SLOT, constants);
			if (!RESULT)
			{
				LOG_ERROR("트레일 정점을 업로드하지 못했습니다: {}", RESULT.error());
				return;
			}

			commands.SetGPUGraphicsPipeline(*pipeline);
			commands.SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
			commands.Draw(constants.pointCount * 2);
		};

		const auto addSample = [&](const TrailPoint& point)
		{
			const F32 STRENGTH = std::clamp(1.0f - (elapsedTime - point.timestamp) / time, 0.0f, 1.0f);
			constants.points[constants.pointCount++] = {
				point.position.GetX(), point.position.GetY(), point.position.GetZ(), STRENGTH
			};
		};

		for (const TrailPoint& point : points)
		{
			if (point.startsSegment)
			{
				drawSegment();
				constants.pointCount = 0;
			}

			addSample(point);
		}

		if (liveHead)
		{
			addSample(*liveHead);
		}

		drawSegment();
	}
}
