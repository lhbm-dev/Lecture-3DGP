/**
 * @file
 * @brief 월드 안에서 컴포넌트 소유, 계층 탐색 및 생명주기 갱신 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "ComponentBase.hpp"

namespace TUK
{
	class Transform;
	class WorldBase;

	/**
	 * @class Actor
	 * @brief 월드 안에서 컴포넌트 소유, 계층 탐색 및 생명주기 갱신 기능을 제공합니다.
	 */
	class Actor
	{
		friend class WorldBase;
		friend class ComponentBase;

	public:
		Actor() noexcept = delete;
		explicit Actor(WorldBase* world) noexcept;
		explicit Actor(WorldBase* world, std::string_view name) noexcept;
		explicit Actor(WorldBase* world, std::string_view name, std::string_view tag) noexcept;
		virtual ~Actor() noexcept;

		Actor(const Actor&) = delete;
		Actor& operator=(const Actor&) = delete;

		Actor(Actor&&) noexcept = default;
		Actor& operator=(Actor&&) noexcept = default;

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 */
		void FixedUpdate();

		/**
		 * @brief 부착된 활성 컴포넌트의 일반 갱신을 실행합니다.
		 */
		void Update();

		/**
		 * @brief 일반 갱신 뒤에 필요한 후속 처리를 수행합니다.
		 */
		void LateUpdate();

		/**
		 * @brief 렌더링에 앞서 필요한 상태를 준비합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void PreRender(SystemContext& context);

		/**
		 * @brief 부착된 활성 컴포넌트의 렌더링을 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Render(SystemContext& context);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void PostRender(SystemContext& context);
#ifdef _DEBUG
		/**
		 * @brief 디버깅에 사용하는 기즈모의 렌더링 명령을 기록합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void DrawGizmos(SystemContext& context);
#endif

		/**
		 * @brief 해당 액터의 이름을 반환합니다.
		 * @return 해당 액터에 설정된 이름
		 */
		[[nodiscard]] const std::string& GetName() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 액터의 이름을 설정합니다.
		 * @param[in] value 해당 액터에 붙일 새 이름
		 */
		void SetName(std::string_view value) noexcept;

		/**
		 * @brief 해당 액터의 분류 태그를 반환합니다.
		 * @return 해당 액터에 설정된 태그
		 */
		[[nodiscard]] const std::string& GetTag() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 액터의 태그를 설정합니다.
		 * @param[in] value 해당 액터에 붙일 새 태그
		 */
		void SetTag(std::string_view value) noexcept;

		/**
		 * @brief 해당 액터의 태그가 지정한 문자열과 일치하는지 확인합니다.
		 * @param[in] value 현재 태그와 비교할 문자열
		 * @return 현재 태그와 지정한 문자열의 일치 여부
		 */
		[[nodiscard]] bool CompareTag(std::string_view value) const noexcept;

		/**
		 * @brief 해당 액터의 물리 레이어 번호를 반환합니다.
		 * @return 물리 레이어 번호(0~31)
		 */
		[[nodiscard]] U8 GetLayer() const noexcept;

		/**
		 * @brief 지정한 번호로 해당 액터의 물리 레이어를 설정합니다.
		 * @param[in] value 새로 설정할 물리 레이어 번호(0~31)
		 */
		void SetLayer(U8 value) noexcept;

		/**
		 * @brief 현재 객체가 소속된 월드를 조회합니다.
		 * @return 해당 액터가 소속된 월드
		 */
		[[nodiscard]] const WorldBase* GetWorld() const noexcept;

		/**
		 * @brief 현재 객체가 소속된 월드를 조회합니다.
		 * @return 해당 액터가 소속된 월드
		 */
		[[nodiscard]] WorldBase* GetWorld() noexcept;

		/**
		 * @brief 해당 액터의 변환 컴포넌트를 반환합니다.
		 * @return 해당 액터의 Transform 포인터
		 */
		[[nodiscard]] const Transform* GetTransform() const noexcept;

		/**
		 * @brief 해당 액터의 변환 컴포넌트를 반환합니다.
		 * @return 해당 액터의 Transform 포인터
		 */
		[[nodiscard]] Transform* GetTransform() noexcept;

		/**
		 * @brief 해당 액터의 활성화 상태를 확인합니다.
		 * @return 해당 액터의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 액터의 활성 상태를 설정합니다.
		 * @param[in] value 활성화하려면 참, 비활성화하려면 거짓
		 */
		void SetEnabled(bool value) noexcept;

		/**
		 * @brief 월드 전환 시 해당 액터를 유지하는지 확인합니다.
		 * @return 월드를 바꾼 뒤 해당 액터를 유지하는지 여부
		 */
		[[nodiscard]] bool ShouldDontDestoryOnLoad() const noexcept;

		/**
		 * @brief 월드 전환 시 해당 액터와 자식 계층을 유지할지 설정합니다.
		 * @param[in] value 월드 전환 후에도 유지할지 여부
		 */
		void SetDontDestroyOnLoad(bool value) noexcept;

		/**
		 * @brief 해당 액터에 제거가 요청되었는지 확인합니다.
		 * @return 해당 액터의 파괴 요청 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief 해당 액터와 자식 계층 전체에 제거 요청을 표시합니다.
		 */
		void Destroy() noexcept;

		/**
		 * @brief 지정한 타입의 컴포넌트를 해당 액터에 부착하고 초기화 콜백을 즉시 실행합니다.
		 * @tparam TComponent 생성할 컴포넌트 타입
		 * @return 해당 액터가 소유하는 컴포넌트의 비소유 포인터
		 */
		template <std::derived_from<ComponentBase> TComponent>
		TComponent* AddComponent();

		/**
		 * @brief 요청한 타입으로 등록되어 있고 제거되지 않은 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @return 해당 액터가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] TComponent* GetComponent() noexcept;

		/**
		 * @brief 요청한 타입으로 등록되어 있고 제거되지 않은 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @return 해당 액터가 소유하는 컴포넌트를 가리키는 읽기 전용 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] const TComponent* GetComponent() const noexcept;

		/**
		 * @brief 지정한 타입의 컴포넌트를 조회해 출력 포인터에 저장합니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[out] outComponent 찾은 컴포넌트 포인터, 없으면 널 값
		 * @return 컴포넌트를 찾았는지 여부
		 */
		template <std::derived_from<ComponentBase> TComponent>
		bool TryGetComponent(TComponent*& outComponent) noexcept;

		/**
		 * @brief 지정한 타입의 컴포넌트를 조회해 출력 포인터에 저장합니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[out] outComponent 찾은 컴포넌트 포인터, 없으면 널 값
		 * @return 컴포넌트를 찾았는지 여부
		 */
		template <std::derived_from<ComponentBase> TComponent>
		bool TryGetComponent(const TComponent*& outComponent) const noexcept;

		/**
		 * @brief 자신과 자식 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터, 없으면 널 값
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] TComponent* GetComponentInChildren(bool includeInactive = false) noexcept;

		/**
		 * @brief 자신과 자식 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터, 없으면 널 값
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] const TComponent* GetComponentInChildren(bool includeInactive = false) const noexcept;

		/**
		 * @brief 자신과 자식 계층에서 지정한 타입의 모든 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터 목록
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] std::vector<TComponent*> GetComponentsInChildren(bool includeInactive = false);

		/**
		 * @brief 자신과 자식 계층에서 지정한 타입의 모든 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터 목록
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] std::vector<const TComponent*> GetComponentsInChildren(bool includeInactive = false) const;

		/**
		 * @brief 자신과 부모 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터, 없으면 널 값
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] TComponent* GetComponentInParent(bool includeInactive = false) noexcept;

		/**
		 * @brief 자신과 부모 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 액터와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터, 없으면 널 값
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] const TComponent* GetComponentInParent(bool includeInactive = false) const noexcept;

		/**
		 * @brief 해당 액터에 지정한 타입의 컴포넌트가 부착되어 있는지 확인합니다.
		 * @tparam TComponent 보유 여부를 확인할 컴포넌트 타입
		 * @return 지정한 타입의 컴포넌트 보유 여부
		 */
		template <std::derived_from<ComponentBase> TComponent>
		[[nodiscard]] bool HasComponent() const noexcept;

		/**
		 * @brief 해당 액터에서 지정한 타입의 컴포넌트에 제거를 요청합니다.
		 * @tparam TComponent 제거할 컴포넌트 타입
		 * @return 지정한 컴포넌트의 제거 요청 처리 여부
		 */
		template <std::derived_from<ComponentBase> TComponent>
		bool RemoveComponent() noexcept;

		/**
		 * @brief 부착된 컴포넌트를 순회할 수 있도록 제공합니다.
		 * @return 부착된 컴포넌트를 순회할 수 있는 범위
		 */
		[[nodiscard]] auto GetComponents() noexcept;

		/**
		 * @brief 부착된 컴포넌트를 순회할 수 있도록 제공합니다.
		 * @return 부착된 컴포넌트를 순회할 수 있는 범위
		 */
		[[nodiscard]] auto GetComponents() const noexcept;

	protected:
		/**
		 * @brief 활성 상태에서 첫 갱신을 시작하기 직전에 한 번 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @note 기본 변환과 모델 계층이 구성된 뒤, 부착된 컴포넌트의 첫 갱신 전에 호출됩니다.
		 */
		virtual void OnStart(SystemContext& context);

		/**
		 * @brief 활성 상태에서 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void OnFixedUpdate(SystemContext& context);

		/**
		 * @brief 활성 상태에서 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void OnUpdate(SystemContext& context);

		/**
		 * @brief 활성 상태에서 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void OnLateUpdate(SystemContext& context);

		/**
		 * @brief 월드에서 제거된 뒤 자신과 부착된 컴포넌트가 해제되기 직전에 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @note 시작 또는 활성 여부와 관계없이 호출됩니다.
		 */
		virtual void OnDestroy(SystemContext& context);

	private:
		/**
		 * @brief 자신의 갱신 단계에 호출할 멤버 함수 포인터 타입을 정의합니다.
		 */
		using ActorCallback = void (Actor::*)(SystemContext&);

		/**
		 * @brief 컴포넌트 생명주기 멤버 함수 포인터 타입을 정의합니다.
		 */
		using ComponentCallback = void (ComponentBase::*)(SystemContext&);

		/**
		 * @brief 이름을 지정하지 않은 액터의 기본 이름.
		 */
		static constexpr std::string_view DEFAULT_NAME = "New Actor";

		/**
		 * @brief 태그를 지정하지 않은 액터의 기본 태그.
		 */
		static constexpr std::string_view DEFAULT_TAG = "Untagged";

		/**
		 * @brief 소속 월드의 시스템 실행 컨텍스트를 반환합니다.
		 * @return 해당 액터가 속한 월드의 실행 컨텍스트
		 */
		[[nodiscard]] SystemContext& GetSystemContext() const noexcept;

		/**
		 * @brief 자신과 부착된 활성 컴포넌트의 갱신 콜백을 순서대로 실행합니다.
		 * @param[in] actorCallback 해당 갱신 단계에서 자신에게 호출할 멤버 함수
		 * @param[in] componentCallback 해당 갱신 단계에서 각 컴포넌트에 호출할 멤버 함수
		 */
		void RunUpdatePhase(ActorCallback actorCallback, ComponentCallback componentCallback);

		/**
		 * @brief 부착된 활성 컴포넌트들에 지정한 렌더링 콜백을 실행합니다.
		 * @param[in] callback 렌더링 단계에서 각 컴포넌트에 호출할 멤버 함수
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void RenderComponents(ComponentCallback callback, SystemContext& context);

		/**
		 * @brief 제거가 요청된 컴포넌트를 정리합니다.
		 */
		void DestroyComponents();

		/**
		 * @brief 부착된 모든 컴포넌트를 종료하고 제거합니다.
		 */
		void DestroyAllComponents();

		/**
		 * @brief 해당 액터의 이름.
		 */
		std::string name{ DEFAULT_NAME };

		/**
		 * @brief 해당 액터를 분류하거나 검색할 때 사용하는 태그 문자열.
		 */
		std::string tag{ DEFAULT_TAG };

		/**
		 * @brief 물리 충돌 및 공간 질의 필터링에 사용하는 레이어 번호(0~31).
		 */
		U8 layer = 0;

		/**
		 * @brief 해당 액터가 소유하는 컴포넌트 목록.
		 */
		std::vector<std::unique_ptr<ComponentBase>> components;

		/**
		 * @brief 타입별로 부착된 컴포넌트를 빠르게 조회하는 색인.
		 */
		std::unordered_map<std::type_index, ComponentBase*> componentsByType;

		/**
		 * @brief 해당 액터가 소속된 월드.
		 */
		WorldBase* world = nullptr;

		/**
		 * @brief 해당 액터에 기본 부착된 변환 컴포넌트.
		 */
		Transform* transform = nullptr;

		/**
		 * @brief 해당 액터의 활성화 여부.
		 */
		bool isEnabled = true;

		/**
		 * @brief 첫 갱신의 시작 콜백 처리 여부.
		 */
		bool isStarted = false;

		/**
		 * @brief 월드 전환 시 해당 액터의 유지 여부.
		 */
		bool dontDestroyOnLoad = false;

		/**
		 * @brief 해당 액터에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed = false;
	};

	inline Actor::Actor(WorldBase* world) noexcept
		: world(world)
	{
		ASSERT_FMT(this->world, "액터의 월드가 nullptr입니다.");
	}

	inline Actor::Actor(WorldBase* world, std::string_view name) noexcept
		: name(name)
		, world(world)
	{
		ASSERT_FMT(this->world, "액터의 월드가 nullptr입니다.");
	}

	inline Actor::Actor(WorldBase* world, std::string_view name, std::string_view tag) noexcept
		: name(name)
		, tag(tag)
		, world(world)
	{
		ASSERT_FMT(this->world, "액터의 월드가 nullptr입니다.");
	}

	inline const std::string& Actor::GetName() const noexcept
	{
		return name;
	}

	inline void Actor::SetName(std::string_view value) noexcept
	{
		name = value;
	}

	inline const std::string& Actor::GetTag() const noexcept
	{
		return tag;
	}

	inline void Actor::SetTag(std::string_view value) noexcept
	{
		tag = value;
	}

	inline bool Actor::CompareTag(std::string_view value) const noexcept
	{
		return std::string_view(tag) == value;
	}

	inline U8 Actor::GetLayer() const noexcept
	{
		return layer;
	}

	inline void Actor::SetLayer(U8 value) noexcept
	{
		ASSERT_FMT(value < 32, "물리 레이어 번호는 0 이상 31 이하이어야 합니다.");

		layer = value;
	}

	inline const WorldBase* Actor::GetWorld() const noexcept
	{
		ASSERT_FMT(world, "액터의 월드가 nullptr입니다.");

		return world;
	}

	inline WorldBase* Actor::GetWorld() noexcept
	{
		ASSERT_FMT(world, "액터의 월드가 nullptr입니다.");

		return world;
	}

	inline const Transform* Actor::GetTransform() const noexcept
	{
		ASSERT_FMT(transform, "액터의 Transform이 nullptr입니다.");

		return transform;
	}

	inline Transform* Actor::GetTransform() noexcept
	{
		ASSERT_FMT(transform, "액터의 Transform이 nullptr입니다.");

		return transform;
	}

	inline bool Actor::IsEnabled() const noexcept
	{
		return isEnabled;
	}

	inline void Actor::SetEnabled(bool value) noexcept
	{
		isEnabled = value;
	}

	inline bool Actor::ShouldDontDestoryOnLoad() const noexcept
	{
		return dontDestroyOnLoad;
	}

	inline void Actor::SetDontDestroyOnLoad(bool value) noexcept
	{
		dontDestroyOnLoad = value;
	}

	inline bool Actor::IsDestroyed() const noexcept
	{
		return isDestroyed;
	}

	template <std::derived_from<ComponentBase> TComponent>
	TComponent* Actor::AddComponent()
	{
		ASSERT_FMT(!isDestroyed, "파괴된 액터에 컴포넌트를 추가할 수 없습니다.");

		const std::type_index typeIndex(typeid(TComponent));
		if constexpr (std::same_as<TComponent, Transform>)
		{
			if (TComponent* existing = GetComponent<TComponent>())
			{
				return existing;
			}
		}

		auto        component = std::make_unique<TComponent>(this);
		TComponent* componentPtr = component.get();

		components.push_back(std::move(component));
		componentsByType[typeIndex] = componentPtr;
		if constexpr (std::same_as<TComponent, Transform>)
		{
			transform = componentPtr;
		}

		ComponentBase& addedComponent = *componentPtr;
		addedComponent.OnAwake(GetSystemContext());
		if (addedComponent.IsEnabled() && !addedComponent.IsDestroyed())
		{
			addedComponent.OnEnable(GetSystemContext());
		}

		return componentPtr;
	}

	template <std::derived_from<ComponentBase> TComponent>
	TComponent* Actor::GetComponent() noexcept
	{
		const auto result = componentsByType.find(std::type_index(typeid(TComponent)));
		if (result != componentsByType.end() && !result->second->IsDestroyed())
		{
			return static_cast<TComponent*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<ComponentBase> TComponent>
	const TComponent* Actor::GetComponent() const noexcept
	{
		const auto result = componentsByType.find(std::type_index(typeid(TComponent)));
		if (result != componentsByType.end() && !result->second->IsDestroyed())
		{
			return static_cast<const TComponent*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<ComponentBase> TComponent>
	bool Actor::TryGetComponent(TComponent*& outComponent) noexcept
	{
		outComponent = GetComponent<TComponent>();
		return outComponent != nullptr;
	}

	template <std::derived_from<ComponentBase> TComponent>
	bool Actor::TryGetComponent(const TComponent*& outComponent) const noexcept
	{
		outComponent = GetComponent<TComponent>();
		return outComponent != nullptr;
	}

	template <std::derived_from<ComponentBase> TComponent>
	bool Actor::HasComponent() const noexcept
	{
		return GetComponent<TComponent>() != nullptr;
	}

	template <std::derived_from<ComponentBase> TComponent>
	bool Actor::RemoveComponent() noexcept
	{
		if constexpr (std::same_as<TComponent, Transform>)
		{
			return false;
		}

		TComponent* component = GetComponent<TComponent>();
		if (!component)
		{
			return false;
		}

		component->Destroy();
		return true;
	}

	inline auto Actor::GetComponents() noexcept
	{
		return components | std::views::transform(
								[](const std::unique_ptr<ComponentBase>& componentPtr) -> ComponentBase*
								{
									return componentPtr.get();
								});
	}

	inline auto Actor::GetComponents() const noexcept
	{
		return components | std::views::transform(
								[](const std::unique_ptr<ComponentBase>& componentPtr) -> const ComponentBase*
								{
									return componentPtr.get();
								});
	}

	template <std::derived_from<ComponentBase> TComponent>
	TComponent* ComponentBase::AddComponent()
	{
		return GetOwner()->AddComponent<TComponent>();
	}

	template <std::derived_from<ComponentBase> TComponent>
	TComponent* ComponentBase::GetComponent() noexcept
	{
		return GetOwner()->GetComponent<TComponent>();
	}

	template <std::derived_from<ComponentBase> TComponent>
	const TComponent* ComponentBase::GetComponent() const noexcept
	{
		return GetOwner()->GetComponent<TComponent>();
	}

	template <std::derived_from<ComponentBase> TComponent>
	bool ComponentBase::TryGetComponent(TComponent*& outComponent) noexcept
	{
		return GetOwner()->TryGetComponent<TComponent>(outComponent);
	}

	template <std::derived_from<ComponentBase> TComponent>
	bool ComponentBase::TryGetComponent(const TComponent*& outComponent) const noexcept
	{
		return GetOwner()->TryGetComponent<TComponent>(outComponent);
	}

	template <std::derived_from<ComponentBase> TComponent>
	bool ComponentBase::HasComponent() const noexcept
	{
		return GetOwner()->HasComponent<TComponent>();
	}
}
