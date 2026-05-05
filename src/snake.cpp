#include "snake.h"

#include <glm/glm.hpp>
#include <deque>

#include "snake_data.h"

void Snake::move(SnakeData::EMoveDirection direction) 
{
    using namespace SnakeData;

    switch (direction)
    {
    case UP:
        m_headY += m_stepLength;
        break;
    case DOWN:
        m_headY -= m_stepLength;
        break;
    case LEFT:
        m_headX -= m_stepLength;
        break;
    case RIGHT:
        m_headX += m_stepLength;
        break;
    default:
        break;
    }
};

void Snake::grow() 
{
    SnakeData::BodyCoords neck{ m_prevHeadPosX, m_prevHeadPosY };
    m_bodyPositions.push_back(neck);

    if (m_bodyPositions.size() != 0)
    {
        if (!m_isGrowing)
        {
            m_bodyPositions.pop_front();
        }
        else {
            m_isGrowing = false;
        }
    }
};

void Snake::reset()
{
    m_isGrowing = false;
    m_headX = 0;
    m_headY = 0;
    m_prevHeadPosX = 0;
    m_prevHeadPosY = 0;
    m_bodyPositions.clear(); 
};

void Snake::setCanGrow(bool isGrowing) 
{
    this->m_isGrowing = isGrowing;
};

void Snake::updateHeadPos()
{
    m_prevHeadPosY = m_headY;
    m_prevHeadPosX = m_headX;
};

glm::vec2 Snake::getHeadXy() const
{
    return glm::vec2((float)m_headX, (float)m_headY);
};

glm::vec2 Snake::getPrevHeadXy() const
{
    return glm::vec2((float)m_prevHeadPosX, (float)m_prevHeadPosY);
};