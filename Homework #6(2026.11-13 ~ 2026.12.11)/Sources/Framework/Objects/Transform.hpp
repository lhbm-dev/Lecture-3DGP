#pragma once

#include <string_view>
#include <vector>

#include "../Core/Types.hpp"

#include "../Math/Matrix4x4.hpp"
#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "Entity.hpp"

namespace TUK
{
	/**
	 * @enum ETransformSpace
	 * @brief 이동이나 회전을 적용할 기준 좌표 공간을 정의합니다.
	 */
	enum class ETransformSpace
	{
		/**
		 * @brief 대상 자신의 로컬 축 기준을 의미합니다.
		 */
		LOCAL,

		/**
		 * @brief 월드 좌표 축 기준을 의미합니다.
		 */
		WORLD
	};

	/**
	 * @class Transform
	 * @brief 부모·자식 계층을 따라 로컬 위치, 회전과 크기를 월드 변환으로 합성합니다.
	 */
	class Transform : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 로컬 위치를 반환합니다.
		 * @return 로컬 위치 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetLocalPosition() const noexcept;

		/**
		 * @brief 로컬 위치를 지정합니다.
		 * @param[in] position 부모 기준 로컬 위치
		 */
		void SetLocalPosition(const Vector3D<F32>& position) noexcept;

		/**
		 * @brief 로컬 회전을 반환합니다.
		 * @return 로컬 회전 참조
		 */
		[[nodiscard]] const Quaternion<F32>& GetLocalRotation() const noexcept;

		/**
		 * @brief 로컬 회전을 지정합니다.
		 * @param[in] rotation 부모 기준 로컬 회전
		 */
		void SetLocalRotation(const Quaternion<F32>& rotation) noexcept;

		/**
		 * @brief 로컬 스케일을 반환합니다.
		 * @return 로컬 스케일 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetLocalScale() const noexcept;

		/**
		 * @brief 로컬 스케일을 지정합니다.
		 * @param[in] scale 부모 기준 로컬 스케일
		 */
		void SetLocalScale(const Vector3D<F32>& scale) noexcept;

		/**
		 * @brief 월드 위치를 반환합니다.
		 * @return 월드 위치
		 */
		[[nodiscard]] Vector3D<F32> GetWorldPosition() const noexcept;

		/**
		 * @brief 월드 위치를 지정합니다.
		 * @param[in] position 월드 공간의 위치
		 */
		void SetWorldPosition(const Vector3D<F32>& position) noexcept;

		/**
		 * @brief 월드 회전을 반환합니다.
		 * @return 월드 회전
		 */
		[[nodiscard]] Quaternion<F32> GetWorldRotation() const noexcept;

		/**
		 * @brief 월드 회전을 지정합니다.
		 * @param[in] rotation 월드 공간의 회전
		 */
		void SetWorldRotation(const Quaternion<F32>& rotation) noexcept;

		/**
		 * @brief 월드 스케일을 반환합니다.
		 * @return 월드 스케일
		 */
		[[nodiscard]] Vector3D<F32> GetWorldScale() const noexcept;

		/**
		 * @brief 월드 스케일을 지정합니다.
		 * @param[in] scale 월드 스케일
		 */
		void SetWorldScale(const Vector3D<F32>& scale) noexcept;

		/**
		 * @brief 로컬 행렬을 반환합니다.
		 * @return 로컬 행렬
		 */
		[[nodiscard]] Matrix4x4<F32> GetLocalMatrix() const noexcept;

		/**
		 * @brief 로컬 행렬을 지정합니다.
		 * @param[in] matrix 행렬
		 */
		void SetLocalMatrix(const Matrix4x4<F32>& matrix) noexcept;

		/**
		 * @brief 월드 행렬을 반환합니다.
		 * @return 월드 행렬 참조
		 */
		[[nodiscard]] const Matrix4x4<F32>& GetWorldMatrix() const noexcept;

		/**
		 * @brief 월드 행렬을 지정합니다.
		 * @param[in] matrix 행렬
		 */
		void SetWorldMatrix(const Matrix4x4<F32>& matrix) noexcept;

