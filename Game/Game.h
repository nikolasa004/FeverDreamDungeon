#pragma once

#include <random>

#include "Room.h"
#include "Player.h"
#include "TileLibrary.h"
#include "Image.h"
#include "Key.h"
#include "ExitDoor.h"

class Game
{
private:
	int m_width;
	int m_height;
	Room m_currentRoom;

	std::mt19937 m_rnd;

	Player m_player;
	Key m_key;
	std::vector<ExitDoor> m_exitDoors;

	bool m_collectedKey = false;

	TileLibrary m_tileLibrary;
	std::string m_currentPalette;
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
	bool CollectKey();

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
	Key& getKey()
	{
		return m_key;
	}
	std::vector<ExitDoor>& getExitDoorObjects()
	{
		return m_exitDoors;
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
	bool keyCollected()
	{
		return m_collectedKey;
	}
	const Image& getPlayerFrame(AnimationState state, int frame) const;
	const Image& getKeyFrame(int frame) const;
	const Image& getExitDoorFrame(AnimationState state, int frame) const;

	void setSpeed(float speed)
	{
		m_player.setSpeed(speed);
	}
};