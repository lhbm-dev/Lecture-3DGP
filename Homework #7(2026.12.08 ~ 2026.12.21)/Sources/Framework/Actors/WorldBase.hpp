/**
 * @file
 * @brief 액터·카메라·광원의 관리와 월드 생명주기 및 렌더링 실행 인터페이스를 선언합니다.
 */

#pragma once

#include <concepts>
#include <memory>
#include <ranges>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

#include "../Core/Assert.hpp"
#include "../Core/Delegate.hpp"
#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "Actor.hpp"

/**
 * @def TUK_FRAMEWORK_WORLD
 * @brief 파생 월드 클래스에서 기반 월드의 생성자를 상속하는 매크로를 정의합니다.
 */
#define TUK_FRAMEWORK_WORLD using WorldBase::WorldBase

namespace TUK
{
	class BoundingFrustum;
	class Camera;
	class LightBase;
	class ModelAsset;
	class Transform;
	class SystemContext;
	class WorldSubsystem;

	/**
	 * @class WorldBase
	 * @brief 액터·카메라·광원의 관리와 월드 생명주기 및 렌더링 실행 기능을 제공합니다.
	 */
	class WorldBase
	{
		friend class Actor;

	public:
		WorldBase() noexcept = default;
		virtual ~WorldBase() noexcept = default;

		WorldBase(const WorldBase&) = delete;
		WorldBase& operator=(const WorldBase&) = delete;

		WorldBase(WorldBase&&) = delete;
		WorldBase& operator=(WorldBase&&) = delete;

		/**
		 * @brief 프레임 시작 시점의 사전 갱신을 처리합니다.
		 */
		void EarlyUpdate();

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 */
		void FixedUpdate();

		/**
		 * @brief 일반 갱신 단계의 월드 및 액터 갱신을 실행합니다.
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
		 * @brief 활성 카메라별로 해당 월드의 액터를 렌더링합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Render(SystemContext& context);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void PostRender(SystemContext& context);

		/**
		 * @brief 해당 월드의 진입 처리를 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 진입 초기화를 마친 경우 참
		 */
		[[nodiscard]] bool Enter(SystemContext& context);

		/**
		 * @brief 해당 월드의 퇴장을 시작합니다.
		 * @return 퇴장 단계로 처음 전환했으면 참
		 */
		[[nodiscard]] bool Exit() noexcept;

		/**
		 * @brief 퇴장 콜백을 실행하고 액터를 정리합니다.
		 * @pre 프레임 시작 또는 월드 서브시스템 종료 시점에 호출합니다.
		 */
		void ExitComplete();

		/**
		 * @brief 해당 월드에 등록을 담당하는 서브시스템을 연결합니다.
		 * @param[in] subsystem 해당 월드를 소유하는 서브시스템
		 * @pre 널이 아닌 서브시스템을 지정해야 하며 한 번만 호출할 수 있습니다.
		 */
		void AttachToSubsystem(WorldSubsystem* subsystem) noexcept;

		/**
		 * @brief 해당 월드가 지정한 서브시스템에 등록되어 있는지 확인합니다.
		 * @param[in] subsystem 등록 관계를 확인할 서브시스템
		 * @return 지정한 서브시스템에 등록되어 있으면 참
		 */
		[[nodiscard]] bool IsRegisteredWith(const WorldSubsystem* subsystem) const noexcept;

		/**
		 * @brief 기본 변환의 액터를 생성해 해당 월드에 등록합니다.
		 * @return 생성한 액터를 가리키는 포인터
		 * @pre 월드에 진입한 뒤 호출해야 합니다.
		 */
		Actor* Instantiate();

		/**
		 * @brief 지정한 타입의 액터를 기본 변환으로 생성해 해당 월드에 등록합니다.
		 * @tparam TActor 월드 포인터를 받아 생성할 수 있는 액터 타입
		 * @return 생성한 액터를 가리키는 포인터
		 * @pre 월드에 진입한 뒤 호출해야 합니다.
		 * @note 기본 변환은 액터 생성자가 끝난 뒤 추가됩니다.
		 */
		template <std::derived_from<Actor> TActor>
			requires std::constructible_from<TActor, WorldBase*>
		[[nodiscard]] TActor* Instantiate();

