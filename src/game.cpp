#include "game.h"

#include <glad.h>
#include <glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <memory>
#include <iostream>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "snake.h"
#include "renderer.h"
#include "snake_data.h"
#include "resource_manager.h"
#include "random.h"
#include "gui.h"
#include "audio_manager.h"

Game::~Game()
{
    glfwTerminate();
};

Game::Game()
{
    m_resources = std::make_shared<ResourceManager>();
    m_renderer = std::make_unique<Renderer>();
    m_snake = std::make_unique<Snake>();
    m_gui = std::make_unique<Gui>();
    m_audioManager = std::make_unique<AudioManager>();

    m_gui->onRestartClicked = std::bind(&Game::restart, this);
}

bool Game::init(const int width,const int height, const char* title)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (m_window == NULL)
    {
        std::cout << "GLFW window creation failed!" << std::endl;
        glfwTerminate();
        return false;
    }

    glfwSetWindowUserPointer(m_window, this);

    glfwMakeContextCurrent(m_window);
    glfwSetFramebufferSizeCallback(m_window, Game::framebuffer_size_callback);
    glfwSetKeyCallback(m_window, Game::key_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "GLAD initialization failed!" << std::endl;
        return false;
    }

    glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    m_gui->init(m_window);

    return true;
};

void Game::postInit()
{
    m_foodPositionXY = getFoodRandomPos();
    m_currentTimerCount = m_timerMaxCount;

    m_renderer->init(*m_resources);
};

void Game::update(float dt)
{
    if (m_currentGameState != GameState::Playing) { return; }

    m_currentTimerCount -= dt;

    if (m_currentTimerCount <= 0.0f)
    {
        m_snake->updateHeadPos();
        m_snake->move(m_currentDirection); 
        m_audioManager->playOnce("resources/sounds/click.wav");
        
        if (isOutOfBoundaries(m_snake->getHeadXy()))
        {
            m_currentGameState = GameState::Gameover;
        };

        if (isOverlapping())
        {
            m_currentGameState = GameState::Gameover;
        }

        if (m_foodPositionXY == m_snake->getHeadXy())
        {
            m_snake->setCanGrow(true);
            m_foodPositionXY = getFoodRandomPos();
        }
        m_snake->grow();
        m_currentTimerCount = m_timerMaxCount;
        m_hasDir = false;
    }

    
};

void Game::run() 
{
    while (!glfwWindowShouldClose(m_window)) 
    {
        // Calculate delta
        float currentFrame = glfwGetTime();
        m_timeDeltaTime = currentFrame - m_timeLastFrame;
        m_timeLastFrame = currentFrame;

        m_gui->beginFrame();
        
        update(m_timeDeltaTime);
        m_renderer->begin();
        m_renderer->draw(*m_snake, m_foodPositionXY, currentFrame);
        m_renderer->end();
        if (m_currentGameState == GameState::Gameover) 
        {
            m_gui->gameOver();
        }
        m_gui->endFrame();

        glfwSwapBuffers(m_window);
        glfwPollEvents();

    }
}
void Game::restart()
{
    m_foodPositionXY = getFoodRandomPos();
    m_currentTimerCount = m_timerMaxCount;
    m_snake->reset();
    m_currentGameState = GameState::Playing;
};

void Game::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
};

void Game::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    using namespace SnakeData;
    Game* game = static_cast<Game*>(glfwGetWindowUserPointer(window));

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (game->m_hasDir) 
    {
        return;
    }

    if (game->m_currentGameState == GameState::Gameover) { return; }

    game->m_previousDirection = game->m_currentDirection;

    if (key == GLFW_KEY_W && action == GLFW_PRESS)
    {
        if (game->m_previousDirection != EMoveDirection::DOWN)
            game->m_currentDirection = EMoveDirection::UP;
    }
    else if (key == GLFW_KEY_S && action == GLFW_PRESS)
    {
        if (game->m_previousDirection != EMoveDirection::UP)
            game->m_currentDirection = EMoveDirection::DOWN;
    }
    else if (key == GLFW_KEY_A && action == GLFW_PRESS)
    {
        if (game->m_previousDirection != EMoveDirection::RIGHT)
            game->m_currentDirection = EMoveDirection::LEFT;
    }
    else if (key == GLFW_KEY_D && action == GLFW_PRESS)
    {
        if (game->m_previousDirection != EMoveDirection::LEFT)
            game->m_currentDirection = EMoveDirection::RIGHT;
    }
    
    game->m_hasDir = true;
}

bool Game::isOutOfBoundaries(glm::vec2 headPos)
{
    if (headPos.x <= -4 || headPos.y <= -4 || headPos.x >= 4 || headPos.y >= 4)
    {
        return true;
    }
    return false;
}

bool Game::isOverlapping()
{
    if (m_snake->getBodyPositions().size() < 2) 
    {
        return false;
    }
    
    const auto& body = m_snake->getBodyPositions();

    for (size_t i = 1; i < body.size(); i++)
    {
        if (m_snake->getHeadXy() == glm::vec2(body[i].x, body[i].y))
        {
            return true;
        }
    }

    return false;
}

glm::vec2 Game::randomXy()
{
    int x = Random::getRng(0, 3);
    int y = Random::getRng(0, 3);

    return glm::vec2(x, y);
}

glm::vec2 Game::getFoodRandomPos()
{
    glm::vec2 newPos;
    bool isColliding;   
    
    do
    {
        isColliding = false;
        newPos = randomXy();

        for (const auto& body : m_snake->getBodyPositions()) {
            if(body.x == newPos.x && body.y == newPos.y)
            {
                isColliding = true;
                break;
            }
        }
    } while (isColliding);

    return newPos;
}
