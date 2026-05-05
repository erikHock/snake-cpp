#pragma once

#include <glm/glm.hpp>
#include <memory>
#include "shaders/shader.h"
#include <iostream>

namespace Light{
    struct Point
    {
        glm::int8 id; 
        glm::vec3 position = glm::vec3(0.0f);
        glm::vec3 ambient = glm::vec3(0.05f);
        glm::vec3 diffuse = glm::vec3(0.8f);
        glm::vec3 specular = glm::vec3(1.0f);
        float constant = 1.0f;
        float linear = 0.09f;
        float quadratic = 0.032f;
        std::shared_ptr<Shader> p_Shader;

        Point(std::shared_ptr<Shader> shader, glm::int8 lightId, glm::vec3 pos = glm::vec3(0.0f)) :
            p_Shader(shader),
            position(pos),
            id(lightId)
        {
            p_Shader->use();
            p_Shader->setVec3("pointLights[" + std::to_string(id) + "].ambient", 0.05f, 0.05f, 0.05f);
            p_Shader->setVec3("pointLights[" + std::to_string(id) + "].diffuse", 0.8f, 0.8f, 0.8f);
            p_Shader->setVec3("pointLights[" + std::to_string(id) + "].specular", 1.0f, 1.0f, 1.0f);
            p_Shader->setFloat("pointLights[" + std::to_string(id) + "].constant", 1.0f);
            p_Shader->setFloat("pointLights[" + std::to_string(id) + "].linear", 0.09f);
            p_Shader->setFloat("pointLights[" + std::to_string(id) + "].quadratic", 0.032f);
        }
        void update()
        {
            p_Shader->use();
            p_Shader->setVec3("pointLights[" + std::to_string(id) + "].position", position);
        }
    };

    struct Directional
    {
        glm::vec3 direction = glm::vec3(0.0f);
        glm::vec3 ambient = glm::vec3(0.05f);
        glm::vec3 diffuse = glm::vec3(0.8f);
        glm::vec3 specular = glm::vec3(1.0f);
        std::shared_ptr<Shader> p_Shader;

        Directional(std::shared_ptr<Shader> shader, glm::vec3 dir = glm::vec3(-0.2f, -1.0f, -0.3f)) :
            p_Shader(shader),
            direction(dir)
        {
            p_Shader->use();
            p_Shader->setVec3("dirLight.ambient", 0.05f, 0.05f, 0.05f);
            p_Shader->setVec3("dirLight.diffuse", 0.4f, 0.4f, 0.4f);
            p_Shader->setVec3("dirLight.specular", 0.5f, 0.5f, 0.5f);
        }

        void update()
        {
            p_Shader->use();
            p_Shader->setVec3("dirLight.direction", direction);
        }
    };

     struct Spot
    {
        glm::vec3 position = glm::vec3(0.0f);
        glm::vec3 direction = glm::vec3(0.0f);
        glm::vec3 ambient = glm::vec3(0.05f);
        glm::vec3 diffuse = glm::vec3(0.8f);
        glm::vec3 specular = glm::vec3(1.0f);
        float constant = 1.0f;
        float linear = 0.09f;
        float quadratic = 0.032f;
        float cutoff = glm::cos(glm::radians(12.5f));
        float outerCutoff = glm::cos(glm::radians(15.0f));
        std::shared_ptr<Shader> p_Shader;

        Spot(std::shared_ptr<Shader> shader, glm::vec3 pos = glm::vec3(-0.2f, -1.0f, -0.3f), glm::vec3 dir = glm::vec3(0.0f, 0.0f, -1.0f)) :
            p_Shader(shader),
            position(pos),
            direction(dir)
        {
            p_Shader->use();
            p_Shader->setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
            p_Shader->setVec3("spotLight.diffuse", 1.0f, 1.0f, 1.0f); 
            p_Shader->setVec3("spotLight.specular", 1.0f, 1.0f, 1.0f);
            p_Shader->setFloat("spotLight.constant", 1.0f);
            p_Shader->setFloat("spotLight.linear", 0.09f);
            p_Shader->setFloat("spotLight.quadratic", 0.032f);
            p_Shader->setFloat("spotLight.cutOff", glm::cos(glm::radians(12.5f)));
            p_Shader->setFloat("spotLight.outerCutOff", glm::cos(glm::radians(15.0f)));    
        }

        void update(){
            p_Shader->use();
            p_Shader->setVec3("spotLight.position", position);
            p_Shader->setVec3("spotLight.direction", direction);
        }

    };
}