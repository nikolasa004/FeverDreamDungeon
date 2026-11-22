#pragma once

#include "Animator.h"

class Player
{
private:
	float m_x = 0;
	float m_y = 0;
	int m_attack = 0;
	int m_health = 0;
	float m_size = 0;
	float m_speed = 0;
	float m_rotation = 0.0f;
	Animator m_animator;

public:
	Player() = default;
	Player(float x, float y, int attack, int health, float size, float speed, float rotation) : m_x(x), m_y(y), m_attack(attack), m_health(health), m_size(size), m_speed(speed), m_rotation(rotation) {};

	float getX()
	{
		return m_x;
	}
	float getY()
	{
		return m_y;
	}
	int getAttack()
	{
		return m_attack;
	}
	int getHealth()
	{
		return m_health;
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
	void Damage(int amount)
	{
		m_health -= amount;
	}
};