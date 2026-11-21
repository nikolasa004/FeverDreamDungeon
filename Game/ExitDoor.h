#pragma once

#include "Animator.h"

class ExitDoor
{
private:
	int m_x = 0;
	int m_y = 0;
	float m_rotation;
	Animator m_animator;

public:
	ExitDoor() = default;
	ExitDoor(int x, int y, float rotation) : m_x(x), m_y(y), m_rotation(rotation), m_animator(5)
	{
		m_animator.update(AnimationState::Run, 0.0);
	}

	Animator& getAnimator()
	{
		return m_animator;
	}
	int getX()
	{
		return m_x;
	}
	int getY()
	{
		return m_y;
	}
	float getRotation()
	{
		return m_rotation;
	}
};