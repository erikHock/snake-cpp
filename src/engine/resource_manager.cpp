#include "resource_manager.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <iostream>
#include <memory>

#include "shaders/shader.h"

void ResourceManager::unloadTexture(unsigned char* data)
{
    stbi_image_free(data); 
}

unsigned char* ResourceManager::loadTexture(const char* filepath, int& width, int& height, int& nrChannels)
{
    unsigned char* data = stbi_load(filepath, &width, &height, &nrChannels, 0);

    if (!data)
    {
        std::cout << "Resource Manager : Failed to load texture : " << filepath << "\n";
        return nullptr;
    }
    
    return data;
}

std::shared_ptr<Shader> ResourceManager::loadShader(const char* vertexPath, const char* fragmentPath)
{
    return std::make_shared<Shader>(vertexPath, fragmentPath);
};