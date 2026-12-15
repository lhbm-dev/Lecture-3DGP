/**
 * @file
 * @brief 바이너리 애니메이션 파일에서 변환 클립을 읽어들이는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "AnimationClipImporter.hpp"

#include <array>
#include <cmath>
#include <fstream>
#include <unordered_set>

#include "../Core/BinaryReader.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	std::expected<std::unique_ptr<AnimationClip>, std::string> AnimationClipImporter::Import(
		const std::filesystem::path& path) const
	{
		if (path.extension() != ".tukanim")
		{
			return std::unexpected("애니메이션 로더에는 .tukanim 파일이 필요합니다.");
		}

		std::ifstream file(path, std::ios::binary);
		if (!file)
		{
			return std::unexpected("리소스를 열 수 없습니다: " + path.generic_string());
		}

		BinaryReader reader(file);
		std::string  name;
		F32          duration = 0.0f;
		F32          sampleRate = 0.0f;
		if (!reader.Read(name, duration, sampleRate))
		{
			return std::unexpected("애니메이션 클립 헤더를 읽지 못했습니다.");
		}

		if (duration < 0.0f || sampleRate <= 0.0f)
		{
			return std::unexpected("애니메이션 클립의 시간 정보가 유효하지 않습니다.");
		}

		I32 trackCount = 0;
		if (!reader.ReadCount(trackCount, sizeof(TransformTrack)) || trackCount == 0)
		{
			return std::unexpected("애니메이션 트랙 수가 유효하지 않습니다.");
		}

		std::vector<TransformTrack>          tracks(trackCount);
		std::unordered_set<std::string_view> paths;
		for (TransformTrack& track : tracks)
		{
			if (!reader.Read(track.targetPath))
			{
				return std::unexpected("애니메이션 트랙의 대상 경로를 읽지 못했습니다.");
			}

			if (!paths.insert(track.targetPath).second)
			{
				return std::unexpected("애니메이션 트랙의 대상 경로가 중복되었습니다.");
			}

			I32 keyCount = 0;
			if (!reader.ReadCount(keyCount, sizeof(TransformKey)) || keyCount == 0)
			{
				return std::unexpected("애니메이션 트랙의 키 개수가 유효하지 않습니다.");
			}

			track.keys.resize(keyCount);
			F32 previousTime = 0.0f;
			for (TransformKey& key : track.keys)
			{
				std::array<F32, 3> position{};
				std::array<F32, 4> rotation{};
				std::array<F32, 3> scale{};
				if (!reader.Read(key.time, position, rotation, scale))
				{
					return std::unexpected("애니메이션 키 데이터를 읽지 못했습니다.");
				}

				if (key.time < previousTime || key.time > duration)
				{
					return std::unexpected("애니메이션 키의 시각이 유효하지 않습니다.");
				}

				const Quaternion<F32> orientation(rotation[0], rotation[1], rotation[2], rotation[3]);
				const F32             magnitude = orientation.GetSqrMagnitude();
				if (!std::isfinite(magnitude) || magnitude < 0.000001f)
				{
					return std::unexpected("애니메이션 키의 회전 값이 유효하지 않습니다.");
				}

				key.position.Set(position[0], position[1], position[2]);
				key.rotation = orientation.GetNormalized();
				key.scale.Set(scale[0], scale[1], scale[2]);
				previousTime = key.time;
			}
		}

		if (!reader.IsAtEnd())
		{
			return std::unexpected("애니메이션 파일 끝에 예상치 못한 데이터가 남아 있습니다.");
		}

		return std::make_unique<AnimationClip>(path, std::move(name), duration, sampleRate, std::move(tracks));
	}
}
