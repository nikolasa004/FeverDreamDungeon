#pragma once

#include <array>

enum class AnimationState
{
	Idle,
	Walk,
	Run,
	Grab,
	Attack,
	Death
};

class Animator
{
private:
	std::array<int, 6> m_frameCounts = { 5, 5, 5, 5, 5, 5 };
	int m_currentFrame = 0;
	float m_elapsedTime = 0.0f;
	AnimationState m_state = AnimationState::Idle;

	float getFrameDuration() const
	{
		switch (m_state)
		{
		case AnimationState::Idle:
			return 0.3f;
		case AnimationState::Walk:
			return 0.15f;
		case AnimationState::Run:
			return 0.1f;
		case AnimationState::Grab:
			return 0.1f;
		case AnimationState::Attack:
			return 0.1f;
		case AnimationState::Death:
			return 0.15f;
		default:
			return 0.15f;
		}
	}
public:
	Animator() = default;
	Animator(int frameCount) : m_frameCounts(frameCount)
	{
		m_frameCounts.fill(frameCount);
	}
	Animator(std::array<int, 6> frameCounts) : m_frameCounts(frameCounts) {};

	void update(AnimationState state, float deltaTime);

	AnimationState getState() const
	{
		return m_state;
	}
	int getCurrentFrame() const
	{
		return m_currentFrame;
	}
};