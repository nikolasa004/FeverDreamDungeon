#include "Game.h"

Game::Game(int width, int height) : m_width(width), m_height(height), m_rnd(std::random_device{}()), m_tileLibrary()
{
	generateRoom(Tile());
	setPlayer();
	setEnemies();
}

int Game::getRndInt(int min, int max)
{
	std::uniform_int_distribution<int> dist(min, max);
	return dist(m_rnd);
}

void Game::getDoorPosition(int& x, int& y)
{
	int side = getRndInt(1, 4);
	switch (side)
	{
	case 1:
		x = 0;
		y = getRndInt(1, m_height - 2);
		break;
	case 2:
		x = getRndInt(1, m_width - 2);
		y = m_height - 1;
		break;
	case 3:
		x = m_width - 1;
		y = getRndInt(1, m_height - 2);
		break;
	case 4:
		x = getRndInt(1, m_width - 2);
		y = 0;
		break;
	default:
		break;
	}
}

void Game::generateRoom(Tile exitDoor)
{
	m_collectedKey = false;
	m_impacts.clear();
	m_bullets.clear();

	int x, y;
	if (exitDoor.getX() == 0 && exitDoor.getY() == 0)
	{
		getDoorPosition(x, y);
		exitDoor = Tile(x, y, TileType::Door);
	}


	int numDoors = getRndInt(1, 5);

	std::vector<Tile> possibleDoors;

	// Svi moguci polozaji vrata na ivicama sobe
	auto addPossibleDoor = [&](int doorX, int doorY)
		{
			int distance = std::abs(doorX - exitDoor.getX()) +
				std::abs(doorY - exitDoor.getY());

			// Ne dozvoljavamo ista ili susedna vrata
			if (distance > 1)
			{
				possibleDoors.emplace_back(doorX, doorY, TileType::Door);
			}
		};

	for (int i = 1; i < m_width - 1; ++i)
	{
		addPossibleDoor(i, 0);
		addPossibleDoor(i, m_height - 1);
	}

	for (int i = 1; i < m_height - 1; ++i)
	{
		addPossibleDoor(0, i);
		addPossibleDoor(m_width - 1, i);
	}

	std::shuffle(possibleDoors.begin(), possibleDoors.end(), m_rnd);
	std::vector<Tile> exitDoors;
	for (Tile& candidate : possibleDoors)
	{
		bool tooClose = false;

		for (Tile& door : exitDoors)
		{
			int distance = std::abs(candidate.getX() - door.getX()) + std::abs(candidate.getY() - door.getY());

			if (distance <= 1)
			{
				tooClose = true;
				break;
			}
		}

		if (tooClose)
			continue;

		exitDoors.push_back(candidate);

		if (exitDoors.size() == static_cast<size_t>(numDoors))
			break;
	}

	m_exitDoors.clear();
	for (Tile& exitDoor : exitDoors)
	{
		float rotation;
		if (exitDoor.getX() == 0)
		{
			rotation = std::atan2(1, 0);
		}
		else if (exitDoor.getX() == m_width - 1)
		{
			rotation = std::atan2(-1, 0);
		}
		else if (exitDoor.getY() == 0)
		{
			rotation = std::atan2(0, 1);
		}
		else
		{
			rotation = std::atan2(0, -1);
		}
		m_exitDoors.push_back(ExitDoor(exitDoor.getX(), exitDoor.getY(), rotation));
	}

	m_currentRoom = Room(m_width, m_height, exitDoor, exitDoors);

	if (exitDoor.getX() == 0)
	{
		x = getRndInt(m_width / 2, m_width - 2);
		y = getRndInt(1, m_height - 2);
	}
	else if (exitDoor.getX() == m_width-1)
	{
		x = getRndInt(1, m_width / 2);
		y = getRndInt(1, m_height - 2);
	}
	else if (exitDoor.getY() == 0)
	{
		x = getRndInt(1, m_width - 2);
		y = getRndInt(m_height / 2, m_height - 2);
	}
	else
	{
		x = getRndInt(1, m_width - 2);
		y = getRndInt(1, m_height / 2);
	}
	m_key = Key(x, y);

	generateTextures();
}