		/**
		 * @brief 모델 계층을 생성하고 루트에 지정한 액터 타입을 사용합니다.
		 * @tparam TActor 월드 포인터를 받아 생성할 수 있는 루트 액터 타입
		 * @param[in] model 생성할 모델 계층의 에셋
		 * @return 모델의 루트 액터를 가리키는 포인터
		 * @retval nullptr 모델이 없거나 모델 데이터 검증에 실패한 경우
		 * @pre 월드에 진입한 뒤 호출해야 합니다.
		 * @note 모델 계층과 렌더러는 액터 생성자가 끝난 뒤 구성됩니다.
		 */
		template <std::derived_from<Actor> TActor>
			requires std::constructible_from<TActor, WorldBase*>
		[[nodiscard]] TActor* Instantiate(const ModelAsset* model);

		/**
		 * @brief 지정한 위치와 회전으로 액터를 생성해 해당 월드에 등록합니다.
		 * @param[in] position 생성할 액터의 초기 위치
		 * @param[in] rotation 생성할 액터의 초기 회전
		 * @return 생성한 액터를 가리키는 포인터
		 */
		Actor* Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 위치로 액터를 생성해 해당 월드에 등록합니다.
		 * @param[in] position 생성할 액터의 초기 위치
		 * @return 생성한 액터를 가리키는 포인터
		 */
		Actor* Instantiate(const Vector3D<F32>& position);

		/**
		 * @brief 지정한 회전으로 액터를 생성해 해당 월드에 등록합니다.
		 * @param[in] rotation 생성할 액터의 초기 회전
		 * @return 생성한 액터를 가리키는 포인터
		 */
		Actor* Instantiate(const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 부모 아래에 액터를 생성해 해당 월드에 등록합니다.
		 * @param[in] parent 변환 계층에서 바로 위에 연결할 부모 변환
		 * @return 생성한 액터를 가리키는 포인터
		 */
		Actor* Instantiate(Transform* parent);

		/**
		 * @brief 지정한 위치·회전 및 부모로 액터를 생성해 해당 월드에 등록합니다.
		 * @param[in] position 생성할 액터의 초기 위치
		 * @param[in] rotation 생성할 액터의 초기 회전
		 * @param[in] parent 변환 계층에서 바로 위에 연결할 부모 변환
		 * @return 생성한 액터를 가리키는 포인터
		 */
		Actor* Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation, Transform* parent);

		/**
		 * @brief 지정한 모델 에셋의 계층을 복제해 액터로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @return 생성한 루트 액터를 가리키는 포인터
		 */
		Actor* Instantiate(const ModelAsset* model);

		/**
		 * @brief 지정한 모델 에셋을 위치와 회전이 적용된 액터로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] position 생성할 루트 액터의 초기 위치
		 * @param[in] rotation 생성할 루트 액터의 초기 회전
		 * @return 생성한 루트 액터를 가리키는 포인터
		 */
		Actor* Instantiate(const ModelAsset* model, const Vector3D<F32>& position, const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 모델 에셋을 지정한 위치의 액터로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] position 생성할 루트 액터의 초기 위치
		 * @return 생성한 루트 액터를 가리키는 포인터
		 */
		Actor* Instantiate(const ModelAsset* model, const Vector3D<F32>& position);

		/**
		 * @brief 지정한 모델 에셋을 지정한 회전의 액터로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] rotation 생성할 루트 액터의 초기 회전
		 * @return 생성한 루트 액터를 가리키는 포인터
		 */
		Actor* Instantiate(const ModelAsset* model, const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 모델 에셋을 지정한 부모 아래의 액터로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] parent 변환 계층에서 바로 위에 연결할 부모 변환
		 * @return 생성한 루트 액터를 가리키는 포인터
		 */
		Actor* Instantiate(const ModelAsset* model, Transform* parent);

