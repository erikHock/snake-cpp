#pragma once

#include <memory>

class Shader;

class ResourceManager
{
public:
	ResourceManager() = default;
	~ResourceManager() = default;

	void unloadTexture(unsigned char* data);
	unsigned char* loadTexture(const char* filepath, int& width, int& height, int& nrChannels);

	std::shared_ptr<Shader> loadShader(const char* vertexPath, const char* fragmentPath);

private:
	
};