void Game::generateTextures()
{
	int palette = getRndInt(1, 10);
	std::string paletteKey;
	switch (palette)
	{
	case 1:
		paletteKey = "grey";
		break;
	case 2:
		paletteKey = "beige";
		break;
	case 3:
		paletteKey = "brown";
		break;
	case 4:
		paletteKey = "black";
		break;
	case 5:
		paletteKey = "iron";
		break;
	case 6:
		paletteKey = "copper";
		break;
	case 7:
		paletteKey = "gold";
		break;
	case 8:
		paletteKey = "green";
		break;
	case 9:
		paletteKey = "cyan";
		break;
	case 10:
		paletteKey = "blue";
		break;
	default:
		break;
	}
	m_currentPalette = paletteKey;

	m_floorTexture = Image(m_width * 32, m_height * 32);
	
	int floorType = getRndInt(1, 2);
	std::string floorTypeKey = "floor" + std::to_string(floorType);
	std::string floorKeyTypeKey = "dot" + std::to_string(floorType);

	Image& floorSource = m_tileLibrary[paletteKey][floorTypeKey];
	Image& floorKeySource = m_tileLibrary[paletteKey][floorKeyTypeKey];

	for (size_t i = 0; i < m_height; ++i)
	{
		for (size_t j = 0; j < m_width; ++j)
		{
			m_tileLibrary.blit(floorSource, m_floorTexture, j * 32, i * 32);
		}
	}
	m_tileLibrary.blit(floorKeySource, m_floorTexture, m_key.getX() * 32, m_key.getY() * 32);

	m_doorTexture = m_tileLibrary[paletteKey]["grid"];

	m_wallTextures = std::vector<Image>();
	Image& spikeSource = m_tileLibrary[paletteKey]["spike"];
	Image& topSource = m_tileLibrary[paletteKey]["top"];
	int width, height;
	for (Wall& wall : m_currentRoom.getWalls())
	{
		Image wallTexture;
		if (wall.getWallType() == WallType::Vertical)
		{
			width = 1;
			height = wall.getEndTile().getY() - wall.getStartTile().getY() + 1;

			wallTexture = Image(width * 32, height * 32);

			for (size_t i = 0; i < height; ++i)
			{
				if (i == 0)
				{
					if (wall.getStartTile().getY() != 0)
					{
						m_tileLibrary.blit(spikeSource, wallTexture, 0, i * 32);
						continue;
					}
				}
				if (i == height-1)
				{
					if (wall.getEndTile().getY() != m_height-1)
					{
						m_tileLibrary.blit(spikeSource, wallTexture, 0, i * 32);
						continue;
					}
				}
				m_tileLibrary.blit(topSource, wallTexture, 0, i * 32);
			}
		}
		else
		{
			width = wall.getEndTile().getX() - wall.getStartTile().getX() + 1;
			height = 1;

			wallTexture = Image(width * 32, height * 32);

			for (size_t i = 0; i < width; ++i)
			{
				if (i == 0)
				{
					if (wall.getStartTile().getX() != 0)
					{
						m_tileLibrary.blit(spikeSource, wallTexture, i * 32, 0);
						continue;
					}
				}
				if (i == width - 1)
				{
					if (wall.getEndTile().getX() != m_width - 1)
					{
						m_tileLibrary.blit(spikeSource, wallTexture, i * 32, 0);
						continue;
					}
				}
				m_tileLibrary.blit(topSource, wallTexture, i * 32, 0);
			}
		}

		m_wallTextures.push_back(wallTexture);
	}
}

void Game::setPlayer()
{
	Tile enterDoor = m_currentRoom.getEntranceDoor();
	int attack = 10;
	int health = 100;
	if (m_level != 0)
	{
		health = m_player.getHealth();
	}
	float size = 0.6f;
	float speed = 4.0f;
	float rotation = 0.0f;
	if (enterDoor.getX() == 0)
	{
		rotation = std::atan2(0, 1);
		m_player = Player(1.5f, enterDoor.getY() + 0.5f, attack, health, size, speed, rotation);
	}
	else if (enterDoor.getX() == m_width - 1)
	{
		rotation = std::atan2(0, -1);
		m_player = Player(m_width - 1.5f, enterDoor.getY() + 0.5f, attack, health, size, speed, rotation);
	}
	else if (enterDoor.getY() == 0)
	{
		rotation = std::atan2(-1, 0);
		m_player = Player(enterDoor.getX() + 0.5f, 1.5f, attack, health, size, speed, rotation);
	}
	else
	{
		rotation = std::atan2(1, 0);
		m_player = Player(enterDoor.getX() + 0.5f, m_height - 1.5f, attack, health, size, speed, rotation);
	}
}