		/**
		 * @brief 지정한 모델 에셋을 위치·회전 및 부모가 적용된 액터로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] position 생성할 루트 액터의 초기 위치
		 * @param[in] rotation 생성할 루트 액터의 초기 회전
		 * @param[in] parent 변환 계층에서 바로 위에 연결할 부모 변환
		 * @return 생성한 루트 액터를 가리키는 포인터
		 */
		Actor* Instantiate(
			const ModelAsset*      model,
			const Vector3D<F32>&   position,
			const Quaternion<F32>& rotation,
			Transform*             parent);

		/**
		 * @brief 지정한 액터에 제거 요청을 표시합니다.
		 * @param[in] actor 제거할 액터
		 */
		void Destroy(Actor* actor) noexcept;

		/**
		 * @brief 해당 월드의 렌더링에 참여할 카메라를 등록합니다.
		 * @param[in] camera 활성 목록에 등록할 카메라
		 */
		void AddCamera(Camera* camera);

		/**
		 * @brief 해당 월드의 활성 카메라 목록에서 지정한 카메라를 해제합니다.
		 * @param[in] camera 활성 목록에서 제거할 카메라
		 */
		void RemoveCamera(const Camera* camera);

		/**
		 * @brief 해당 월드의 조명에 참여할 광원을 등록합니다.
		 * @param[in] light 활성 목록에 등록할 광원
		 */
		void AddLight(LightBase* light);

		/**
		 * @brief 해당 월드의 활성 목록에서 지정한 광원을 해제합니다.
		 * @param[in] light 활성 목록에서 제거할 광원
		 */
		void RemoveLight(const LightBase* light);

		/**
		 * @brief 월드 전환 후에도 유지할 지속 액터를 분리해 반환합니다.
		 * @return 월드 전환 뒤에도 유지하기 위해 분리한 액터 목록
		 */
		[[nodiscard]] std::vector<std::unique_ptr<Actor>> ExtractPersistentActors();

		/**
		 * @brief 지정한 액터 목록을 해당 월드에 편입합니다.
		 * @param[in] adopted 기존 월드에서 넘겨받아 편입할 액터 목록
		 */
		void AdoptActors(std::vector<std::unique_ptr<Actor>>&& adopted);

		/**
		 * @brief 해당 월드에서 액터를 사용할 수 있는지 확인합니다.
		 * @return 진입 초기화가 시작된 뒤 퇴장 정리가 시작되기 전까지 참
		 */
		[[nodiscard]] bool IsEntered() const noexcept;

		/**
		 * @brief 해당 월드에서 제거되지 않은 액터 중 이름이 일치하는 첫 액터를 찾습니다.
		 * @param[in] name 찾을 액터의 이름
		 * @return 해당 월드가 소유하는 액터의 비소유 포인터
		 * @retval nullptr 일치하는 액터가 없는 경우
		 */
		[[nodiscard]] Actor* FindActorByName(std::string_view name) noexcept;

		/**
		 * @brief 해당 월드에서 제거되지 않은 액터 중 이름이 일치하는 첫 액터를 찾습니다.
		 * @param[in] name 찾을 액터의 이름
		 * @return 해당 월드가 소유하는 액터의 읽기 전용 포인터
		 * @retval nullptr 일치하는 액터가 없는 경우
		 */
		[[nodiscard]] const Actor* FindActorByName(std::string_view name) const noexcept;

		/**
		 * @brief 지정한 이름과 일치하는 모든 액터를 해당 월드에서 찾습니다.
		 * @param[in] name 찾을 액터의 이름
		 * @return 지정한 이름과 일치하는 월드 내 액터 목록
		 */
		[[nodiscard]] std::vector<Actor*> FindActorsByName(std::string_view name);

		/**
		 * @brief 지정한 이름과 일치하는 모든 액터를 해당 월드에서 찾습니다.
		 * @param[in] name 찾을 액터의 이름
		 * @return 지정한 이름과 일치하는 월드 내 액터 목록
		 */
		[[nodiscard]] std::vector<const Actor*> FindActorsByName(std::string_view name) const;

		/**
		 * @brief 지정한 태그로 해당 월드에서 삭제되지 않은 첫 액터를 찾습니다.
		 * @param[in] tag 액터를 찾을 때 비교할 태그
		 * @return 태그가 일치하는 첫 번째 액터
		 * @retval nullptr 태그가 일치하는 유효한 액터가 없는 경우
		 */
		[[nodiscard]] Actor* FindActorByTag(std::string_view tag) noexcept;

