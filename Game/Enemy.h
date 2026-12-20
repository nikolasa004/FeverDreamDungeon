#pragma once

#include <limits>

#include "Animator.h"

class Enemy
{
private:
	float m_x = 0;
	float m_y = 0;
	float m_dx = std::numeric_limits<float>::infinity();
	float m_dy = std::numeric_limits<float>::infinity();
	int m_attack = 0;
	int m_health = 0;
	float m_size = 0;
	float m_speed = 0;
	Animator m_animator;
	float m_rotation = 0.0f;
	AnimationState m_lastAnimationState = AnimationState::Idle;

public:
	Enemy() = default;
	Enemy(float x, float y, int attack, int health, float size, float speed, float rotation) : m_x(x), m_y(y), m_attack(attack), m_health(health), m_size(size), m_speed(speed), m_rotation(rotation), m_animator(std::array<int, 6>{ 1, 16, 10, 16, 16, 14}, 0.06f) {};

	float getX()
	{
		return m_x;
	}
	float getY()
	{
		return m_y;
	}
	float getDx()
	{
		return m_dx;
	}
	float getDy()
	{
		return m_dy;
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
	AnimationState getLastState()
	{
		return m_lastAnimationState;
	}

	void setDx(float dx)
	{
		m_dx = dx;
	}
	void setDy(float dy)
	{
		m_dy = dy;
	}
	void setRotation(float rotation)
	{
		m_rotation = rotation;
	}
	void setSpeed(float speed)
	{
		m_speed = speed;
	}
	void setLastState(AnimationState lastState)
	{
		m_lastAnimationState = lastState;
	}

	void Move(float newX, float newY)
	{
		m_x = newX;
		m_y = newY;
	}
	void Damage(int amount)
	{
		m_health -= amount;
		if (m_health <= 0)
		{
			m_animator.update(AnimationState::Death, 0.0f);
		}
	}
};