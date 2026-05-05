#pragma once

#include "imgui.h"
#include <functional>
struct GLFWwindow;

class Gui
{
public:
	Gui();
	~Gui();


	void init(GLFWwindow* window);
	void beginFrame();
	void endFrame();
	void gameOver();

	std::function<void()> onRestartClicked;

	ImGuiWindowFlags window_flags{};
};