		/**
		 * @brief 지정한 태그로 해당 월드에서 삭제되지 않은 첫 액터를 찾습니다.
		 * @param[in] tag 액터를 찾을 때 비교할 태그
		 * @return 태그가 일치하는 첫 번째 액터
		 * @retval nullptr 태그가 일치하는 유효한 액터가 없는 경우
		 */
		[[nodiscard]] const Actor* FindActorByTag(std::string_view tag) const noexcept;

		/**
		 * @brief 지정한 태그가 붙은 모든 액터를 해당 월드에서 찾습니다.
		 * @param[in] tag 액터를 찾을 때 비교할 태그
		 * @return 지정한 태그가 붙은 월드 내 액터 목록
		 */
		[[nodiscard]] std::vector<Actor*> FindActorsByTag(std::string_view tag);

		/**
		 * @brief 지정한 태그가 붙은 모든 액터를 해당 월드에서 찾습니다.
		 * @param[in] tag 액터를 찾을 때 비교할 태그
		 * @return 지정한 태그가 붙은 월드 내 액터 목록
		 */
		[[nodiscard]] std::vector<const Actor*> FindActorsByTag(std::string_view tag) const;

		/**
		 * @brief 해당 월드가 소유하는 액터들을 순회할 수 있는 범위를 반환합니다.
		 * @return 등록된 액터 포인터의 순회 범위
		 */
		[[nodiscard]] auto GetActors() noexcept;

		/**
		 * @brief 해당 월드가 소유하는 액터들을 순회할 수 있는 읽기 전용 범위를 반환합니다.
		 * @return 등록된 읽기 전용 액터 포인터의 순회 범위
		 */
		[[nodiscard]] auto GetActors() const noexcept;

		/**
		 * @brief 해당 월드를 그릴 때 사용할 카메라 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 카메라 목록
		 */
		[[nodiscard]] std::span<Camera* const> GetCameras() noexcept;

		/**
		 * @brief 해당 월드를 그릴 때 사용할 카메라 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 카메라 목록
		 */
		[[nodiscard]] std::span<const Camera* const> GetCameras() const noexcept;

		/**
		 * @brief 액터를 그리는 데 사용 중인 카메라의 프러스텀을 조회합니다.
		 * @return 현재 렌더 콜백 동안 유효한 프러스텀, 해당 단계 밖에서는 널 값
		 */
		[[nodiscard]] const BoundingFrustum* GetRenderFrustum() const noexcept;

		/**
		 * @brief 액터를 그리는 데 사용 중인 활성 카메라를 조회합니다.
		 * @return 현재 렌더 콜백 동안 유효한 카메라, 해당 단계 밖에서는 널 값
		 */
		[[nodiscard]] const Camera* GetRenderCamera() const noexcept;

		/**
		 * @brief 해당 월드에 등록된 광원 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 광원 목록
		 */
		[[nodiscard]] std::span<LightBase* const> GetLights() noexcept;

		/**
		 * @brief 해당 월드에 등록된 광원 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 광원 목록
		 */
		[[nodiscard]] std::span<const LightBase* const> GetLights() const noexcept;

	protected:
		/**
		 * @brief 해당 월드가 등록된 서브시스템을 반환합니다.
		 * @return 등록된 서브시스템, 등록 전이면 널 값
		 */
		[[nodiscard]] WorldSubsystem* GetWorldSubsystem() noexcept;

		/**
		 * @brief 시스템 실행 컨텍스트를 반환합니다.
		 * @return 시스템 실행 컨텍스트 참조
		 */
		[[nodiscard]] SystemContext& GetSystemContext() const noexcept;

		/**
		 * @brief 해당 월드에 들어갈 때 호출됩니다.
		 */
		virtual void OnEnter(SystemContext&);

		/**
		 * @brief 해당 월드를 벗어날 때 호출됩니다.
		 */
		virtual void OnExit(SystemContext&);

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 */
		virtual void OnFixedUpdate(SystemContext&);

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate(SystemContext&);

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 */
		virtual void OnLateUpdate(SystemContext&);

