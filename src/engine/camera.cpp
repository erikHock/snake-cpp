#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>


Camera::Camera(glm::vec3 pos, glm::vec3 up, float yaw, float pitch)
    :   forward(glm::vec3(0.0f, 0.0f, -1.0f)), 
        position(pos),
        worldUp(up),
        yaw(yaw),
        pitch(pitch)
{
    updateCameraVectors();
}

Camera::Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw, float pitch)
    :   forward(glm::vec3(0.0f, 0.0f, -1.0f)),
        position(glm::vec3(posX, posY, posZ)),
        worldUp(glm::vec3(upX, upY, upZ)),
        yaw(yaw),
        pitch(pitch)
{
    updateCameraVectors();
}

// returns the view matrix calculated using Euler Angles and the LookAt Matrix
glm::mat4 Camera::getViewMatrix()
{
    return glm::lookAt(position, position + forward, up);
}

void Camera::updateCameraVectors()
{
    // calculate the new Front vector
    glm::vec3 forward;
    forward.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    forward.y = sin(glm::radians(pitch));
    forward.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    forward = glm::normalize(forward);
    
    right = glm::normalize(glm::cross(forward, worldUp));  
    up    = glm::normalize(glm::cross(right, forward));
}
