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
};