void Game::setEnemies()
{
	int attack = 20;
	int health = 80;
	float size = 0.6f;
	float speed = 0.5f;
	float rotation = 0.0f;

	m_enemies.clear();
	int x, y;
	int rndNum = getRndInt(0, std::floor(m_level / 2));
	for (size_t i = 0; i < rndNum; ++i)
	{
		if (m_currentRoom.getEntranceDoor().getX() == 0)
		{
			x = getRndInt(m_width / 2, m_width - 2);
			y = getRndInt(1, m_height - 2);
		}
		else if (m_currentRoom.getEntranceDoor().getX() == m_width - 1)
		{
			x = getRndInt(1, m_width / 2);
			y = getRndInt(1, m_height - 2);
		}
		else if (m_currentRoom.getEntranceDoor().getY() == 0)
		{
			x = getRndInt(1, m_width - 2);
			y = getRndInt(m_height / 2, m_height - 2);
		}
		else
		{
			x = getRndInt(1, m_width - 2);
			y = getRndInt(1, m_height / 2);
		}
		m_enemies.push_back(Enemy(x, y, attack, health, size, speed, rotation));
	}
}

void Game::PrintRoom()
{
	m_currentRoom.PrintRoom();
}

bool Game::PlayerCollision(float& newX, float& newY)
{
	bool exited = false;
	if (newX - m_player.getSize() / 2 < 0)
	{
		generateRoom(Tile(m_width-1, std::floor(m_player.getY()), TileType::Door));
		exited = true;
	}
	else if (newY - m_player.getSize() / 2 < 0)
	{
		generateRoom(Tile(std::floor(m_player.getX()), m_height-1, TileType::Door));
		exited = true;
	}
	else if (newX + m_player.getSize() / 2 >m_width)
	{
		generateRoom(Tile(0, std::floor(m_player.getY()), TileType::Door));
		exited = true;
	}
	else if (newY + m_player.getSize() / 2 >m_height)
	{
		generateRoom(Tile(std::floor(m_player.getX()), 0, TileType::Door));
		exited = true;
	}
	if (exited)
	{
		setPlayer();
		setEnemies();
		m_level += 1;
		return true;
	}

	if (newX - m_player.getX() != 0)
	{
		float x;
		if (newX - m_player.getX() < 0)
		{
			x = std::floor(newX - m_player.getSize() / 2);
		}
		else
		{
			x = std::floor(newX + m_player.getSize() / 2);
		}

		if (m_collectedKey)
		{
			if (m_currentRoom[m_player.getY()][x].getType() == TileType::Wall || (std::floor(m_player.getY()) == m_currentRoom.getEntranceDoor().getY() && x == m_currentRoom.getEntranceDoor().getX()))
			{
				newX = m_player.getX();
			}
		}
		else
		{
			if (m_currentRoom[m_player.getY()][x].getType() == TileType::Wall || m_currentRoom[m_player.getY()][x].getType() == TileType::Door)
			{
				newX = m_player.getX();
			}
		}
	}

	if (newY - m_player.getY() != 0)
	{
		float y;
		if (newY - m_player.getY() < 0)
		{
			y = std::floor(newY - m_player.getSize() / 2);
		}
		else
		{
			y = std::floor(newY + m_player.getSize() / 2);
		}

		if (m_collectedKey)
		{
			if (m_currentRoom[y][m_player.getX()].getType() == TileType::Wall || (y == m_currentRoom.getEntranceDoor().getY() && std::floor(m_player.getX()) == m_currentRoom.getEntranceDoor().getX()))
			{
				newY = m_player.getY();
			}
		}
		else
		{
			if (m_currentRoom[y][m_player.getX()].getType() == TileType::Wall || m_currentRoom[y][m_player.getX()].getType() == TileType::Door)
			{
				newY = m_player.getY();
			}
		}
	}

	return false;
}