		/**
		 * @brief 각 카메라의 장면을 그린 뒤 화면 후처리 전에 투명 월드 효과를 그릴 때 호출됩니다.
		 * @param[in,out] context 현재 렌더링의 시스템 컨텍스트
		 */
		virtual void OnRenderTransparent(SystemContext&);

		/**
		 * @brief 각 카메라의 장면을 그린 뒤 현재 렌더 타깃에 월드 효과를 합성할 때 호출됩니다.
		 * @param[in,out] context 현재 렌더링의 시스템 컨텍스트
		 */
		virtual void OnRenderOverlay(SystemContext&);

	private:
		/**
		 * @enum WorldBase::State
		 * @brief 월드의 진입과 퇴장 단계를 정의합니다.
		 */
		enum class State : U8
		{
			/**
			 * @brief 월드가 진입을 기다리는 상태를 의미합니다.
			 */
			IDLE,

			/**
			 * @brief 진입 콜백을 실행 중인 상태를 의미합니다.
			 */
			ENTER,

			/**
			 * @brief 진입이 완료되어 월드를 갱신하고 렌더링할 수 있는 상태를 의미합니다.
			 */
			ENTER_COMPLETE,

			/**
			 * @brief 퇴장 시작을 알렸으며 정리를 기다리는 상태를 의미합니다.
			 */
			EXIT,

			/**
			 * @brief 퇴장 자원을 정리하고 완료 이벤트 발행을 기다리는 상태를 의미합니다.
			 */
			EXIT_COMPLETE
		};

		/**
		 * @brief 월드 생명주기 멤버 함수 포인터 타입을 정의합니다.
		 */
		using WorldCallback = void (WorldBase::*)(SystemContext&);

		/**
		 * @brief 액터 생명주기 멤버 함수 포인터 타입을 정의합니다.
		 */
		using ActorCallback = void (Actor::*)();

		/**
		 * @brief 렌더링 단계 호출용 콜백 타입을 정의합니다.
		 */
		using RenderCallback = void (Actor::*)(SystemContext&);

		/**
		 * @brief 진입 초기화를 마친 해당 월드를 진입 완료 상태로 전환합니다.
		 */
		void EnterComplete();

		/**
		 * @brief 해당 월드가 액터를 소유하도록 등록하고 기본 변환을 추가합니다.
		 * @param[in] actor 소유권을 이전할 액터
		 */
		void RegisterActor(std::unique_ptr<Actor> actor);

		/**
		 * @brief 지정한 루트 생성 방식으로 모델의 변환 및 렌더러 계층을 생성합니다.
		 * @param[in] model 복제할 모델 에셋
		 * @param[in] parent 루트 노드를 연결할 부모 변환
		 * @param[in] spawnRoot 월드에 루트 액터를 생성해 반환하는 콜백
		 * @return 생성한 루트 액터를 가리키는 포인터
		 * @retval nullptr 모델 데이터 검증에 실패한 경우
		 */
		Actor* InstantiateModel(const ModelAsset& model, Transform* parent, const Func<Actor*>& spawnRoot);

		/**
		 * @brief 해당 월드의 각 액터에 지정한 작업을 적용합니다.
		 * @tparam TCallback 액터별로 호출할 콜백 타입
		 * @param[in] callback 각 액터에 실행할 콜백
		 */
		template <class TCallback>
		void ForEachActor(TCallback callback);

		/**
		 * @brief 월드와 모든 활성 액터의 갱신 콜백을 순서대로 실행합니다.
		 * @param[in] worldCallback 해당 월드에 호출할 갱신 멤버 함수
		 * @param[in] actorCallback 각 활성 액터에 호출할 갱신 멤버 함수
		 */
		void UpdateActors(WorldCallback worldCallback, ActorCallback actorCallback);

		/**
		 * @brief 모든 활성 액터에 지정한 렌더링 단계 콜백을 실행합니다.
		 * @param[in] callback 각 활성 액터에 호출할 렌더링 멤버 함수
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void RenderActors(RenderCallback callback, SystemContext& context);

		/**
		 * @brief 제거가 요청된 액터를 해당 월드에서 정리합니다.
		 */
		void DestroyActors();

