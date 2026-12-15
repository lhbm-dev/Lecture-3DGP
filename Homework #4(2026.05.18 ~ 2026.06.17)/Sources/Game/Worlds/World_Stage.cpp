/**
 * @file
 * @brief 과제의 타이틀·메뉴·전투 스테이지 진행과 상호작용 로직을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_Stage.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <format>
#include <iostream>
#include <limits>
#include <numbers>

#include "Framework/Core.hpp"

#include "Framework/Entities.hpp"

#include "Framework/Graphics.hpp"

#include "Framework/Math.hpp"

#include "Framework/Platform.hpp"

#include "Framework/Resources.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 장면의 기준 화면 너비.
	 */
	constexpr F32 VIEW_WIDTH = 1280.0f;

	/**
	 * @brief 장면의 기준 화면 높이.
	 */
	constexpr F32 VIEW_HEIGHT = 960.0f;

	/**
	 * @brief 시작 화면의 직교 투영 높이.
	 */
	constexpr F32 TITLE_VIEW_HEIGHT = 10.0f;

	/**
	 * @brief 시작 화면 제목 메시의 배율.
	 */
	constexpr F32 TITLE_SCALE = 0.52f;

	/**
	 * @brief 시작 화면 이름 메시의 배율.
	 */
	constexpr F32 NAME_SCALE = 0.47f;

	/**
	 * @brief 시작 화면 이름 메시의 세로 위치.
	 */
	constexpr F32 NAME_Y = -0.75f;

	/**
	 * @brief 시작 화면 이름 선택 영역의 절반 너비.
	 */
	constexpr F32 NAME_HIT_HALF_WIDTH = 3.5f;

	/**
	 * @brief 메뉴 항목 글자 메시의 배율.
	 */
	constexpr F32 MENU_SCALE = 0.51f;

	/**
	 * @brief 메뉴 항목의 회전 속도.
	 */
	constexpr F32 MENU_ROTATION_SPEED = 180.0f;

	/**
	 * @brief 시야각 절반의 탄젠트 값.
	 */
	constexpr F32 HALF_FOV_TANGENT = 0.577350269f;

	/**
	 * @brief 선택된 적이 없음을 나타내는 인덱스.
	 */
	constexpr USize NO_ENEMY = static_cast<USize>(-1);

	/**
	 * @brief 지정한 두 키의 입력을 하나의 이동 축 값으로 변환합니다.
	 * @param[in] input 키의 눌림 상태를 조회할 입력 제공자
	 * @param[in] positive 양의 방향으로 이동하는 키
	 * @param[in] negative 음의 방향으로 이동하는 키
	 * @return 양의 키만 누르면 1, 음의 키만 누르면 -1, 둘 다 누르거나 누르지 않으면 0
	 */
	[[nodiscard]] F32 KeyAxis(const InputProvider& input, KeyCode positive, KeyCode negative)
	{
		return static_cast<F32>(input.IsKeyHeld(positive)) - static_cast<F32>(input.IsKeyHeld(negative));
	}

	/**
	 * @brief 마우스의 화면 좌표를 시작 화면의 직교 좌표로 변환합니다.
	 * @param[in] input 마우스 위치를 조회할 입력 제공자
	 * @param[in] width 입력 좌표의 기준 화면 너비
	 * @param[in] height 입력 좌표의 기준 화면 높이
	 * @return 직교 뷰의 중심을 원점으로 하는 마우스 위치
	 */
	[[nodiscard]] Vector2D<F32> GetOrthographicPointer(const InputProvider& input, F32 width, F32 height)
	{
		const auto mouse = input.GetMousePosition();
		return { (static_cast<F32>(mouse.GetX()) / width - 0.5f) * (TITLE_VIEW_HEIGHT * width / height),
				 (0.5f - static_cast<F32>(mouse.GetY()) / height) * TITLE_VIEW_HEIGHT };
	}
}

World_Stage::World_Stage(Stage stage) noexcept
	: stage(stage)
{
}

