#pragma once

#include "Tile.h"

enum class WallType
{
	Horizontal,
	Vertical,
	Empty
};

class Wall
{
private:
	Tile m_startTile;
	Tile m_endTile;
	WallType m_type;
public:
	Wall() : m_startTile(Tile()), m_endTile(Tile()), m_type(WallType::Empty){}
	Wall(Tile startTile, Tile endTile, WallType type) : m_startTile(startTile), m_endTile(endTile), m_type(type) {}

	Tile getStartTile()
	{
		return m_startTile;
	}

	Tile getEndTile()
	{
		return m_endTile;
	}

	WallType getWallType()
	{
		return m_type;
	}
};