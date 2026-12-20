#pragma once

#include "external/miniaudio.h"
#include <stdexcept>

enum class AudioEvent
{
    EnemyHit,
    WallHit,
    EnemyAlert,
    EnemySwing,
    PlayerHit,
    EnemyDeath,
    TransitionDistortion,
    TransitionEye
};

class AudioSystem
{
private:
    ma_engine m_engine{};

public:
    AudioSystem()
    {
        if (ma_engine_init(nullptr, &m_engine) != MA_SUCCESS)
        {
            throw std::runtime_error("Audio initialization failed!");
        }
    }

    ~AudioSystem()
    {
        ma_engine_uninit(&m_engine);
    }

    AudioSystem(const AudioSystem&) = delete;
    AudioSystem& operator=(const AudioSystem&) = delete;

    ma_engine& getEngine()
    {
        return m_engine;
    }

    void playOneShot(const char* path)
    {
        if (ma_engine_play_sound(&m_engine, path, nullptr) != MA_SUCCESS)
        {
            throw std::runtime_error(std::string("Cannot play audio: ") + path);
        }
    }
};