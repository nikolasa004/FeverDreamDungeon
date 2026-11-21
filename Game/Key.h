#pragma once

#include "Animator.h"

class Key
{
private:
	int m_x = 0;
	int m_y = 0;
	Animator m_animator;
	
public:
	Key() = default;
	Key(int x, int y) : m_x(x), m_y(y), m_animator(24) {}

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
};