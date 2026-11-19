#include "Game.h"

Game::Game(int width, int height) : m_width(width), m_height(height), m_rnd(std::random_device{}())
{
	GenerateRoom(Tile());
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

void Game::GenerateRoom(Tile exitDoor)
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

void Game::PlayerCollision(float& newX, float& newY)
{
	bool exited = false;
	if (newX - m_player.getSize() / 2 < 0)
	{
		GenerateRoom(Tile(0, std::floor(m_player.getY()), TileType::Door));
		exited = true;
	}
	else if (newY - m_player.getSize() / 2 < 0)
	{
		GenerateRoom(Tile(std::floor(m_player.getX()), 0, TileType::Door));
		exited = true;
	}
	else if (newX + m_player.getSize() / 2 >m_width)
	{
		GenerateRoom(Tile(m_width-1, std::floor(m_player.getY()), TileType::Door));
		exited = true;
	}
	else if (newY + m_player.getSize() / 2 >m_height)
	{
		GenerateRoom(Tile(std::floor(m_player.getX()), m_height-1, TileType::Door));
		exited = true;
	}
	if (exited)
	{
		setPlayer();
		newX = m_player.getX();
		newY = m_player.getY();
		return;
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
}