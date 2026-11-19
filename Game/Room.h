#pragma once

#include <iostream>
#include <vector>

#include "Tile.h"
#include "Wall.h"

class Room
{
private:
	int m_width;
	int m_height;
	Tile m_enterDoor;
	std::vector<std::vector<Tile>> m_room;
	std::vector<Tile> m_exitDoors;
	std::vector<Wall> m_walls;
public:
	Room() : m_width(0), m_height(0), m_enterDoor(Tile()), m_room(std::vector<std::vector<Tile>>()), m_exitDoors(std::vector<Tile>()) {}
	Room(int width, int height, Tile& enterDoor, std::vector<Tile>& exitDoors);
	void PrintRoom();

	Tile getEntranceDoor()
	{
		return m_enterDoor;
	}

	std::vector<Tile>& getExitDoors()
	{
		return m_exitDoors;
	}

	std::vector<Wall>& getWalls()
	{
		return m_walls;
	}

	std::vector<Tile>& operator[](size_t row)
	{
		return m_room[row];
	}
};