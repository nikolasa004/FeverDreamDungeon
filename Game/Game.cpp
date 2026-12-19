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

	int x, y;
	if (exitDoor.getX() == 0 && exitDoor.getY() == 0)
	{
		getDoorPosition(x, y);
		exitDoor = Tile(x, y, TileType::Door);
	}

	int numDoors = getRndInt(1, 5);
	std::vector<Tile> exitDoors;
	while (numDoors != 0)
	{
		getDoorPosition(x, y);
		if (x == exitDoor.getX() && y == exitDoor.getY())
		{
			continue;
		}
		exitDoors.push_back(Tile(x, y, TileType::Door));
		--numDoors;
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
	int health = 200;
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

void Game::UpdateEnemies(float deltaTime)
{
	for (Enemy& enemy : m_enemies)
	{
		if (enemy.getHealth() <= 0)
		{
			enemy.getAnimator().update(AnimationState::Death, deltaTime);
			continue;
		}

		float dx = m_player.getX() - enemy.getX();
		float dy = m_player.getY() - enemy.getY();
		float distance = std::sqrt(dx * dx + dy * dy);

		if (distance > 0.0f)
		{
			if (enemy.getDx() == std::numeric_limits<float>::infinity() || enemy.getDy() == std::numeric_limits<float>::infinity())
			{
				enemy.setDx(dx);
				enemy.setDy(dy);
			}
			else if (distance > enemy.getSize() * 20)
			{
				if (enemy.getX() > 2 && enemy.getY() > 2 && enemy.getX() < m_width - 2 && enemy.getY() < m_height - 2)
				{
					dx = enemy.getDx();
					dy = enemy.getDy();
				}
				else
				{
					enemy.setDx(dx);
					enemy.setDy(dy);
				}
			}
			else if (distance > enemy.getSize() * 10)
			{
				enemy.setDx(std::numeric_limits<float>::infinity());
				enemy.setDy(std::numeric_limits<float>::infinity());
			}

			dx /= distance;
			dy /= distance;
			enemy.setRotation(std::atan2(-dy, dx) - std::atan2(1, 0));
			AnimationState lastState = enemy.getAnimator().getState();
			float lastFrame = enemy.getAnimator().getCurrentFrame();
			enemy.setLastState(lastState);
			AnimationState newState;

			if (distance > enemy.getSize() * 10)
			{
				newState = AnimationState::Walk;
				enemy.setSpeed(0.5f);
			}
			else if(distance > enemy.getSize())
			{
				if (enemy.getAnimator().getState() == AnimationState::Walk)
				{
					m_audioEvents.push_back(AudioEvent::EnemyAlert);
				}
				newState = AnimationState::Run;
				enemy.setSpeed(3.0f);
			}
			else
			{
				int rndAtk = getRndInt(0, 1);
				if (rndAtk)
				{
					newState = AnimationState::Grab;
				}
				else
				{
					newState = AnimationState::Attack;
				}
				enemy.setSpeed(0.0f);
			}
			enemy.getAnimator().update(newState, deltaTime);
			newState = enemy.getAnimator().getState();

			if ((newState == AnimationState::Grab || newState == AnimationState::Attack) && (enemy.getAnimator().getCurrentFrame() == 6 && lastFrame<6))
			{
				if (distance < enemy.getSize()*2)
				{
					m_audioEvents.push_back(AudioEvent::PlayerHit);
					m_player.Damage(enemy.getAttack());
				}
				else
				{
					m_audioEvents.push_back(AudioEvent::EnemySwing);
				}
			}

			float newX = enemy.getX() + dx * enemy.getSpeed() * deltaTime;
			float newY = enemy.getY() + dy * enemy.getSpeed() * deltaTime;

			enemy.Move(newX, newY);
		}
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

void Game::UpdateBullets(float deltaTime)
{
	for (Bullet& bullet : m_bullets)
	{
		bool hit = false;
		for (Enemy& enemy : m_enemies)
		{
			if (enemy.getHealth() <= 0)
			{
				continue;
			}
			float dx = bullet.x - enemy.getX();
			float dy = bullet.y - enemy.getY();

			float radius = bullet.radius + enemy.getSize() / 2.0f;

			if (dx * dx + dy * dy <= radius * radius)
			{
				enemy.Damage(m_player.getAttack());
				m_audioEvents.push_back(AudioEvent::EnemyHit);
				if (enemy.getHealth() <= 0)
				{
					m_audioEvents.push_back(AudioEvent::EnemyDeath);
				}
				hit = true;
				break;
			}
		}
		if (hit)
		{
			bullet.alive = false;
			continue;
		}

		if (bullet.x - bullet.radius < 0)
		{
			hit = true;
		}
		else if (bullet.y - bullet.radius < 0)
		{
			hit = true;
		}
		else if (bullet.x + bullet.radius > m_width)
		{
			hit = true;
		}
		else if (bullet.y + bullet.radius > m_height)
		{
			hit = true;
		}
		if (hit)
		{
			bullet.alive = false;
			continue;
		}


		float x = std::floor(bullet.x);
		if (m_collectedKey)
		{
			if (m_currentRoom[m_player.getY()][x].getType() == TileType::Wall || (std::floor(m_player.getY()) == m_currentRoom.getEntranceDoor().getY() && x == m_currentRoom.getEntranceDoor().getX()))
			{
				hit = true;
			}
		}
		else
		{
			if (m_currentRoom[m_player.getY()][x].getType() == TileType::Wall || m_currentRoom[m_player.getY()][x].getType() == TileType::Door)
			{
				hit = true;
			}
		}
		if (hit)
		{
			m_audioEvents.push_back(AudioEvent::WallHit);
			bullet.alive = false;
			continue;
		}

		float y = std::floor(bullet.y);
		if (m_collectedKey)
		{
			if (m_currentRoom[y][m_player.getX()].getType() == TileType::Wall || (y == m_currentRoom.getEntranceDoor().getY() && std::floor(m_player.getX()) == m_currentRoom.getEntranceDoor().getX()))
			{
				hit = true;
			}
		}
		else
		{
			if (m_currentRoom[y][m_player.getX()].getType() == TileType::Wall || m_currentRoom[y][m_player.getX()].getType() == TileType::Door)
			{
				hit = true;
			}
		}
		if (hit)
		{
			m_audioEvents.push_back(AudioEvent::WallHit);
			bullet.alive = false;
			continue;
		}

		bullet.Move(deltaTime);
	}

	for (auto it = m_bullets.begin(); it != m_bullets.end(); )
	{
		if (!it->alive)
		{
			it = m_bullets.erase(it);
		}
		else
		{
			++it;
		}
	}
}