		/**
		 * @brief 월드 공간에서의 앞쪽(+Z) 단위 방향 벡터를 반환합니다.
		 * @return 월드 앞쪽 방향 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetForward() const noexcept;

		/**
		 * @brief 월드 공간에서의 오른쪽(+X) 단위 방향 벡터를 반환합니다.
		 * @return 월드 오른쪽 방향 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetRight() const noexcept;

		/**
		 * @brief 월드 공간에서의 위쪽(+Y) 단위 방향 벡터를 반환합니다.
		 * @return 월드 위쪽 방향 벡터
		 */
		[[nodiscard]] Vector3D<F32> GetUp() const noexcept;

		/**
		 * @brief 로컬 공간의 점을 월드 공간 좌표로 변환합니다.
		 * @param[in] localPoint 변환할 로컬 좌표
		 * @return 월드 공간 좌표
		 */
		[[nodiscard]] Vector3D<F32> TransformPoint(const Vector3D<F32>& localPoint) const noexcept;

		/**
		 * @brief 월드 공간의 점을 로컬 공간 좌표로 변환합니다.
		 * @param[in] worldPoint 변환할 월드 좌표
		 * @return 로컬 공간 좌표, 역행렬이 없으면 영벡터
		 */
		[[nodiscard]] Vector3D<F32> InverseTransformPoint(const Vector3D<F32>& worldPoint) const noexcept;

		/**
		 * @brief 로컬 공간의 방향 벡터를 월드 공간 방향으로 회전 변환합니다.
		 * @param[in] localDirection 변환할 로컬 방향 벡터
		 * @return 월드 공간 방향 벡터
		 */
		[[nodiscard]] Vector3D<F32> TransformDirection(const Vector3D<F32>& localDirection) const noexcept;

		/**
		 * @brief 월드 공간의 방향 벡터를 로컬 공간 방향으로 회전 변환합니다.
		 * @param[in] worldDirection 변환할 월드 방향 벡터
		 * @return 로컬 공간 방향 벡터
		 */
		[[nodiscard]] Vector3D<F32> InverseTransformDirection(const Vector3D<F32>& worldDirection) const noexcept;

		/**
		 * @brief 지정한 기준 공간에서 위치 이동량을 적용합니다.
		 * @param[in] translation 이동할 변위 벡터
		 * @param relativeTo 이동 기준 공간
		 */
		void Translate(const Vector3D<F32>& translation, ETransformSpace relativeTo = ETransformSpace::LOCAL) noexcept;

		/**
		 * @brief 지정한 기준 공간에서 쿼터니언 회전을 추가로 적용합니다.
		 * @param[in] rotation 추가로 적용할 회전
		 * @param relativeTo 회전 기준 공간
		 */
		void Rotate(const Quaternion<F32>& rotation, ETransformSpace relativeTo = ETransformSpace::LOCAL) noexcept;

		/**
		 * @brief 지정한 기준 공간에서 오일러 각도(도) 회전을 추가로 적용합니다.
		 * @param[in] eulerAngles 각 축의 회전량(도)
		 * @param relativeTo 회전 기준 공간
		 */
		void Rotate(const Vector3D<F32>& eulerAngles, ETransformSpace relativeTo = ETransformSpace::LOCAL) noexcept;

		/**
		 * @brief 월드 좌표의 목표 지점을 향하도록 회전을 설정합니다.
		 * @param[in] worldTarget 바라볼 목표의 월드 좌표
		 * @param[in] worldUp 상향 기준 벡터
		 */
		void LookAt(const Vector3D<F32>& worldTarget, const Vector3D<F32>& worldUp = Vector3D<F32>::GetUp()) noexcept;

		/**
		 * @brief 슬래시 구분 경로로 하위 자식 변환을 찾습니다.
		 * @param path 자식 이름 또는 슬래시로 구분한 상대 경로
		 * @return 찾은 자식 변환 포인터, 없으면 널 포인터
		 */
		[[nodiscard]] Transform* Find(std::string_view path) noexcept;

