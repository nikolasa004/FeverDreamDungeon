#include "Room.h"

Room::Room(int width, int height, Tile& enterDoor, std::vector<Tile>& exitDoors) : m_width(width), m_height(height), m_enterDoor(enterDoor), m_exitDoors(exitDoors)
{
	for (size_t i = 0; i < height; ++i)
	{
		m_room.push_back(std::vector<Tile>());

		for (size_t j = 0; j < width; ++j)
		{
			if (i == 0 || i == height - 1 || j == 0 || j == width - 1)
			{
				m_room[i].push_back(Tile(j, i, TileType::Wall));
			}
			else
			{
				m_room[i].push_back(Tile(j, i, TileType::Floor));
			}
		}
	}

	m_room[enterDoor.getY()][enterDoor.getX()].setType(TileType::Door);

	for(Tile& tile : exitDoors)
	{
		m_room[tile.getY()][tile.getX()].setType(TileType::Door);
	}

	Tile startTop(0, 0, TileType::Wall);
	bool newWall = false;
	for (size_t i = 0; i < width; ++i)
	{
		if (newWall)
		{
			if (m_room[0][i].getType() == TileType::Wall)
			{
				startTop = Tile(i, 0, TileType::Wall);
				newWall = false;
			}
		}
		if (m_room[0][i].getType() == TileType::Door)
		{
			m_walls.push_back(Wall(startTop, Tile(i - 1, 0, TileType::Wall), WallType::Horizontal));
			newWall = true;
		}
	}
	m_walls.push_back(Wall(startTop, Tile(width - 1, 0, TileType::Wall), WallType::Horizontal));
	Tile startLeft(0, 0, TileType::Wall);
	for (size_t i = 0; i < height; ++i)
	{
		if (newWall)
		{
			if (m_room[i][0].getType() == TileType::Wall)
			{
				startLeft = Tile(0, i, TileType::Wall);
				newWall = false;
			}
		}
		if (m_room[i][0].getType() == TileType::Door)
		{
			m_walls.push_back(Wall(startLeft, Tile(0, i-1, TileType::Wall), WallType::Vertical));
			newWall = true;
		}
	}
	m_walls.push_back(Wall(startLeft, Tile(0, height-1, TileType::Wall), WallType::Vertical));
	Tile startBottom(0, height-1, TileType::Wall);
	for (size_t i = 0; i < width; ++i)
	{
		if (newWall)
		{
			if (m_room[height-1][i].getType() == TileType::Wall)
			{
				startBottom = Tile(i, height-1, TileType::Wall);
				newWall = false;
			}
		}
		if (m_room[height-1][i].getType() == TileType::Door)
		{
			m_walls.push_back(Wall(startBottom, Tile(i - 1, height-1, TileType::Wall), WallType::Horizontal));
			newWall = true;
		}
	}
	m_walls.push_back(Wall(startBottom, Tile(width - 1, height-1, TileType::Wall), WallType::Horizontal));
	Tile startRight(width-1, 0, TileType::Wall);
	for (size_t i = 0; i < height; ++i)
	{
		if (newWall)
		{
			if (m_room[i][width-1].getType() == TileType::Wall)
			{
				startRight = Tile(width-1, i, TileType::Wall);
				newWall = false;
			}
		}
		if (m_room[i][width-1].getType() == TileType::Door)
		{
			m_walls.push_back(Wall(startRight, Tile(width-1, i - 1, TileType::Wall), WallType::Vertical));
			newWall = true;
		}
	}
	m_walls.push_back(Wall(startRight, Tile(width-1, height - 1, TileType::Wall), WallType::Vertical));
}

void Room::PrintRoom()
{
	for (size_t i = 0; i < m_height; ++i)
	{
		for (size_t j = 0; j < m_width; ++j)
		{
			switch (m_room[i][j].getType())
			{
			case TileType::Door:
				std::cout << "-";
				break;
			case TileType::Wall:
				std::cout << "+";
				break;
			case TileType::Floor:
				std::cout << "*";
				break;
			default:
				break;
			}
		}
		std::cout << std::endl;
	}
}