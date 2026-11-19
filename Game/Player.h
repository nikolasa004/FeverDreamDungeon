#pragma once

class Player
{
private:
	float m_x;
	float m_y;
	float m_size;
	float m_speed;

public:
	Player() : m_x(0), m_y(0), m_size(0), m_speed(0) {};
	Player(float x, float y, float size, float speed) : m_x(x), m_y(y), m_size(size), m_speed(speed) {};

	float getX()
	{
		return m_x;
	}
	float getY()
	{
		return m_y;
	}
	float getSize()
	{
		return m_size;
	}
	float getSpeed()
	{
		return m_speed;
	}

	void setSpeed(float speed)
	{
		m_speed = speed;
	}

	void Move(float newX, float newY)
	{
		m_x = newX;
		m_y = newY;
	}
};