const Image& Game::getPlayerFrame(AnimationState state, int frame) const
{
	std::string animationName;
	switch (state)
	{
	case AnimationState::Idle:
		animationName = "idle";
		break;
	case AnimationState::Walk:
		animationName = "walk";
		break;
	case AnimationState::Run:
		animationName = "run";
		break;
	case AnimationState::Grab:
		animationName = "grab";
		break;
	case AnimationState::Attack:
		animationName = "shoot";
		break;
	default:
		break;
	}

	std::string fileName = animationName + std::to_string(frame + 1);

	return m_tileLibrary.getTile(animationName, fileName);
}

const Image& Game::getEnemyFrame(AnimationState state, int frame) const
{
	std::string animationName;
	switch (state)
	{
	case AnimationState::Idle:
		animationName = "enemyIdle";
		break;
	case AnimationState::Walk:
		animationName = "enemyWalk";
		break;
	case AnimationState::Run:
		animationName = "enemyRun";
		break;
	case AnimationState::Grab:
		animationName = "enemyAttackAlt";
		break;
	case AnimationState::Attack:
		animationName = "enemyAttack";
		break;
	case AnimationState::Death:
		animationName = "enemyDeath";
		break;
	default:
		break;
	}

	std::string fileName = animationName + std::to_string(frame + 1);

	return m_tileLibrary.getTile(animationName, fileName);
}

const Image& Game::getEnemyFrame3D(AnimationState state, int frame) const
{
	std::string folder;
	std::string fileName;

	switch (state)
	{
	case AnimationState::Idle:
	case AnimationState::Walk:
		folder = "enemyRun3D";
		fileName = "enemyRun1";
		break;

	case AnimationState::Run:
		folder = "enemyRun3D";
		fileName = "enemyRun" + std::to_string(frame + 1);
		break;

	case AnimationState::Grab:
		folder = "enemyAttackAlt3D";
		fileName = "enemyAttackAlt" + std::to_string(frame + 1);
		break;

	case AnimationState::Attack:
		folder = "enemyAttack3D";
		fileName = "enemyAttack" + std::to_string(frame + 1);
		break;

	case AnimationState::Death:
		folder = "enemyDeath3D";
		fileName = "enemyDeath" + std::to_string(frame + 1);
		break;

	default:
		folder = "enemyRun3D";
		fileName = "enemyRun1";
		break;
	}

	return m_tileLibrary.getTile(folder, fileName);
}

const Image& Game::getKeyFrame(int frame) const
{
	return m_tileLibrary.getTile("key", "key" + std::to_string(frame + 1));
}

const Image& Game::getExitDoorFrame(AnimationState state, int frame) const
{
	switch (state)
	{
	case AnimationState::Idle:
		return m_tileLibrary.getTile(m_currentPalette, "grid5");
	case AnimationState::Run:
		return m_tileLibrary.getTile(m_currentPalette, "grid");
	case AnimationState::Grab:
		return m_tileLibrary.getTile(m_currentPalette, "grid" + std::to_string(frame + 1));
	default:
		break;
	}
}

bool Game::CollectKey()
{
	float radius = m_player.getSize();
	float dx = m_player.getX() - (m_key.getX() + 0.5f);
	float dy = m_player.getY() - (m_key.getY() + 0.5f);
	
	if (dx * dx + dy * dy <= radius * radius)
	{
		m_collectedKey = true;

		return true;
	}

	return false;
}

