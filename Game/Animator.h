#pragma once

enum class AnimationState
{
	Idle,
	Walk,
	Run,
	Grab,
	Attack
};

class Animator
{
private:
	int m_frameCount = 5;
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
		default:
			return 0.15f;
		}
	}
public:
	Animator() = default;
	Animator(int frameCount) : m_frameCount(frameCount){}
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