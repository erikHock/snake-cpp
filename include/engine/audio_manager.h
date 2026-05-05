#pragma once

#include <string>
#include <miniaudio.h>
#include <memory>

class AudioManager
{
public:
	AudioManager();
	~AudioManager();

	void playOnce(const std::string& path);

private:
	std::unique_ptr<ma_engine> m_Engine;

};