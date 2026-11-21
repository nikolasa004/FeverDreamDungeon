#include "Game.h"

Game::Game(int width, int height) : m_width(width), m_height(height), m_rnd(std::random_device{}()), m_tileLibrary()
{
	generateRoom(Tile());
	setPlayer();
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
	int x, y, side;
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

	m_currentRoom = Room(m_width, m_height, exitDoor, exitDoors);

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

	m_floorTexture = Image(m_width * 32, m_height * 32);
	
	int floorType = getRndInt(1, 2);
	std::string floorTypeKey = "floor" + std::to_string(floorType);

	Image& floorSource = m_tileLibrary[paletteKey][floorTypeKey];

	for (size_t i = 0; i < m_height; ++i)
	{
		for (size_t j = 0; j < m_width; ++j)
		{
			m_tileLibrary.blit(floorSource, m_floorTexture, j * 32, i * 32);
		}
	}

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
	float size = 0.6f;
	float speed = 4.0f;
	if (enterDoor.getX() == 0)
	{
		m_player = Player(1.5f, enterDoor.getY() + 0.5f, size, speed);
	}
	else if (enterDoor.getX() == m_width - 1)
	{
		m_player = Player(m_width - 1.5f, enterDoor.getY() + 0.5f, size, speed);
	}
	else if (enterDoor.getY() == 0)
	{
		m_player = Player(enterDoor.getX() + 0.5f, 1.5f, size, speed);
	}
	else
	{
		m_player = Player(enterDoor.getX() + 0.5f, m_height - 1.5f, size, speed);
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
		generateRoom(Tile(0, std::floor(m_player.getY()), TileType::Door));
		exited = true;
	}
	else if (newY - m_player.getSize() / 2 < 0)
	{
		generateRoom(Tile(std::floor(m_player.getX()), 0, TileType::Door));
		exited = true;
	}
	else if (newX + m_player.getSize() / 2 >m_width)
	{
		generateRoom(Tile(m_width-1, std::floor(m_player.getY()), TileType::Door));
		exited = true;
	}
	else if (newY + m_player.getSize() / 2 >m_height)
	{
		generateRoom(Tile(std::floor(m_player.getX()), m_height-1, TileType::Door));
		exited = true;
	}
	if (exited)
	{
		setPlayer();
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

		if (m_currentRoom[m_player.getY()][x].getType() == TileType::Wall || (std::floor(m_player.getY()) == m_currentRoom.getEntranceDoor().getY() && x == m_currentRoom.getEntranceDoor().getX()))
		{
			newX = m_player.getX();;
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

		if (m_currentRoom[y][m_player.getX()].getType() == TileType::Wall || (y == m_currentRoom.getEntranceDoor().getY() && std::floor(m_player.getX()) == m_currentRoom.getEntranceDoor().getX()))
		{
			newY = m_player.getY();
		}
	}

	return false;
}