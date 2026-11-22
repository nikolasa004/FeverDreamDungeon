#pragma once

#include "external/miniaudio.h"
#include "AudioSystem.h"
#include <stdexcept>

class AudioSource
{
private:
    ma_sound m_sound{};

public:
    AudioSource(AudioSystem& audio, const char* path)
    {
        ma_uint32 flags = MA_SOUND_FLAG_DECODE | MA_SOUND_FLAG_NO_SPATIALIZATION;

        if (ma_sound_init_from_file(&audio.getEngine(), path, flags, nullptr, nullptr, &m_sound) != MA_SUCCESS)
        {
            throw std::runtime_error(std::string("Cannot load audio: ") + path);
        }
    }

    ~AudioSource()
    {
        ma_sound_uninit(&m_sound);
    }

    AudioSource(const AudioSource&) = delete;
    AudioSource& operator=(const AudioSource&) = delete;

    void play()
    {
        ma_sound_stop(&m_sound);
        ma_sound_seek_to_pcm_frame(&m_sound, 0);
        ma_sound_start(&m_sound);
    }

    void stop()
    {
        ma_sound_stop(&m_sound);
    }

    void setVolume(float volume)
    {
        ma_sound_set_volume(&m_sound, volume);
    }

    void setLooping(bool looping)
    {
        ma_sound_set_looping(&m_sound, looping ? MA_TRUE : MA_FALSE);
    }

    bool isPlaying() const
    {
        return ma_sound_is_playing(&m_sound) == MA_TRUE;
    }
};