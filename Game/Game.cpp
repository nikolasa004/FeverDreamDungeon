#include "Game.h"

Game::Game(int width, int height) : m_width(width), m_height(height), m_rnd(std::random_device{}())
{
	GenerateRoom(Tile());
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

void Game::PrintRoom()
{
	m_currentRoom.PrintRoom();
}