void World_Stage::OnEnter()
{
	App& app = App::GetInstance();
	assets = app.GetSubsystem<AssetSubsystem>();
	input = app.GetSubsystem<InputSubsystem>();
	if (!assets)
	{
		std::cerr << "Could not find the asset subsystem." << std::endl;
		return;
	}

	Entity& observer = Instantiate("Camera", "MainCamera");
	camera = observer.AddComponent<Transform>();
	Camera*             lens = observer.AddComponent<Camera>();
	const Vector2D<I32> clientSize = input ? input->GetClientSize() : Vector2D<I32>{};
	viewWidth = clientSize.GetX() > 0 ? static_cast<F32>(clientSize.GetX()) : VIEW_WIDTH;
	viewHeight = clientSize.GetY() > 0 ? static_cast<F32>(clientSize.GetY()) : VIEW_HEIGHT;
	lens->SetViewport(CD3DX12_VIEWPORT(0.0f, 0.0f, viewWidth, viewHeight));
	lens->SetScissorRect(CD3DX12_RECT(0, 0, static_cast<LONG>(viewWidth), static_cast<LONG>(viewHeight)));
	if (stage == Stage::TITLE || stage == Stage::MENU)
	{
		lens->SetProjectionType(CameraProjectionType::ORTHOGRAPHIC);
		camera->SetWorldPosition(Point(0.0f, 0.0f, -8.0f));
	}

	switch (stage)
	{
		case Stage::TITLE: EnterTitle(); break;
		case Stage::MENU: EnterMenu(); break;
		default: EnterLevel(); break;
	}

	lastUpdate = std::chrono::steady_clock::now();
}

void World_Stage::EnterTitle()
{
	title = SpawnModel("TitleText", Point(0.0f, 1.05f, 0.0f), Point(TITLE_SCALE, TITLE_SCALE, TITLE_SCALE));
	name = SpawnModel("NameText", Point(0.0f, NAME_Y, 0.0f), Point(NAME_SCALE, NAME_SCALE, NAME_SCALE));
}

void World_Stage::EnterMenu()
{
	const auto addChoice = [this](
							   std::string_view asset,
							   F32              x,
							   F32              y,
							   F32              meshHalfWidth,
							   MenuAction       action,
							   Stage            destination = Stage::MENU)
	{
		Entity* label = SpawnModel(asset, Point(x, y, 0.0f), Point(MENU_SCALE, MENU_SCALE, MENU_SCALE));
		if (!label)
		{
			return;
		}

		const Point halfExtents(
			meshHalfWidth * MENU_SCALE + 0.16f,
			MENU_SCALE * 0.5f + 0.12f,
			MENU_SCALE * 0.09f + 0.06f);
		choices.push_back({ label, halfExtents, action, destination });
	};

	// 반폭은 3번 과제의 원본 메시를 기준으로 하며, 변환 후에도 해당 스케일을 유지합니다.
	addChoice("TutorialText", -2.4f, 2.0f, 3.67f, MenuAction::SELECT, Stage::TUTORIAL);
	addChoice("Level1Text", 2.4f, 2.0f, 2.85f, MenuAction::SELECT, Stage::LEVEL_1);
	addChoice("Level2Text", -2.4f, 0.2f, 2.84f, MenuAction::SELECT, Stage::LEVEL_2);
	addChoice("Level3Text", 2.4f, 0.2f, 2.84f, MenuAction::SELECT, Stage::LEVEL_3);
	addChoice("StartText", -2.4f, -1.6f, 2.27f, MenuAction::START);
	addChoice("EndText", 2.4f, -1.6f, 1.46f, MenuAction::EXIT);
}