void Game::UpdateEnemies(float deltaTime, bool is3D)
{
	if (deltaTime <= 0.0f)
		return;

	const float dt = std::min(deltaTime, 0.05f);

	const float walkSpeed = 0.8f;
	const float runSpeed = 3.5f;
	const float attackSpeed = 0.65f;

	const float runDistance = 6.0f;
	const float attackDistance = 1.45f;
	const float stopDistance = 1.05f;
	const float hitDistance = 1.75f;

	const float separationRadius = 1.7f;
	const float separationStrength = 0.75f;

	auto rotateEnemy = [&](Enemy& enemy, float directionX, float directionY)
	{
		if (directionX * directionX + directionY * directionY < 0.0001f)
		{
			return;
		}

		float desired = std::atan2(-directionY, directionX) - std::atan2(1.0f, 0.0f);
		float current = enemy.getRotation();
		float difference = std::atan2(std::sin(desired - current), std::cos(desired - current));
		const float turnSpeed = 6.0f;
		float maxTurn = turnSpeed * dt;
		difference = std::clamp(difference, -maxTurn, maxTurn);

		enemy.setRotation(current + difference);
	};

	for (size_t i = 0; i < m_enemies.size(); ++i)
	{
		Enemy& enemy = m_enemies[i];
		Animator& animator = enemy.getAnimator();

		if (enemy.getHealth() <= 0)
		{
			animator.update(AnimationState::Death, dt);
			continue;
		}

		float dx = m_player.getX() - enemy.getX();
		float dy = m_player.getY() - enemy.getY();

		float distance = std::sqrt(dx * dx + dy * dy);

		float dirX = 1.0f;
		float dirY = 0.0f;

		if (distance > 0.0001f)
		{
			dirX = dx / distance;
			dirY = dy / distance;
		}

		AnimationState previousState = animator.getState();
		int previousFrame = animator.getCurrentFrame();

		enemy.setLastState(previousState);

		AnimationState requestedState;

		if (distance > runDistance)
		{
			requestedState = AnimationState::Walk;
		}
		else if (distance > attackDistance)
		{
			requestedState = AnimationState::Run;
		}
		else
		{
			requestedState = getRndInt(0, 1) ? AnimationState::Grab : AnimationState::Attack;
		}

		if (previousState == AnimationState::Walk && requestedState == AnimationState::Run)
		{
			m_audioEvents.push_back(AudioEvent::EnemyAlert);
		}

		animator.update(requestedState, dt);

		AnimationState state = animator.getState();

		if (state == AnimationState::Grab || state == AnimationState::Attack)
		{
			rotateEnemy(enemy, dirX, dirY);

			int hitFrame = 6;
			if (is3D)
			{
				hitFrame = state == AnimationState::Grab ? 10 : 7;
			}

			int currentFrame = animator.getCurrentFrame();
			if (previousFrame < hitFrame && currentFrame >= hitFrame)
			{
				if (distance <= hitDistance)
				{
					m_player.Damage(enemy.getAttack());
					m_audioEvents.push_back(AudioEvent::PlayerHit);
				}
				else
				{
					m_audioEvents.push_back(AudioEvent::EnemySwing);
				}
			}

			if (distance > stopDistance)
			{
				float step = std::min(attackSpeed * dt, distance - stopDistance);

				enemy.Move(enemy.getX() + dirX * step, enemy.getY() + dirY * step);
				enemy.setSpeed(attackSpeed);
			}
			else
			{
				enemy.setSpeed(0.0f);
			}

			continue;
		}

		if (distance <= attackDistance)
		{
			enemy.setSpeed(0.0f);
			rotateEnemy(enemy, dirX, dirY);
			continue;
		}

		float sideX = -dirY;
		float sideY = dirX;

		float sideBias = (static_cast<int>(i % 5) - 2) * 0.12f;
		float lateral = sideBias;

		for (size_t j = 0; j < m_enemies.size(); ++j)
		{
			if (i == j || m_enemies[j].getHealth() <= 0)
				continue;

			Enemy& other = m_enemies[j];

			float diffX = enemy.getX() - other.getX();
			float diffY = enemy.getY() - other.getY();

			float otherDistance = std::sqrt(diffX * diffX + diffY * diffY);
			if (otherDistance < 0.0001f)
			{
				lateral += (i < j ? -0.4f : 0.4f);
				continue;
			}

			if (otherDistance < separationRadius)
			{
				float proximity = 1.0f - otherDistance / separationRadius;
				float sideComponent =(diffX * sideX + diffY * sideY) / otherDistance;
				lateral += sideComponent * proximity * separationStrength;
			}
		}

		lateral = std::clamp(lateral, -0.65f, 0.65f);
		float nearFactor = std::clamp((distance - attackDistance) / 1.5f, 0.0f, 1.0f);
		lateral *= nearFactor;

		float moveX = dirX + sideX * lateral;
		float moveY = dirY + sideY * lateral;

		float moveLength = std::sqrt(moveX * moveX + moveY * moveY);

		moveX /= moveLength;
		moveY /= moveLength;

		rotateEnemy(enemy, moveX, moveY);

		float speed = state == AnimationState::Walk ? walkSpeed : runSpeed;
		enemy.setSpeed(speed);

		float newX = enemy.getX() + moveX * speed * dt;
		float newY = enemy.getY() + moveY * speed * dt;
		newX = std::clamp(newX, 0.8f, m_width - 0.8f);
		newY = std::clamp(newY, 0.8f, m_height - 0.8f);

		enemy.Move(newX, newY);
	}
}

