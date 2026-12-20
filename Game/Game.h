#pragma once

#include <random>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

#include "Room.h"
#include "Player.h"
#include "TileLibrary.h"
#include "Image.h"
#include "Key.h"
#include "ExitDoor.h"
#include "Enemy.h"
#include "Bullet.h"
#include "AudioSystem.h"

struct BulletImpact
{
	glm::vec3 position;
	glm::vec3 normal;
};

class Game
{
private:
	int m_width;
	int m_height;
	Room m_currentRoom;
	int m_level = 0;

	std::mt19937 m_rnd;

	std::vector<AudioEvent> m_audioEvents;

	Player m_player;
	std::vector<Enemy> m_enemies;
	Key m_key;
	std::vector<Bullet> m_bullets;
	std::vector<BulletImpact> m_impacts;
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
	void setEnemies();
	void generateRoom(Tile exitDoor);
	void generateTextures();

public:
	Game(int width, int height);
	void PrintRoom();
	bool PlayerCollision(float& newX, float& newY);
	void UpdateEnemies(float deltaTime, bool is3D = false);
	void UpdateBullets(float deltaTime);
	bool CollectKey();
	void Shoot();
	void Shoot3D(const glm::vec3& start, const glm::vec3& direction);

	int getLevel()
	{
		return m_level;
	}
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
	std::vector<Enemy>& getEnemies()
	{
		return m_enemies;
	}
	Key& getKey()
	{
		return m_key;
	}
	std::vector<Bullet>& getBullets()
	{
		return m_bullets;
	}
	const std::vector<BulletImpact>& getImpacts() const
	{
		return m_impacts;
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
	const Image& get3DWallTexture() const
	{
		return m_tileLibrary.getTile(m_currentPalette, "block");
	}
	std::vector<AudioEvent>& getAudioEvents()
	{
		return m_audioEvents;
	}
	void clearAudioEvents()
	{
		m_audioEvents.clear();
	}

	bool keyCollected()
	{
		return m_collectedKey;
	}
	const Image& getPlayerFrame(AnimationState state, int frame) const;
	const Image& getEnemyFrame(AnimationState state, int frame) const;
	const Image& getEnemyFrame3D(AnimationState state, int frame) const;
	const Image& getKeyFrame(int frame) const;
	const Image& getExitDoorFrame(AnimationState state, int frame) const;

	void setSpeed(float speed)
	{
		m_player.setSpeed(speed);
	}
};