void World_Stage::EnterLevel()
{
	const bool tankLevel = IsTankLevel();
	const I32  level = tankLevel ? 2 : (stage == Stage::LEVEL_3 ? 3 : 1);
	(void)SpawnModel(std::format("Terrain{}", level), Point(), Point(1.0f, 1.0f, 1.0f));
	player = SpawnModel(
		tankLevel ? "M26" : "SuperCobra",
		Point(0.0f, GroundAt(0.0f, -55.0f) + (tankLevel ? 0.7f : altitude), -55.0f),
		Point(0.23f, 0.23f, 0.23f));
	if (!player)
	{
		return;
	}

	playerRenderer = player->GetComponent<MeshRenderer>();
	shieldMaterial = assets->LoadAsset<MaterialAsset>("Resources/Materials/ArenaShield.bin");
	const I32 enemyCount = tankLevel ? 12 : (stage == Stage::TUTORIAL ? 3 : 8);
	enemies.reserve(enemyCount);
	for (I32 i = 0; i < enemyCount; ++i)
	{
		const F32   x = (static_cast<F32>(i % 4) - 1.5f) * 23.0f;
		const F32   z = 26.0f + static_cast<F32>(i / 4) * 16.0f;
		const Point position(x, GroundAt(x, z) + 0.7f, z);
		if (Entity* enemy = SpawnModel("M26", position, Point(0.23f, 0.23f, 0.23f)))
		{
			enemies.push_back({ enemy, position, 2.0f + 0.25f * i });
		}
	}

	if (tankLevel)
	{
		obstacles.reserve(64);
		for (I32 row = 0; row < 8; ++row)
		{
			for (I32 col = 0; col < 8; ++col)
			{
				const F32   x = (static_cast<F32>(col) - 3.5f) * 13.0f;
				const F32   z = -45.0f + static_cast<F32>(row) * 8.0f;
				const Point position(x, GroundAt(x, z) + 1.35f, z);
				if (SpawnModel("ArenaObstacle", position, Point(2.7f, 2.7f, 2.7f)))
				{
					obstacles.push_back(position);
				}
			}
		}
	}
	else if (stage == Stage::LEVEL_1)
	{
		(void)SpawnModel("ArenaGoal", Point(0.0f, GroundAt(0.0f, 72.0f) + 6.0f, 72.0f), Point(7.0f, 1.0f, 7.0f));
	}

	UpdateCamera();
}

void World_Stage::OnUpdate()
{
	const auto now = std::chrono::steady_clock::now();
	const F32  seconds = std::clamp(std::chrono::duration<F32>(now - lastUpdate).count(), 0.0f, 0.05f);
	lastUpdate = now;
	time += seconds;
	const InputProvider* provider = input ? input->GetProvider() : nullptr;

	if (stage == Stage::TITLE)
	{
		UpdateTitle(provider, seconds);
	}
	else if (stage == Stage::MENU)
	{
		UpdateMenu(provider, seconds);
	}
	else if (provider)
	{
		UpdateLevel(*provider, seconds);
	}
}

void World_Stage::UpdateTitle(const InputProvider* provider, F32 seconds)
{
	const F32 angle = 22.0f * std::sin(time * 1.3f);
	if (title)
	{
		title->GetComponent<Transform>()->SetLocalRotation(Quaternion<F32>::Euler(0.0f, angle, 0.0f));
	}

	if (name)
	{
		name->GetComponent<Transform>()->SetLocalRotation(Quaternion<F32>::Euler(0.0f, -angle, 0.0f));
	}

	if (explosionTime >= 0.0f)
	{
		UpdateEffects(seconds);
		explosionTime += seconds;
		if (explosionTime >= 0.6f)
		{
			RequestStage(Stage::MENU);
		}

		return;
	}

	if (!provider || !provider->IsMouseButtonPressed(ButtonCode::LEFT))
	{
		return;
	}

	const auto pointer = GetOrthographicPointer(*provider, viewWidth, viewHeight);
	if (name && std::abs(pointer.GetX()) < NAME_HIT_HALF_WIDTH && std::abs(pointer.GetY() - NAME_Y) < 0.44f)
	{
		name->SetEnabled(false);
		SpawnBurst(Point(0.0f, NAME_Y, 0.0f), true);
		explosionTime = 0.0f;
	}
}

void World_Stage::UpdateMenu(const InputProvider* provider, F32 seconds)
{
	if (selectedChoice)
	{
		menuRotation = std::fmod(menuRotation + MENU_ROTATION_SPEED * seconds, 360.0f);
		choices[*selectedChoice].entity->GetComponent<Transform>()->SetLocalRotation(
			Quaternion<F32>::Euler(0.0f, menuRotation, 0.0f));
	}

	if (!provider || !provider->IsMouseButtonPressed(ButtonCode::LEFT))
	{
		return;
	}

	const auto hit = PickMenuChoice(*provider);
	if (!hit)
	{
		return;
	}

	const MenuChoice& choice = choices[*hit];
	switch (choice.action)
	{
		case MenuAction::SELECT:
			if (selectedChoice && selectedChoice != hit)
			{
				choices[*selectedChoice].entity->GetComponent<Transform>()->SetLocalRotation(
					Quaternion<F32>::Euler(0.0f, 0.0f, 0.0f));
			}

			if (selectedChoice != hit)
			{
				selectedChoice = hit;
				menuRotation = 0.0f;
			}
			break;
		case MenuAction::START:
			if (selectedChoice)
			{
				RequestStage(choices[*selectedChoice].destination);
			}
			break;
		case MenuAction::EXIT: RequestExit(); break;
	}
}