void Game::Shoot()
{
	float angle = m_player.getRotation();

	float dx = std::cos(angle);
	float dy = -std::sin(angle);

	float x = m_player.getX() + dx * 0.5f;
	float y = m_player.getY() + dy * 0.5f;

	m_bullets.push_back(Bullet{ x, y, dx, dy });
}

void Game::Shoot3D(const glm::vec3& start, const glm::vec3& direction)
{
	Bullet bullet;

	bullet.x = start.x;
	bullet.y = start.z;
	bullet.height = start.y;

	bullet.dx = direction.x;
	bullet.dy = direction.z;
	bullet.dHeight = direction.y;

	bullet.is3D = true;

	m_bullets.push_back(bullet);
}

void Game::UpdateBullets(float deltaTime)
{
	auto addWallImpact = [&](float prevX, float prevY, float prevH, const Bullet& bullet) -> bool
	{
		glm::vec3 start(prevX, prevH, prevY);
		glm::vec3 end(bullet.x, bullet.height, bullet.y);
		glm::vec3 dir = end - start;

		float bestT = 1e9f;
		glm::vec3 bestPos(0.0f);
		glm::vec3 bestNormal(0.0f);

		auto tryPlane = [&](float denom, float numer, glm::vec3 normal)
		{
			if (std::abs(denom) < 0.00001f)
				return;

			float t = numer / denom;

			if (t < 0.0f || t >= bestT)
				return;

			glm::vec3 p = start + dir * t;

			if (p.x < -0.001f || p.x > m_width + 0.001f || p.z < -0.001f || p.z > m_height + 0.001f || p.y < 0.0f || p.y > 12.0f)
				return;

			bestT = t;
			bestPos = p;
			bestNormal = normal;
		};

		tryPlane(dir.x, 0.0f - start.x, glm::vec3(1.0f, 0.0f, 0.0f));
		tryPlane(dir.x, static_cast<float>(m_width) - start.x, glm::vec3(-1.0f, 0.0f, 0.0f));
		tryPlane(dir.z, 0.0f - start.z, glm::vec3(0.0f, 0.0f, 1.0f));
		tryPlane(dir.z, static_cast<float>(m_height) - start.z, glm::vec3(0.0f, 0.0f, -1.0f));

		if (bestT < 1e9f)
		{
			int hitX, hitY;

			if (bestNormal.x > 0.5f)
				hitX = 0;
			else if (bestNormal.x < -0.5f)
				hitX = m_width - 1;
			else
				hitX = static_cast<int>(std::floor(bestPos.x));

			if (bestNormal.z > 0.5f)
				hitY = 0;
			else if (bestNormal.z < -0.5f)
				hitY = m_height - 1;
			else
				hitY = static_cast<int>(std::floor(bestPos.z));

			hitX = std::max(0, std::min(hitX, m_width - 1));
			hitY = std::max(0, std::min(hitY, m_height - 1));


			bool isDoor = m_currentRoom[hitY][hitX].getType() == TileType::Door;

			if (isDoor && bestPos.y < 3.0f)
			{
				Tile entrance = m_currentRoom.getEntranceDoor();

				bool entranceDoor = hitX == entrance.getX() && hitY == entrance.getY();
				bool openDoor = m_collectedKey && !entranceDoor;

				return !openDoor;
			}

			m_impacts.push_back({ bestPos, bestNormal });
			return true;
		}
		return false;
	};

	for (Bullet& bullet : m_bullets)
	{
		int steps = std::max(1, static_cast<int>(std::ceil(bullet.speed * deltaTime / 0.1f)));
		float stepTime = deltaTime / steps;

		for (int step = 0; step < steps && bullet.alive; ++step)
		{
			float prevX = bullet.x;
			float prevY = bullet.y;
			float prevH = bullet.height;
			bullet.Move(stepTime);

			if (bullet.distanceTraveled > 40.0f)
			{
				bullet.alive = false;
				break;
			}

			if (bullet.is3D && prevH > 0.0f && bullet.height <= 0.0f)
			{
				float t = prevH / (prevH - bullet.height);

				float hitX = prevX + (bullet.x - prevX) * t;
				float hitY = prevY + (bullet.y - prevY) * t;

				if (hitX >= 0.0f && hitX <= m_width && hitY >= 0.0f && hitY <= m_height)
				{
					m_impacts.push_back({glm::vec3(hitX, 0.02f, hitY), glm::vec3(0.0f, 1.0f, 0.0f)});

					bullet.alive = false;
					m_audioEvents.push_back(AudioEvent::WallHit);
					break;
				}
			}

			if (bullet.x < 0.0f || bullet.y < 0.0f || bullet.x >= m_width || bullet.y >= m_height)
			{
				if (bullet.is3D && addWallImpact(prevX, prevY, prevH, bullet))
				{
					m_audioEvents.push_back(AudioEvent::WallHit);
				}

				bullet.alive = false;
				break;
			}

			if (bullet.is3D && bullet.height >= 12.0f)
			{
				bullet.alive = false;
				break;
			}

			int tileX = static_cast<int>(std::floor(bullet.x));
			int tileY = static_cast<int>(std::floor(bullet.y));

			TileType tileType = m_currentRoom[tileY][tileX].getType();
			Tile entrance = m_currentRoom.getEntranceDoor();

			bool entranceDoor =tileX == entrance.getX() && tileY == entrance.getY();
			bool blocked = tileType == TileType::Wall;

			if (!bullet.is3D)
			{
				bool blocked = tileType == TileType::Wall;

				if (tileType == TileType::Door)
				{
					bool openDoor = m_collectedKey && !entranceDoor;

					if (!openDoor)
						blocked = true;
				}

				if (blocked)
				{
					bullet.alive = false;
					m_audioEvents.push_back(AudioEvent::WallHit);
					break;
				}
			}

			for (Enemy& enemy : m_enemies)
			{
				if (enemy.getHealth() <= 0)
					continue;

				if (bullet.is3D && (bullet.height < 0.2f || bullet.height > 3.0f))
					continue;

				float dx = bullet.x - enemy.getX();
				float dy = bullet.y - enemy.getY();

				float enemyRadius = enemy.getSize() / 2.0f;
				if (bullet.is3D)
					enemyRadius *= 1.5f;
				float radius = bullet.radius + enemyRadius;

				if (dx * dx + dy * dy <= radius * radius)
				{
					enemy.Damage(m_player.getAttack());

					m_audioEvents.push_back(AudioEvent::EnemyHit);

					if (enemy.getHealth() <= 0)
					{
						m_audioEvents.push_back(AudioEvent::EnemyDeath);
					}

					bullet.alive = false;
					break;
				}
			}
		}
	}

	for (auto it = m_bullets.begin(); it != m_bullets.end(); )
	{
		if (!it->alive)
			it = m_bullets.erase(it);
		else
			++it;
	}
}

