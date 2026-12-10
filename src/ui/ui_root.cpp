#include "ui_root.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

UiRoot::UiRoot(
    GLFWwindow *window,
    Core &core
)
: core(&core)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    io.Fonts->AddFontFromFileTTF("src/assets/Roboto-Regular.ttf", 14.0f);

    ImGui::StyleColorsLight();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

UiRoot::~UiRoot()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void UiRoot::build()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    switch (core->state.getState())
    {
    case (StateType::MainMenu):
        mainMenuUi.build();
        break;

    case (StateType::Editor):
        editorUi.build();
        break;

    case (StateType::Export):
        exportUi.build();
        break;
    
    default:
        std::cout << "UiRoot: unsupported state type\n";
        break;
    }
}

void UiRoot::draw()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}