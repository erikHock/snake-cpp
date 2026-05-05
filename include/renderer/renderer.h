#pragma once

#include <memory>

#include "shaders/shader.h"
#include "camera.h"
#include "light.h"
#include "vertex_array_object.h"
#include "vertex_buffer_object.h"
#include "texture.h"
#include "snake.h"

class ResourceManager;

class Renderer
{

public:

	Renderer() {};
	~Renderer();

	void init(ResourceManager& resources);
	void begin();
	void draw(const Snake& snake, glm::vec2 food, float& time);
	void end();

private:
	std::unique_ptr<Texture> m_diffSnakeBody;
	std::unique_ptr<Texture> m_specSnakeBody;
	std::unique_ptr<VertexArrayObject> m_snakeVao;
	std::unique_ptr<VertexArrayObject> m_foodVao;
	std::unique_ptr<VertexBufferObject> m_vbo;

	std::unique_ptr<Light::Directional> m_light;
	std::unique_ptr<Light::Point> m_pointLight;

	std::unique_ptr<Camera> m_camera;
	std::shared_ptr<Shader> m_forward;
	std::shared_ptr<Shader> m_food;
};
