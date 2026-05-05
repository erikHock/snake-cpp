#include "audio_manager.h"

#include <string>
#include <iostream>
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>

AudioManager::AudioManager()
{
	m_Engine = std::make_unique<ma_engine>();

	ma_result result = ma_engine_init(NULL, m_Engine.get());
	if (result != MA_SUCCESS)
	{
		std::cout << "Audio engine : " + result << std::endl;
	}
}

AudioManager::~AudioManager()
{
	if (m_Engine)
	{
		ma_engine_uninit(m_Engine.get());
	}
}

void AudioManager::playOnce(const std::string& path)
{
	ma_engine_play_sound(m_Engine.get(), path.c_str(), NULL);
	
};