		/**
		 * @brief 슬래시 구분 경로로 하위 자식 변환을 찾습니다.
		 * @param path 자식 이름 또는 슬래시로 구분한 상대 경로
		 * @return 찾은 자식 변환 포인터, 없으면 널 포인터
		 */
		[[nodiscard]] const Transform* Find(std::string_view path) const noexcept;

		/**
		 * @brief 변환 계층에서 한 단계 위의 부모를 조회합니다.
		 * @return 부모 변환을 가리키는 비소유 포인터
		 * @retval 널 포인터 부모가 없는 경우
		 */
		[[nodiscard]] Transform* GetParent() noexcept;

		/**
		 * @brief 변환 계층에서 한 단계 위의 부모를 조회합니다.
		 * @return 부모 변환을 가리키는 비소유 포인터
		 * @retval 널 포인터 부모가 없는 경우
		 */
		[[nodiscard]] const Transform* GetParent() const noexcept;

		/**
		 * @brief 기존 부모와의 연결을 끊고 새 부모의 자식 목록에 등록합니다. 부모가 `nullptr`이면 루트로 분리합니다.
		 * @param parent 새 부모 변환, 루트로 분리할 때는 널 포인터
		 */
		void SetParent(Transform* parent) noexcept;

		/**
		 * @brief 현재 변환에 연결된 직계 자식을 순회할 수 있도록 제공합니다.
		 * @return 해당 변환의 직계 자식 목록
		 */
		[[nodiscard]] std::span<Transform* const> GetChildren() noexcept;

		/**
		 * @brief 현재 변환에 연결된 직계 자식을 순회할 수 있도록 제공합니다.
		 * @return 해당 변환의 직계 자식 목록
		 */
		[[nodiscard]] std::span<const Transform* const> GetChildren() const noexcept;

		/**
		 * @brief 해당 컴포넌트를 제거할 때 호출됩니다.
		 */
		void OnDestroy(SystemContext&) override;

	private:
		/**
		 * @brief 변환 정보를 바탕으로 캐시된 행렬을 갱신합니다.
		 */
		void UpdateMatrices() noexcept;

		/**
		 * @brief 부모 기준 로컬 위치.
		 */
		Vector3D<F32> localPosition{ 0.0f };

		/**
		 * @brief 부모 기준 로컬 회전.
		 */
		Quaternion<F32> localRotation{ 0.0f };

		/**
		 * @brief 부모 기준 로컬 스케일.
		 */
		Vector3D<F32> localScale{ 1.0f };

		/**
		 * @brief 변환 계층에서 바로 위에 연결된 부모 변환.
		 */
		Transform* parent = nullptr;

		/**
		 * @brief 변환 계층에 연결된 직계 자식 목록.
		 */
		std::vector<Transform*> children{};

