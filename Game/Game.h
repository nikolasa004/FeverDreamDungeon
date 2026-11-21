#pragma once

#include <random>

#include "Room.h"
#include "Player.h"
#include "TileLibrary.h"
#include "Image.h"

class Game
{
private:
	int m_width;
	int m_height;
	Room m_currentRoom;

	std::mt19937 m_rnd;

	Player m_player;

	TileLibrary m_tileLibrary;
	Image m_floorTexture;
	Image m_doorTexture;
	std::vector<Image> m_wallTextures;

	int getRndInt(int min, int max);
	void getDoorPosition(int& x, int& y);
	void setPlayer();
	void generateRoom(Tile exitDoor);
	void generateTextures();
public:
	Game(int width, int height);
	void PrintRoom();
	bool PlayerCollision(float& newX, float& newY);

	Tile getEntranceDoor()
	{
		return m_currentRoom.getEntranceDoor();
	}

	std::vector<Tile>& getExitDoors()
	{
		return m_currentRoom.getExitDoors();
	}

	std::vector<Wall>& getWalls()
	{
		return m_currentRoom.getWalls();
	}

	Player& getPlayer()
	{
		return m_player;
	}

	Image& getFloorTexture()
	{
		return m_floorTexture;
	}

	Image& getDoorTexture()
	{
		return m_doorTexture;
	}

	std::vector<Image>& getWallTextures()
	{
		return m_wallTextures;
	}

	void setSpeed(float speed)
	{
		m_player.setSpeed(speed);
	}
};