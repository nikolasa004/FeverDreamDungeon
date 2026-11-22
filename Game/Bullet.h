#pragma once

struct Bullet
{
	float x = 0;
	float y = 0;
	float dx = 0;
	float dy = 0;
	float speed = 15.0f;
	float radius = 0.08f;
	bool alive = true;
	
	void Move(float deltaTime)
	{
		x += dx * speed * deltaTime;
		y += dy * speed * deltaTime;
	}
};