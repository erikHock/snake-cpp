#pragma once

#include <glm/glm.hpp>
#include <memory>

#include "snake_data.h"
#include "resource_manager.h"

class Snake;
struct GLFWwindow;
class Renderer;
class Gui;
class AudioManager;


enum GameState 
{
	Playing,
	Gameover
};

class Game
{

public:
	Game();
	~Game();

	bool init(const int width, const int height, const char* title);
	void postInit();
	void run();
	void restart();

private:
	void update(float dt);

	GLFWwindow* m_window{};
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);

	float m_timeDeltaTime{ 0.0f };
	float m_timeLastFrame{ 0.0f };

	std::unique_ptr<AudioManager> m_audioManager;
	std::unique_ptr<Gui> m_gui;
	std::unique_ptr<Renderer> m_renderer;
	std::unique_ptr<Snake> m_snake;
	std::shared_ptr<ResourceManager> m_resources;

	GameState m_currentGameState{ GameState::Playing };
	
	bool m_hasDir{ false };
	bool isOutOfBoundaries(glm::vec2 headPos);
	bool isOverlapping();
	glm::vec2 randomXy();
	glm::vec2 getFoodRandomPos();
	glm::vec2 m_foodPositionXY{};
	float m_currentTimerCount{ 0.0f };
	float m_timerMaxCount{ 1.0 };
	SnakeData::EMoveDirection m_previousDirection{ SnakeData::EMoveDirection::LEFT };
	SnakeData::EMoveDirection m_currentDirection{ SnakeData::EMoveDirection::UP};
};