std::optional<USize> World_Stage::PickMenuChoice(const InputProvider& provider) const
{
	if (!camera)
	{
		return std::nullopt;
	}

	const auto            pointer = GetOrthographicPointer(provider, viewWidth, viewHeight);
	const Quaternion<F32> rotation = camera->GetWorldRotation();
	const Point           origin = camera->GetWorldPosition() + rotation * Point(pointer.GetX(), pointer.GetY(), 0.0f);
	const Point           forward = rotation * Point::GetForward();
	if (!forward.IsFinite() || forward.IsZero())
	{
		return std::nullopt;
	}

	const Point direction = forward.GetNormalized();
	const auto  rayOrigin = DirectX::XMVectorSet(origin.GetX(), origin.GetY(), origin.GetZ(), 0.0f);
	const auto  rayDirection = DirectX::XMVectorSet(direction.GetX(), direction.GetY(), direction.GetZ(), 0.0f);

	std::optional<USize> nearest;
	F32                  nearestDistance = std::numeric_limits<F32>::max();
	for (USize i = 0; i < choices.size(); ++i)
	{
		const MenuChoice&                  choice = choices[i];
		const Transform&                   transform = *choice.entity->GetComponent<Transform>();
		const Point                        center = transform.GetWorldPosition();
		const Quaternion<F32>              orientation = transform.GetWorldRotation();
		const DirectX::BoundingOrientedBox bounds(
			{ center.GetX(), center.GetY(), center.GetZ() },
			{ choice.halfExtents.GetX(), choice.halfExtents.GetY(), choice.halfExtents.GetZ() },
			{ orientation.GetX(), orientation.GetY(), orientation.GetZ(), orientation.GetW() });
		F32 distance = 0.0f;
		if (bounds.Intersects(rayOrigin, rayDirection, distance) && distance >= 0.0f && distance < nearestDistance)
		{
			nearest = i;
			nearestDistance = distance;
		}
	}

	return nearest;
}

