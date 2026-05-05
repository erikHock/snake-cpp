#pragma once

#include <glm/glm.hpp>
#include <deque>

#include "snake_data.h"

class Snake
{

public:

    void move(SnakeData::EMoveDirection direction);
    void updateHeadPos();
    glm::vec2 getHeadXy() const;
    glm::vec2 getPrevHeadXy() const;
    void setCanGrow(bool canGrow);
    void grow();
    void reset();
    std::deque<SnakeData::BodyCoords> getBodyPositions() const { return m_bodyPositions; };

private:
    std::deque<SnakeData::BodyCoords> m_bodyPositions{};
    bool m_isGrowing{ false };          
    float m_stepLength{ 1.0f };
    int m_headX{ 0 };
    int m_headY{ 0 };
    int m_prevHeadPosX{ 0 };
    int m_prevHeadPosY{ 0 };
};