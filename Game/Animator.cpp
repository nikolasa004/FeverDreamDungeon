#include "Animator.h"
#include <iostream>

void Animator::update(AnimationState state, float deltaTime)
{
	if (m_state != AnimationState::Grab)
	{
		if (m_state != state)
		{
			m_state = state;
			m_currentFrame = 0;
			m_elapsedTime = 0;
			return;
		}
	}

	m_elapsedTime += deltaTime;
	float frameDuration = getFrameDuration();

	while (m_elapsedTime>=frameDuration)
	{
		m_elapsedTime -= frameDuration;
		int lastFrame = m_currentFrame;
		m_currentFrame = (lastFrame + 1) % m_frameCount;

		if (m_state == AnimationState::Grab && lastFrame == m_frameCount - 1)
		{
			m_state = AnimationState::Idle;
			m_currentFrame = 0;
			m_elapsedTime = 0;
			break;
		}
	}
}