		/**
		 * @brief 해당 월드의 모든 액터를 종료하고 비웁니다.
		 */
		void ClearActors();

		/**
		 * @brief 해당 월드가 참조하는 시스템 실행 컨텍스트.
		 */
		SystemContext* context = nullptr;

		/**
		 * @brief 해당 월드를 소유하는 서브시스템.
		 */
		WorldSubsystem* worldSubsystem = nullptr;

		/**
		 * @brief 해당 월드의 현재 생명주기 상태.
		 */
		State state = State::IDLE;

		/**
		 * @brief 해당 월드가 소유하는 액터 목록.
		 */
		std::vector<std::unique_ptr<Actor>> actors{};

		/**
		 * @brief 해당 월드의 활성 광원 목록.
		 */
		std::vector<LightBase*> activeLights;

		/**
		 * @brief 해당 월드의 활성 카메라 목록.
		 */
		std::vector<Camera*> activeCameras{};

		/**
		 * @brief 현재 액터 렌더 단계에서 사용하는 카메라 프러스텀.
		 */
		const BoundingFrustum* renderFrustum = nullptr;

		/**
		 * @brief 현재 액터 렌더 단계에서 사용하는 활성 카메라.
		 */
		const Camera* renderCamera = nullptr;
	};

	inline WorldSubsystem* WorldBase::GetWorldSubsystem() noexcept
	{
		return worldSubsystem;
	}

	inline bool WorldBase::IsEntered() const noexcept
	{
		return state == State::ENTER || state == State::ENTER_COMPLETE || state == State::EXIT;
	}

	template <std::derived_from<Actor> TActor>
		requires std::constructible_from<TActor, WorldBase*>
	TActor* WorldBase::Instantiate()
	{
		ASSERT_FMT(IsEntered(), "진입하지 않은 월드에는 액터를 추가할 수 없습니다.");

		auto    actor = std::make_unique<TActor>(this);
		TActor* result = actor.get();
		RegisterActor(std::move(actor));

		return result;
	}

	template <std::derived_from<Actor> TActor>
		requires std::constructible_from<TActor, WorldBase*>
	TActor* WorldBase::Instantiate(const ModelAsset* model)
	{
		if (!model)
		{
			return nullptr;
		}

		const Func<Actor*> spawnRoot = [this]()
		{
			return Instantiate<TActor>();
		};

		return dynamic_cast<TActor*>(InstantiateModel(*model, nullptr, spawnRoot));
	}

	inline auto WorldBase::GetActors() noexcept
	{
		return actors | std::views::transform(
							 [](const std::unique_ptr<Actor>& actorPtr) -> Actor*
							 {
								 return actorPtr.get();
							 });
	}

	inline auto WorldBase::GetActors() const noexcept
	{
		return actors | std::views::transform(
							 [](const std::unique_ptr<Actor>& actorPtr) -> const Actor*
							 {
								 return actorPtr.get();
							 });
	}

	inline std::span<Camera* const> WorldBase::GetCameras() noexcept
	{
		return activeCameras;
	}

	inline std::span<const Camera* const> WorldBase::GetCameras() const noexcept
	{
		return activeCameras;
	}

	inline std::span<LightBase* const> WorldBase::GetLights() noexcept
	{
		return activeLights;
	}

	inline std::span<const LightBase* const> WorldBase::GetLights() const noexcept
	{
		return activeLights;
	}

	inline void WorldBase::OnEnter(SystemContext&)
	{
	}

	inline void WorldBase::OnExit(SystemContext&)
	{
	}

	inline void WorldBase::OnFixedUpdate(SystemContext&)
	{
	}

	inline void WorldBase::OnUpdate(SystemContext&)
	{
	}

	inline void WorldBase::OnLateUpdate(SystemContext&)
	{
	}

	inline void WorldBase::OnRenderTransparent(SystemContext&)
	{
	}

	inline void WorldBase::OnRenderOverlay(SystemContext&)
	{
	}
}
