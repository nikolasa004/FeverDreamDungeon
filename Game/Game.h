#pragma once

#include <random>

#include "Room.h"
#include "Player.h"

class Game
{
private:
	int m_width;
	int m_height;
	Room m_currentRoom;
	std::mt19937 m_rnd;
	Player m_player;

	int getRndInt(int min, int max);
	void getDoorPosition(int& x, int& y);
	void setPlayer();
public:
	Game(int width, int height);
	void GenerateRoom(Tile exitDoor);
	void PrintRoom();
	void PlayerCollision(float& newX, float& newY);

	Tile GetEntranceDoor()
	{
		return m_currentRoom.getEntranceDoor();
	}

	std::vector<Tile>& GetExitDoors()
	{
		return m_currentRoom.getExitDoors();
	}

	std::vector<Wall>& GetWalls()
	{
		return m_currentRoom.getWalls();
	}

	Player& getPlayer()
	{
		return m_player;
	}

	void SetSpeed(float speed)
	{
		m_player.setSpeed(speed);
	}
};