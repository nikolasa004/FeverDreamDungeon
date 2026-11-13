#pragma once

enum class TileType
{
	Door,
	Wall,
	Floor,
	Empty
};

class Tile
{
private:
	int m_x;
	int m_y;
	TileType m_type;
public:
	Tile() : m_x(0), m_y(0), m_type(TileType::Empty) {}
	Tile(int x, int y, TileType type) : m_x(x), m_y(y), m_type(type) {}

	int getX()
	{
		return m_x;
	}
	int getY()
	{
		return m_y;
	}
	TileType getType()
	{
		return m_type;
	}

	void setType(TileType type)
	{
		m_type = type;
	}
};