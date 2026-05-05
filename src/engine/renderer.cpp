#include "renderer.h"

#include<memory>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include "resource_manager.h"
#include "vertex_array_object.h"
#include "vertex_buffer_object.h"
#include "primitives.h"
#include "shaders/shader.h"
#include "light.h"
#include "texture.h"
#include "camera.h"

#include "snake.h"

Renderer::~Renderer()
{
    m_diffSnakeBody->unbind();
    m_specSnakeBody->unbind();

    m_forward->clean();
    m_food->clean();

    m_vbo->unbind();
    m_snakeVao->unbind();
}

void Renderer::init(ResourceManager& resources)
{
    // Snake //
    m_snakeVao = std::make_unique<VertexArrayObject>();
    m_vbo = std::make_unique<VertexBufferObject>();
    m_snakeVao->bind();
    m_vbo->setData(std::size(Primitives::cube), Primitives::cube, false);

    m_snakeVao->setAttributePointer(0, 3, GL_FLOAT, GL_FALSE, 8, 0);
    m_snakeVao->setAttributePointer(1, 3, GL_FLOAT, GL_FALSE, 8, 3);
    m_snakeVao->setAttributePointer(2, 2, GL_FLOAT, GL_FALSE, 8, 6);

    // Textures //
    m_diffSnakeBody = std::make_unique<Texture>();
    m_diffSnakeBody->bind(0);
    int width, height, channels;
    unsigned char* data = resources.loadTexture("resources/textures/body_diff.jpg", width, height, channels);
    m_diffSnakeBody->setTexture(width, height, data, false);
    resources.unloadTexture(data);
    
    m_specSnakeBody = std::make_unique<Texture>();
    m_specSnakeBody->bind(1);
    data = resources.loadTexture("resources/textures/body_spec.jpg", width, height, channels);
    m_specSnakeBody->setTexture(width, height, data, false);
    resources.unloadTexture(data);

    // Shaders //
    m_forward = resources.loadShader("resources/shaders/multiple_lights.vs", "resources/shaders/multiple_lights.fs");
    m_food = resources.loadShader("resources/shaders/light_box.vs", "resources/shaders/light_box.fs");
    
    m_forward->use();
    m_forward->setInt("material.diffuse", 0);
    m_forward->setInt("material.specular", 1);
    m_forward->setFloat("material.shininess", 32.0f);

    glEnable(GL_DEPTH_TEST);

    // Lights //
    m_light = make_unique<Light::Directional>(m_forward);
    m_pointLight = make_unique<Light::Point>(m_forward, 0);

    // Camera //
    m_camera = std::make_unique<Camera>(glm::vec3(0.0f, 0.0f, 10.0f), glm::vec3(0.0f, 1.0f, 0.0f), -90.0f, 0.0f);
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 800.0f, 0.1f, 100.0f);
    m_forward->setMat4("projection", projection);

    // Food //
    m_foodVao = std::make_unique<VertexArrayObject>();
    m_foodVao->bind();
    m_vbo->bind();
    m_foodVao->setAttributePointer(0, 3, GL_FLOAT, GL_FALSE, 8, 0);
    
    m_food->use();
    m_food->setMat4("projection", projection);
    m_food->setVec3("color", glm::vec3(255.0f, 255.0f, 0.0f));
};

void Renderer::begin()
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
};

void Renderer::draw(const Snake& snake, glm::vec2 food, float& time)
{
    glm::mat4 view = m_camera->getViewMatrix();
    glm::mat4 model = glm::mat4(1.0f);
    
    m_food->use();
    m_food->setMat4("view", view);
    m_forward->use();
    m_forward->setVec3("viewPos", m_camera->position);
    m_forward->setMat4("view", view);
    m_forward->setVec3("dirLight.ambient", 0.1f, 0.1f, 0.1f);
    m_forward->setVec3("dirLight.diffuse", 1.0f, 1.0f, 1.0f);
    m_forward->setVec3("dirLight.specular", 0.5f, 0.5f, 0.5f);
    m_light->update();
    
    m_snakeVao->bind();
    model = glm::translate(model, glm::vec3((float)snake.getHeadXy().x, (float)snake.getHeadXy().y, 0.0f));
    m_forward->use();
    m_forward->setMat4("model", model);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    auto bodyPositions = snake.getBodyPositions();
    if (bodyPositions.size() != 0)
    {
        for (int i = 0; i < bodyPositions.size(); i++)
        {
            m_snakeVao->bind();
            glm::mat4 bodyMat = glm::mat4(1.0f);
            bodyMat = glm::translate(bodyMat, glm::vec3((float)bodyPositions[i].x, (float)bodyPositions[i].y, 0.0f));
            
            // size animation
            glm::vec3 scale = glm::vec3(0.95f + 0.08f * glm::abs(glm::sin(1.7f * (i + time))));
            bodyMat = glm::scale(bodyMat, scale);

            m_forward->use();
            m_forward->setMat4("model", bodyMat);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
    }

    m_pointLight->position = glm::vec3(food.x, food.y, 1.0f);
    m_pointLight->update();
    
    m_foodVao->bind();
    glm::mat4 foodModel = glm::mat4(1.0f);
    foodModel = glm::translate(foodModel, glm::vec3(food.x, food.y, 0.0f));
    foodModel = glm::rotate(foodModel, glm::sin(2.0f * time), glm::vec3(0.0f, 1.0f, 0.0f));
    foodModel = glm::scale(foodModel, glm::vec3(0.5f));
    m_food->use();
    m_food->setMat4("model", foodModel);
    glDrawArrays(GL_TRIANGLES, 0, 36);
};

void Renderer::end()
{
};