void World_Stage::UpdateLevel(const InputProvider& provider, F32 seconds)
{
	if (provider.IsKeyPressed(KeyCode::ESCAPE))
	{
		RequestStage(Stage::MENU);
		return;
	}

	if (stage == Stage::LEVEL_1 && provider.IsKeyPressed(KeyCode::N))
	{
		RequestStage(Stage::LEVEL_2);
		return;
	}

	if (!player || won)
	{
		return;
	}

	const bool tankLevel = IsTankLevel();
	if (tankLevel && provider.IsKeyPressed(KeyCode::W))
	{
		ShowWin();
		return;
	}

	if (tankLevel && provider.IsKeyPressed(KeyCode::A))
	{
		autoFire = !autoFire;
	}

	if (tankLevel && provider.IsKeyPressed(KeyCode::S))
	{
		shield = !shield;
		UpdateShield();
	}

	if (stage == Stage::LEVEL_3 && provider.IsKeyPressed(KeyCode::V))
	{
		firstPerson = !firstPerson;
		// 플레이어 엔티티는 유지하고 렌더링 컴포넌트만 비활성화합니다.
		if (playerRenderer)
		{
			playerRenderer->SetEnabled(!firstPerson);
		}
	}

	if (provider.IsMouseButtonHeld(ButtonCode::LEFT))
	{
		yaw += static_cast<F32>(provider.GetMousePositionDelta().GetX()) * 0.18f;
	}

	const auto  rotation = Quaternion<F32>::Euler(0.0f, yaw, 0.0f);
	const Point forward = rotation * Point::GetForward();
	const Point right = rotation * Point::GetRight();
	F32         advances = KeyAxis(provider, KeyCode::UP, KeyCode::DOWN);
	F32         strafes = KeyAxis(provider, KeyCode::RIGHT, KeyCode::LEFT);
	if (!tankLevel)
	{
		advances += KeyAxis(provider, KeyCode::W, KeyCode::S);
		strafes += KeyAxis(provider, KeyCode::D, KeyCode::A);
		altitude =
			std::clamp(altitude + KeyAxis(provider, KeyCode::SPACE, KeyCode::CONTROL) * 9.0f * seconds, 3.0f, 20.0f);
	}

	Transform*  car = player->GetComponent<Transform>();
	const Point before = car->GetWorldPosition();
	const Point move =
		Point::ClampMagnitude(forward * advances + right * strafes, 1.0f) * (seconds * (tankLevel ? 13.0f : 19.0f));
	const F32   x = std::clamp(before.GetX() + move.GetX(), -84.0f, 84.0f);
	const F32   z = std::clamp(before.GetZ() + move.GetZ(), -84.0f, 84.0f);
	const Point next(x, GroundAt(x, z) + (tankLevel ? 0.7f : altitude), z);
	if (!tankLevel || !IsGroundBlocked(next))
	{
		car->SetWorldPosition(next);
	}

	car->SetWorldRotation(rotation);
	UpdateCamera();

	const Point origin = car->GetWorldPosition();
	if (stage == Stage::LEVEL_1 && std::abs(origin.GetX()) < 5.0f && std::abs(origin.GetZ() - 72.0f) < 5.0f)
	{
		RequestStage(Stage::LEVEL_2);
		return;
	}

	fireCooldown -= seconds;
	if (tankLevel && provider.IsMouseButtonPressed(ButtonCode::RIGHT))
	{
		selectedEnemy = PickEnemy(provider);
	}

	const bool canAutoFire = tankLevel && autoFire && selectedEnemy < enemies.size() && enemies[selectedEnemy].entity &&
							 fireCooldown <= 0.0f;
	if (canAutoFire)
	{
		const Point muzzle = origin + Point(0.0f, 1.0f, 0.0f);
		Fire(muzzle, enemies[selectedEnemy].position + Point(0.0f, 1.0f, 0.0f) - muzzle, false);
		fireCooldown = 0.5f;
	}

	if (!tankLevel && provider.IsMouseButtonPressed(ButtonCode::LEFT) && fireCooldown <= 0.0f)
	{
		const USize picked = PickEnemy(provider);
		const Point direction = picked < enemies.size() ? enemies[picked].position + Point(0.0f, 1.0f, 0.0f) - origin
														: forward + Point(0.0f, -0.12f, 0.0f);
		Fire(origin + forward * 2.0f, direction, false);
		fireCooldown = 0.2f;
	}

	for (Enemy& enemy : enemies)
	{
		if (!enemy.entity || (origin - enemy.position).GetLengthSquared() >= 55.0f * 55.0f)
		{
			continue;
		}

		enemy.cooldown -= seconds;
		if (enemy.cooldown <= 0.0f)
		{
			const Point muzzle = enemy.position + Point(0.0f, 1.2f, 0.0f);
			Fire(muzzle, origin - muzzle, true);
			enemy.cooldown = 3.5f;
		}
	}

	UpdateProjectiles(seconds);
	UpdateEffects(seconds);

	if (playerHealth <= 0)
	{
		RequestStage(Stage::MENU);
		return;
	}

	const auto isEnemyAlive = [](const Enemy& e)
	{
		return e.entity;
	};
	if (tankLevel && !enemies.empty() && std::ranges::none_of(enemies, isEnemyAlive))
	{
		ShowWin();
	}
}

void World_Stage::UpdateProjectiles(F32 seconds)
{
	for (auto& bullet : projectiles)
	{
		if (!bullet.entity)
		{
			continue;
		}

		Transform*  transform = bullet.entity->GetComponent<Transform>();
		const Point next = transform->GetWorldPosition() + bullet.velocity * seconds;
		transform->SetWorldPosition(next);
		bullet.timeLeft -= seconds;
		if (bullet.targetsPlayer)
		{
			const Point location = player->GetComponent<Transform>()->GetWorldPosition();
			if ((next - location).GetLengthSquared() < 4.0f)
			{
				if (!shield)
				{
					--playerHealth;
				}

				bullet.timeLeft = 0.0f;
			}
		}
		else
		{
			for (USize i = 0; i < enemies.size(); ++i)
			{
				Enemy& enemy = enemies[i];
				if (!enemy.entity)
				{
					continue;
				}

				const F32 sqrDistance = (next - enemy.position - Point(0.0f, 1.0f, 0.0f)).GetLengthSquared();
				if (sqrDistance >= 7.0f)
				{
					continue;
				}

				SpawnBurst(enemy.position + Point(0.0f, 1.0f, 0.0f), false);
				enemy.entity->Destroy();
				enemy.entity = nullptr;

				if (selectedEnemy == i)
				{
					selectedEnemy = NO_ENEMY;
				}

				bullet.timeLeft = 0.0f;
				break;
			}
		}

		const bool shouldDestroyBullet =
			bullet.timeLeft <= 0.0f || next.GetY() < GroundAt(next.GetX(), next.GetZ()) || IsGroundBlocked(next);
		if (shouldDestroyBullet)
		{
			bullet.entity->Destroy();
			bullet.entity = nullptr;
		}
	}

	std::erase_if(
		projectiles,
		[](const MovingObject& item)
		{
			return !item.entity;
		});
}