void Game::StartDimensionTransition(bool currentIs3D, bool targetIs3D)
{
	m_dimensionTransition.active = true;
	m_dimensionTransition.from3D = currentIs3D;
	m_dimensionTransition.to3D = targetIs3D;
	m_dimensionTransition.phase = DimensionTransitionPhase::Distortion;
	m_dimensionTransition.timer = 0.0f;
	m_dimensionTransition.phaseTimer = 0.0f;
	m_dimensionTransition.distortionSoundPlayed = false;
	m_dimensionTransition.eyeSoundPlayed = false;
}

bool Game::IsDimensionTransitionActive() const
{
	return m_dimensionTransition.active;
}

void Game::UpdateDimensionTransition(float deltaTime, bool& is3D)
{
	if (!m_dimensionTransition.active)
		return;

	auto& tr = m_dimensionTransition;

	tr.timer += deltaTime;
	tr.phaseTimer += deltaTime;

	if (tr.phase == DimensionTransitionPhase::Distortion)
	{
		if (!tr.distortionSoundPlayed)
		{
			m_audioEvents.push_back(AudioEvent::TransitionDistortion);
			tr.distortionSoundPlayed = true;
		}

		if (tr.phaseTimer >= tr.distortionDuration)
		{
			tr.phase = DimensionTransitionPhase::EyeClosed;
			tr.phaseTimer = 0.0f;
		}
	}
	else if (tr.phase == DimensionTransitionPhase::EyeClosed)
	{
		if (!tr.eyeSoundPlayed)
		{
			m_audioEvents.push_back(AudioEvent::TransitionEye);
			tr.eyeSoundPlayed = true;
		}

		if (tr.phaseTimer >= tr.eyeClosedDuration)
		{
			tr.phase = DimensionTransitionPhase::EyeOpening;
			tr.phaseTimer = 0.0f;
		}
	}
	else if (tr.phase == DimensionTransitionPhase::EyeOpening)
	{
		if (tr.phaseTimer >= tr.eyeOpeningDuration)
		{
			tr.phase = DimensionTransitionPhase::IrisZoom;
			tr.phaseTimer = 0.0f;

			is3D = tr.to3D;
		}
	}
	else if (tr.phase == DimensionTransitionPhase::IrisZoom)
	{
		if (tr.phaseTimer >= tr.irisZoomDuration)
		{
			tr.active = false;
			tr.phase = DimensionTransitionPhase::None;
			tr.timer = 0.0f;
			tr.phaseTimer = 0.0f;
		}
	}
}

