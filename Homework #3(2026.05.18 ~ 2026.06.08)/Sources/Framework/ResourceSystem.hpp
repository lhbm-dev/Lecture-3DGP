#pragma once

#include <cassert>
#include <filesystem>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

#include "Logger.hpp"
#include "Resource.hpp"
#include "Singleton.hpp"

namespace TUK
{
	/**
	 * @class ResourceSystem
	 * @brief 경로로 리소스를 로드하고 재사용할 수 있도록 관리합니다.
	 */
	class ResourceSystem final : public Singleton<ResourceSystem>
	{
	public:
		ResourceSystem() = default;
		~ResourceSystem() override = default;

		/**
		 * @brief 리소스 디렉터리의 자원을 미리 불러옵니다.
		 */
		void Initialize();

		/**
		 * @brief 로드한 리소스의 해제 절차를 호출하고 리소스 목록을 비웁니다.
		 */
		void Release();

		/**
		 * @brief 리소스를 반환합니다.
		 * @tparam TResource 리소스에 사용할 타입
		 * @param newPath 경로
		 * @return 리소스 포인터
		 * @retval 널 포인터 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		template <class TResource>
		[[nodiscard]] TResource* GetResource(std::wstring_view newPath);

		/**
		 * @brief 리소스를 언로드합니다.
		 * @param[in] newPath 경로
		 */
		void UnloadResource(const std::filesystem::path& newPath);

	private:
		/**
		 * @brief 리소스를 로드합니다.
		 * @tparam TResource 리소스에 사용할 타입
		 * @tparam Args 호출에 전달할 인자의 타입 목록
		 * @param[in] newPath 경로
		 * @param args 호출 대상에 전달할 인자 목록
		 * @return 처리 결과가 가리키는 대상의 포인터
		 * @retval 널 포인터 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		template <class TResource, class... Args>
		TResource* LoadResource(const std::filesystem::path& newPath, Args&&... args);

		/**
		 * @brief 입력 키 값을 표준 키 코드로 변환합니다.
		 * @param newPath 경로
		 * @return 리소스 조회에 사용할 정규화된 경로
		 */
		[[nodiscard]] static std::wstring NormalizeKey(std::wstring_view newPath);

	private:
		/**
		 * @brief 이 객체가 소유하는 `resources`.
		 */
		std::unordered_map<std::wstring, std::unique_ptr<Resource>> resources;
	};

	template <class TResource>
	inline TResource* ResourceSystem::GetResource(std::wstring_view newPath)
	{
		const std::filesystem::path queryPath{ std::wstring(newPath) };
		const std::wstring          key{ NormalizeKey(queryPath.lexically_normal().wstring()) };
		if (std::unordered_map<std::wstring, std::unique_ptr<Resource>>::iterator it{ resources.find(key) };
			it != resources.end())
		{
			return static_cast<TResource*>(it->second.get());
		}

		std::error_code             ec;
		const std::filesystem::path absolute{ std::filesystem::absolute(queryPath, ec).lexically_normal() };
		if (!ec)
		{
			const std::wstring absoluteKey{ NormalizeKey(absolute.wstring()) };
			if (std::unordered_map<std::wstring, std::unique_ptr<Resource>>::iterator it{ resources.find(absoluteKey) };
				it != resources.end())
			{
				return static_cast<TResource*>(it->second.get());
			}

			const std::filesystem::path relative{
				std::filesystem::relative(absolute, std::filesystem::current_path(), ec).lexically_normal()
			};
			if (!ec)
			{
				const std::wstring relativeKey{ NormalizeKey(relative.wstring()) };
				if (std::unordered_map<std::wstring, std::unique_ptr<Resource>>::iterator it{
						resources.find(relativeKey) };
					it != resources.end())
				{
					return static_cast<TResource*>(it->second.get());
				}
			}
		}

		Logger::Trace(L"GetResource miss: {}", std::wstring(newPath));
		assert(false && "Required resource missing!");
		return nullptr;
	}

	template <class TResource, class... Args>
	inline TResource* ResourceSystem::LoadResource(const std::filesystem::path& newPath, Args&&... args)
	{
		const std::filesystem::path normalizedPath{ newPath.lexically_normal() };
		const std::wstring          key{ NormalizeKey(normalizedPath.wstring()) };
		if (std::unordered_map<std::wstring, std::unique_ptr<Resource>>::iterator it{ resources.find(key) };
			it != resources.end())
		{
			return static_cast<TResource*>(it->second.get());
		}

		std::unique_ptr<TResource> resource{ std::make_unique<TResource>(std::forward<Args>(args)...) };
		resource->SetPath(normalizedPath.wstring());
		resource->SetName(newPath.filename().wstring());

		if (resource->Load())
		{
			TResource* const ptr{ resource.get() };
			resources[key] = std::move(resource);
			Logger::Trace(L"Loaded: {}", normalizedPath.wstring());
			return ptr;
		}

		Logger::Warning(L"Load failed: {}", normalizedPath.wstring());
		return nullptr;
	}
}