void World_Stage::UpdateEffects(F32 seconds)
{
	for (auto& bit : effects)
	{
		bit.timeLeft -= seconds;
		if (bit.timeLeft <= 0.0f)
		{
			bit.entity->Destroy();
			bit.entity = nullptr;
			continue;
		}

		Transform* transform = bit.entity->GetComponent<Transform>();
		transform->SetWorldPosition(transform->GetWorldPosition() + bit.velocity * seconds);
		bit.velocity -= Point(0.0f, 5.0f, 0.0f) * seconds;
		if (stage != Stage::TITLE)
		{
			const F32 size = bit.timeLeft * 0.55f;
			transform->SetLocalScale(Point(size, size, size));
		}
	}

	std::erase_if(
		effects,
		[](const MovingObject& item)
		{
			return !item.entity;
		});
}

void World_Stage::UpdateCamera()
{
	const Transform* actor = player->GetComponent<Transform>();
	const Point      position = actor->GetWorldPosition();
	const Point      forward = actor->GetWorldRotation() * Point::GetForward();
	if (firstPerson)
	{
		camera->SetWorldPosition(position + Point(0.0f, 1.2f, 0.0f) + forward * 1.1f);
		camera->SetWorldRotation(actor->GetWorldRotation());
		return;
	}

	const Point eye = position - forward * (IsTankLevel() ? 13.0f : 17.0f) + Point(0.0f, 7.0f, 0.0f);
	camera->SetWorldPosition(eye);
	camera->SetWorldRotation(
		Quaternion<F32>::LookRotation((position + forward * 6.0f - eye).GetNormalized(), Point::GetUp()));
}

void World_Stage::UpdateShield()
{
	if (!playerRenderer)
	{
		return;
	}

	if (shield && shieldMaterial)
	{
		playerRenderer->SetMaterial(*shieldMaterial);
	}
	else
	{
		playerRenderer->ClearMaterial();
	}
}

void World_Stage::SpawnBurst(const Point& position, bool isTitle)
{
	if (isTitle)
	{
		const Quaternion<F32> rotation =
			name ? name->GetComponent<Transform>()->GetWorldRotation() : Quaternion<F32>::Euler(0.0f, 0.0f, 0.0f);
		for (I32 i = 0; i < 8; ++i)
		{
			if (Entity* shard =
					SpawnModel(std::format("NameShard{}", i), position, Point(NAME_SCALE, NAME_SCALE, NAME_SCALE)))
			{
				shard->GetComponent<Transform>()->SetLocalRotation(rotation);
				const Point velocity((i - 3.5f) * 1.4f, 2.7f + static_cast<F32>(i % 3), (i % 2 == 0) ? 2.0f : -2.0f);
				effects.push_back({ shard, velocity, 0.8f, false });
			}
		}

		return;
	}

	for (I32 i = 0; i < 20; ++i)
	{
		const F32   angle = static_cast<F32>(i) / 20.0f * 2.0f * std::numbers::pi_v<F32>;
		const Point velocity(std::cos(angle) * 5.0f, 2.8f + static_cast<F32>(i % 5), std::sin(angle) * 3.0f);
		if (Entity* entity = SpawnModel("ArenaBurst", position, Point(0.45f, 0.45f, 0.45f)))
		{
			effects.push_back({ entity, velocity, 0.6f + static_cast<F32>(i % 4) * 0.1f, false });
		}
	}
}

void World_Stage::ShowWin()
{
	won = true;
	const Point position = camera->GetWorldPosition() + (camera->GetWorldRotation() * Point::GetForward()) * 2.0f;
	if (Entity* text = SpawnModel("WinText", position, Point(1.45f, 0.32f, 0.2f)))
	{
		text->GetComponent<Transform>()->SetWorldRotation(camera->GetWorldRotation());
	}
}

