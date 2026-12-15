/**
 * @file
 * @brief 장애물의 회전·무작위 이동 및 피격 시 폭발 입자 생성을 정의합니다.
 */

#include "Precompiled.hpp"
#include "RotatingObstacle.hpp"

#include "Framework/Framework.hpp"

#include "Particle.hpp"
#include "Scene_Game.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 지정한 위치에 폭발 입자를 생성합니다.
	 * @param[in,out] newScene 폭발 입자를 배치할 장면
	 * @param[in] position 폭발 입자가 퍼져 나갈 중심 위치
	 * @param[in] color 폭발 입자에 적용할 색상
	 */
	void SpawnExplosionParticles(Scene* newScene, const Vector3D& position, const ColorRGBA& color)
	{
		if (!newScene)
		{
			return;
		}

		Mesh* particleMesh = Mesh::LoadFromFile("./Resources/Meshes/Cube.obj");
		if (!particleMesh)
		{
			return;
		}

		std::mt19937                          randomEngine(std::random_device{}());
		std::uniform_real_distribution<float> directionDistribution(-1.0f, 1.0f);
		std::uniform_real_distribution<float> speedDistribution(8.0f, 16.0f);
		std::uniform_real_distribution<float> lifeDistribution(0.35f, 0.8f);
		std::uniform_real_distribution<float> scaleDistribution(0.06f, 0.16f);

		constexpr int particleCount = 24;
		for (int index = 0; index < particleCount; ++index)
		{
			Object* particleObject = newScene->AddObject();
			if (!particleObject)
			{
				continue;
			}

			particleObject->SetName("Particle_" + std::to_string(index));
			particleObject->SetTag("Particle");

			Transform* particleTransform = particleObject->GetTransform();
			if (!particleTransform)
			{
				continue;
			}

			const float scale = scaleDistribution(randomEngine);
			particleTransform->SetWorldPosition(position);
			particleTransform->SetWorldScale(Vector3D(scale, scale, scale));

			MeshRenderer* meshRenderer = particleObject->AddComponent<MeshRenderer>();
			if (meshRenderer)
			{
				meshRenderer->SetMesh(particleMesh);
				meshRenderer->SetColor(color);
			}

			Vector3D direction(
				directionDistribution(randomEngine),
				directionDistribution(randomEngine),
				directionDistribution(randomEngine));
			if (direction.IsZero())
			{
				direction = Vector3D::GetUp();
			}

			direction.Normalize();

			Particle* particle = particleObject->AddComponent<Particle>();
			if (particle)
			{
				particle->SetVelocity(direction * speedDistribution(randomEngine));
				particle->SetLifetime(lifeDistribution(randomEngine));
			}
		}
	}
}

void RotatingObstacle::OnAttach()
{
	ChooseNextMovementDirection();
}

float RotatingObstacle::GetRotationSpeed() const
{
	return rotationSpeed;
}

void RotatingObstacle::SetRotationSpeed(float newRotationSpeed)
{
	rotationSpeed = newRotationSpeed;
}

float RotatingObstacle::GetCollisionRadius() const
{
	return collisionRadius;
}

void RotatingObstacle::SetCollisionRadius(float newCollisionRadius)
{
	collisionRadius = std::max(newCollisionRadius, 0.0f);
}

float RotatingObstacle::GetMovementSpeed() const
{
	return movementSpeed;
}

void RotatingObstacle::SetMovementSpeed(float newMovementSpeed)
{
	movementSpeed = std::max(newMovementSpeed, 0.0f);
}

void RotatingObstacle::SetDirectionChangeIntervalRange(float minInterval, float maxInterval)
{
	minDirectionChangeInterval = std::max(minInterval, 0.1f);
	maxDirectionChangeInterval = std::max(maxInterval, minDirectionChangeInterval);
}

int RotatingObstacle::GetObstacleSize() const
{
	return obstacleSize;
}

void RotatingObstacle::SetObstacleSize(int newObstacleSize)
{
	obstacleSize = std::clamp(newObstacleSize, 1, 5);
}

void RotatingObstacle::OnUpdate()
{
	Object*    owner = GetOwner();
	Transform* transform = GetTransform();
	if (!owner || !transform)
	{
		return;
	}

	const float      deltaTime = Timer::GetDeltaTime();
	const Quaternion deltaRotation = Quaternion::Euler(0.0f, rotationSpeed * Timer::GetDeltaTime(), 0.0f);
	transform->SetWorldRotation(transform->GetWorldRotation() * deltaRotation);

	remainingDirectionChangeTime -= deltaTime;
	if (remainingDirectionChangeTime <= 0.0f)
	{
		ChooseNextMovementDirection();
	}

	const Vector3D nextPosition = transform->GetWorldPosition() + (movementDirection * movementSpeed * deltaTime);
	transform->SetWorldPosition(nextPosition);

	Scene* scene = owner->GetCurrentScene();
	if (!scene)
	{
		return;
	}

	const Vector3D  obstaclePosition = transform->GetWorldPosition();
	const Collider* obstacleCollider = owner->GetComponent<CollisionSphere>();
	if (!obstacleCollider)
	{
		obstacleCollider = owner->GetComponent<CollisionBox>();
	}

	Object* hitBullet = nullptr;
	for (const std::unique_ptr<Object>& object : scene->GetObjects())
	{
		Object*    target = object.get();
		const bool isActiveTarget = target && target != owner && !target->IsDestroyed() && target->IsActive();
		if (!isActiveTarget)
		{
			continue;
		}

		if (target->GetTag() != "Bullet")
		{
			continue;
		}

		const Collider* bulletCollider = target->GetComponent<CollisionSphere>();
		if (!bulletCollider)
		{
			continue;
		}

		bool isHit = obstacleCollider ? obstacleCollider->Intersects(*bulletCollider) : false;
		if (!isHit)
		{
			const Transform* bulletTransform = target->GetTransform();
			if (bulletTransform)
			{
				const float distance = Vector3D::Distance(obstaclePosition, bulletTransform->GetWorldPosition());
				isHit = (distance <= collisionRadius);
			}
		}

		if (isHit)
		{
			hitBullet = target;
			break;
		}
	}

	if (hitBullet)
	{
		MeshRenderer*     obstacleRenderer = owner->GetComponent<MeshRenderer>();
		const ColorRGBA   explosionColor = obstacleRenderer ? obstacleRenderer->GetColor() : ColorRGBA::GetWhite();
		const std::size_t gainedScore = static_cast<std::size_t>(obstacleSize * 100);

		SpawnExplosionParticles(scene, obstaclePosition, explosionColor);
		Scene_Game::AddPlayerScore(gainedScore);
		hitBullet->Destroy();
		owner->Destroy();
	}
}

void RotatingObstacle::ChooseNextMovementDirection()
{
	std::uniform_real_distribution<float> directionDistribution(-1.0f, 1.0f);
	std::uniform_real_distribution<float> intervalDistribution(minDirectionChangeInterval, maxDirectionChangeInterval);

	Vector3D nextDirection(
		directionDistribution(randomEngine),
		directionDistribution(randomEngine) * 0.35f,
		directionDistribution(randomEngine));

	if (nextDirection.IsZero())
	{
		nextDirection = Vector3D(0.0f, 0.0f, 1.0f);
	}

	nextDirection.Normalize();
	movementDirection = nextDirection;
	remainingDirectionChangeTime = intervalDistribution(randomEngine);
}
