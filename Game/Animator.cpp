#include "Animator.h"
#include <iostream>

void Animator::update(AnimationState state, float deltaTime)
{
	if (m_state != AnimationState::Death && state == AnimationState::Death)
	{
		m_state = state;
		m_currentFrame = 0;
		m_elapsedTime = 0;
		return;
	}
	if (m_state != AnimationState::Grab && m_state != AnimationState::Attack && m_state != AnimationState::Death)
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
		int frameCount = m_frameCounts[static_cast<int>(m_state)];
		m_currentFrame = (lastFrame + 1) % frameCount;

		if ((m_state == AnimationState::Grab || m_state == AnimationState::Attack) && lastFrame == frameCount - 1)
		{
			m_state = AnimationState::Idle;
			m_currentFrame = 0;
			m_elapsedTime = 0;
			break;
		}
		if (m_state == AnimationState::Death && lastFrame == frameCount -1)
		{
			m_currentFrame = frameCount - 1;
			break;
		}
	}
}