void World_Stage::Fire(const Point& origin, const Point& direction, bool targetsPlayer)
{
	if (direction.GetLengthSquared() < 0.001f)
	{
		return;
	}

	if (Entity* entity = SpawnModel("ArenaBurst", origin, Point(0.33f, 0.33f, 0.52f)))
	{
		projectiles.push_back(
			{ entity, direction.GetNormalized() * (targetsPlayer ? 25.0f : 46.0f), 3.0f, targetsPlayer });
	}
}

void World_Stage::RequestStage(Stage destination)
{
	if (auto* worlds = App::GetInstance().GetSubsystem<WorldSubsystem>())
	{
		worlds->RequestWorld(static_cast<USize>(destination));
	}
}

void World_Stage::RequestExit()
{
	if (auto* worlds = App::GetInstance().GetSubsystem<WorldSubsystem>())
	{
		worlds->RequestExit();
	}
}

Entity* World_Stage::SpawnModel(std::string_view asset, const Point& position, const Point& scale)
{
	const ModelAsset* model = assets->LoadAsset<ModelAsset>(std::format("Resources/Models/{}.bin", asset));
	if (!model)
	{
		std::cerr << "Could not load model: " << asset << std::endl;
		return nullptr;
	}

	Entity&    entity = Instantiate(asset, "Stage");
	Transform* transform = entity.AddComponent<Transform>();
	transform->SetLocalPosition(position);
	transform->SetLocalScale(scale);
	entity.AddComponent<MeshRenderer>()->SetModel(*model);
	return &entity;
}

USize World_Stage::PickEnemy(const InputProvider& provider) const
{
	const auto mouse = provider.GetMousePosition();
	const F32  x =
		(2.0f * static_cast<F32>(mouse.GetX()) / viewWidth - 1.0f) * (viewWidth / viewHeight) * HALF_FOV_TANGENT;
	const F32   y = (1.0f - 2.0f * static_cast<F32>(mouse.GetY()) / viewHeight) * HALF_FOV_TANGENT;
	const Point eye = camera->GetWorldPosition();
	const Point ray = (camera->GetWorldRotation() * Point(x, y, 1.0f)).GetNormalized();
	F32         best = 130.0f;
	USize       selected = NO_ENEMY;
	for (USize i = 0; i < enemies.size(); ++i)
	{
		if (!enemies[i].entity)
		{
			continue;
		}

		const Point offset = enemies[i].position + Point(0.0f, 1.0f, 0.0f) - eye;
		const F32   along = offset.Dot(ray);
		if (along > 0.0f && along < best && (offset - ray * along).GetLengthSquared() < 12.25f)
		{
			best = along;
			selected = i;
		}
	}

	return selected;
}

F32 World_Stage::GroundAt(F32 x, F32 z) const noexcept
{
	const F32 level = IsTankLevel() ? 2.0f : (stage == Stage::LEVEL_3 ? 3.0f : 1.0f);
	return (1.5f + level * 0.4f) * std::sin(x * 0.075f + level) * std::sin(z * 0.068f);
}

bool World_Stage::IsGroundBlocked(const Point& point) const noexcept
{
	return std::ranges::any_of(
		obstacles,
		[&point](const Point& center)
		{
			return std::abs(point.GetX() - center.GetX()) < 2.1f && std::abs(point.GetZ() - center.GetZ()) < 2.1f &&
				   point.GetY() < center.GetY() + 1.7f;
		});
}

bool World_Stage::IsTankLevel() const noexcept
{
	return stage == Stage::LEVEL_2;
}

void World_Stage::OnExit()
{
	choices.clear();
	selectedChoice.reset();
	menuRotation = 0.0f;
	enemies.clear();
	obstacles.clear();
	projectiles.clear();
	effects.clear();

	assets = nullptr;
	input = nullptr;
	camera = nullptr;
	name = nullptr;
	title = nullptr;
	player = nullptr;
	playerRenderer = nullptr;
	shieldMaterial = nullptr;

	selectedEnemy = NO_ENEMY;
	time = 0.0f;
	explosionTime = -1.0f;
	yaw = 0.0f;
	altitude = 7.0f;
	fireCooldown = 0.0f;
	playerHealth = 5;
	autoFire = true;
	shield = false;
	firstPerson = false;
	won = false;
}
