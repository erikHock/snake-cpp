#include "gui.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <glfw3.h>

Gui::Gui()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
}

Gui::~Gui()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void Gui::init(GLFWwindow* window)
{
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init();

    window_flags = ImGuiWindowFlags_None;
    window_flags |= ImGuiWindowFlags_NoMove;
    window_flags |= ImGuiWindowFlags_NoResize;
    window_flags |= ImGuiWindowFlags_NoDecoration;
    window_flags |= ImGuiWindowFlags_NoBackground;
    window_flags |= ImGuiWindowFlags_NoScrollbar;
    window_flags |= ImGuiWindowFlags_NoTitleBar;
}

void Gui::beginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f)); 
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
}

void Gui::endFrame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Gui::gameOver()
{
    ImGui::Begin("gameover window", NULL, window_flags);
    
    ImVec2 window_size = ImGui::GetWindowSize();

    ImGui::SetWindowFontScale(8.0f);
    ImVec2 text_size = ImGui::CalcTextSize("Game Over");

    ImGui::SetCursorPos(ImVec2(
        (window_size.x - text_size.x) * 0.5f,
        (window_size.y - 400.0f -  text_size.y) * 0.5f
    ));
    ImGui::Text("GAME OVER");

    ImGui::SetWindowFontScale(2.0f);
    ImVec2 buttonSize = ImVec2(150.0f, 100.0f);
    ImGui::SetCursorPos(ImVec2(
        (window_size.x - buttonSize.x) * 0.5f,
        (window_size.y - buttonSize.y) * 0.5f
    ));
    if (ImGui::Button("RETRY", buttonSize)) 
    {
        if (onRestartClicked)
        {
            onRestartClicked();
        }
    };
    ImGui::End();
}
