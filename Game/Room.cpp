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
}

void Room::PrintRoom()
{
	for (size_t i = 0; i < m_height; ++i)
	{
		for (size_t j = 0; j < m_width; ++j)
		{
			switch (m_room[j][i].getType())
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