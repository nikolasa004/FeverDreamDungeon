#pragma once

#include "Animator.h"

class Player
{
private:
	float m_x;
	float m_y;
	float m_size;
	float m_speed;
	float m_rotation=0.0f;
	Animator m_animator;

public:
	Player() : m_x(0), m_y(0), m_size(0), m_speed(0) {};
	Player(float x, float y, float size, float speed, float rotation) : m_x(x), m_y(y), m_size(size), m_speed(speed), m_rotation(rotation) {};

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
	Animator& getAnimator()
	{
		return m_animator;
	}
	const Animator& getAnimator() const
	{
		return m_animator;
	}
	float getRotation() const
	{
		return m_rotation;
	}

	void setRotation(float rotation)
	{
		m_rotation = rotation;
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