float Game::GetTransitionDistortionStrength() const
{
	const auto& tr = m_dimensionTransition;

	if (!tr.active || tr.phase != DimensionTransitionPhase::Distortion)
		return 0.0f;

	float t = tr.phaseTimer / tr.distortionDuration;
	if (t > 1.0f) t = 1.0f;

	return t;
}

float Game::GetTransitionEyeScale() const
{
	const auto& tr = m_dimensionTransition;

	if (!tr.active)
		return 0.0f;

	if (tr.phase == DimensionTransitionPhase::EyeClosed)
	{
		float t = tr.phaseTimer / tr.eyeClosedDuration;
		if (t > 1.0f)
			t = 1.0f;

		return 0.4f + 0.8f * t;
	}

	if (tr.phase == DimensionTransitionPhase::EyeOpening || tr.phase == DimensionTransitionPhase::IrisZoom)
	{
		return 1.2f;
	}

	return 0.0f;
}

float Game::GetTransitionEyeOpenAmount() const
{
	const auto& tr = m_dimensionTransition;

	if (!tr.active)
		return 0.0f;

	if (tr.phase == DimensionTransitionPhase::EyeClosed)
		return 0.0f;

	if (tr.phase == DimensionTransitionPhase::EyeOpening)
	{
		float t = tr.phaseTimer / tr.eyeOpeningDuration;
		if (t > 1.0f) t = 1.0f;
		return t;
	}

	if (tr.phase == DimensionTransitionPhase::IrisZoom)
		return 1.0f;

	return 0.0f;
}

float Game::GetTransitionIrisRadius() const
{
	const auto& tr = m_dimensionTransition;

	if (!tr.active)
		return 0.0f;

	if (tr.phase == DimensionTransitionPhase::EyeOpening)
	{
		float t = tr.phaseTimer / tr.eyeOpeningDuration;
		if (t > 1.0f) t = 1.0f;
		return 0.04f + 0.10f * t;
	}

	if (tr.phase == DimensionTransitionPhase::IrisZoom)
	{
		float t = tr.phaseTimer / tr.irisZoomDuration;
		if (t > 1.0f) t = 1.0f;
		return 0.14f + 1.6f * t;
	}

	return 0.0f;
}