		/**
		 * @brief 다음 갱신까지 재사용하는 월드 변환 행렬.
		 */
		Matrix4x4<F32> cachedWorldMatrix{ Matrix4x4<F32>::GetIdentity() };
	};

	template <std::derived_from<Component> TComponent>
	TComponent* Entity::GetComponentInChildren(bool includeInactive) noexcept
	{
		const auto findInSubtree = [includeInactive](auto& self, Entity* current) noexcept -> TComponent*
		{
			if (!current || current->IsDestroyed() || (!includeInactive && !current->IsEnabled()))
			{
				return nullptr;
			}

			if (TComponent* component = current->GetComponent<TComponent>();
				component && (includeInactive || component->IsEnabled()))
			{
				return component;
			}

			for (Transform* child : current->GetTransform()->GetChildren())
			{
				if (TComponent* found = self(self, child->GetOwner()))
				{
					return found;
				}
			}

			return nullptr;
		};

		return findInSubtree(findInSubtree, this);
	}

	template <std::derived_from<Component> TComponent>
	const TComponent* Entity::GetComponentInChildren(bool includeInactive) const noexcept
	{
		const auto findInSubtree = [includeInactive](auto& self, const Entity* current) noexcept -> const TComponent*
		{
			if (!current || current->IsDestroyed() || (!includeInactive && !current->IsEnabled()))
			{
				return nullptr;
			}

			if (const TComponent* component = current->GetComponent<TComponent>();
				component && (includeInactive || component->IsEnabled()))
			{
				return component;
			}

			for (const Transform* child : current->GetTransform()->GetChildren())
			{
				if (const TComponent* found = self(self, child->GetOwner()))
				{
					return found;
				}
			}

			return nullptr;
		};

		return findInSubtree(findInSubtree, this);
	}

	template <std::derived_from<Component> TComponent>
	std::vector<TComponent*> Entity::GetComponentsInChildren(bool includeInactive)
	{
		std::vector<TComponent*> results;
		const auto               collectInSubtree = [includeInactive, &results](auto& self, Entity* current) -> void
		{
			if (!current || current->IsDestroyed() || (!includeInactive && !current->IsEnabled()))
			{
				return;
			}

			if (TComponent* component = current->GetComponent<TComponent>();
				component && (includeInactive || component->IsEnabled()))
			{
				results.push_back(component);
			}

			for (Transform* child : current->GetTransform()->GetChildren())
			{
				self(self, child->GetOwner());
			}
		};

		collectInSubtree(collectInSubtree, this);
		return results;
	}

	template <std::derived_from<Component> TComponent>
	std::vector<const TComponent*> Entity::GetComponentsInChildren(bool includeInactive) const
	{
		std::vector<const TComponent*> results;
		const auto collectInSubtree = [includeInactive, &results](auto& self, const Entity* current) -> void
		{
			if (!current || current->IsDestroyed() || (!includeInactive && !current->IsEnabled()))
			{
				return;
			}

			if (const TComponent* component = current->GetComponent<TComponent>();
				component && (includeInactive || component->IsEnabled()))
			{
				results.push_back(component);
			}

			for (const Transform* child : current->GetTransform()->GetChildren())
			{
				self(self, child->GetOwner());
			}
		};

		collectInSubtree(collectInSubtree, this);
		return results;
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Entity::GetComponentInParent(bool includeInactive) noexcept
	{
		for (Entity* current = this; current;)
		{
			if (!current->IsDestroyed() && (includeInactive || current->IsEnabled()))
			{
				if (TComponent* component = current->GetComponent<TComponent>();
					component && (includeInactive || component->IsEnabled()))
				{
					return component;
				}
			}

			Transform* parentTransform = current->GetTransform()->GetParent();
			current = parentTransform ? parentTransform->GetOwner() : nullptr;
		}

		return nullptr;
	}

	template <std::derived_from<Component> TComponent>
	const TComponent* Entity::GetComponentInParent(bool includeInactive) const noexcept
	{
		for (const Entity* current = this; current;)
		{
			if (!current->IsDestroyed() && (includeInactive || current->IsEnabled()))
			{
				if (const TComponent* component = current->GetComponent<TComponent>();
					component && (includeInactive || component->IsEnabled()))
				{
					return component;
				}
			}

			const Transform* parentTransform = current->GetTransform()->GetParent();
			current = parentTransform ? parentTransform->GetOwner() : nullptr;
		}

		return nullptr;
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Component::GetComponentInChildren(bool includeInactive) noexcept
	{
		return owner->GetComponentInChildren<TComponent>(includeInactive);
	}

	template <std::derived_from<Component> TComponent>
	const TComponent* Component::GetComponentInChildren(bool includeInactive) const noexcept
	{
		return owner->GetComponentInChildren<TComponent>(includeInactive);
	}

	template <std::derived_from<Component> TComponent>
	std::vector<TComponent*> Component::GetComponentsInChildren(bool includeInactive)
	{
		return owner->GetComponentsInChildren<TComponent>(includeInactive);
	}

	template <std::derived_from<Component> TComponent>
	std::vector<const TComponent*> Component::GetComponentsInChildren(bool includeInactive) const
	{
		return owner->GetComponentsInChildren<TComponent>(includeInactive);
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Component::GetComponentInParent(bool includeInactive) noexcept
	{
		return owner->GetComponentInParent<TComponent>(includeInactive);
	}

	template <std::derived_from<Component> TComponent>
	const TComponent* Component::GetComponentInParent(bool includeInactive) const noexcept
	{
		return owner->GetComponentInParent<TComponent>(includeInactive);
	}
}
