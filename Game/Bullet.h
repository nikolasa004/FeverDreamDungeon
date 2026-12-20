#pragma once

struct Bullet
{
    float x = 0.0f;
    float y = 0.0f;

    float dx = 0.0f;
    float dy = 0.0f;

    float speed = 15.0f;
    float radius = 0.08f;
    bool alive = true;

    float height = 1.6f;
    float dHeight = 0.0f;
    bool is3D = false;

    float distanceTraveled = 0.0f;

    void Move(float deltaTime)
    {
        float step = speed * deltaTime;

        x += dx * step;
        y += dy * step;
        height += dHeight * step;

        distanceTraveled += step;
    }
};
