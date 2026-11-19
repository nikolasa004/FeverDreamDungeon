#pragma once

#include <random>

#include "Room.h"

class Game
{
private:
	int m_width;
	int m_height;
	Room m_currentRoom;
	std::mt19937 m_rnd;

	int getRndInt(int min, int max);
	void getDoorPosition(int& x, int& y);
public:
	Game(int width, int height);
	void GenerateRoom(Tile exitDoor);
	void PrintRoom();

	Tile GetEntranceDoor()
	{
		return m_currentRoom.getEntranceDoor();
	}

	std::vector<Tile> GetExitDoors()
	{
		return m_currentRoom.getExitDoors();
	}

	std::vector<Wall> GetWalls()
	{
		return m_currentRoom.getWalls();
	}
};