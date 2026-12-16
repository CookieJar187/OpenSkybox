#include "file_menu_bar_ui.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

FileMenuBarUi::FileMenuBarUi(
    Core &core,
    bool *propertiesOpen,
    bool *preferencesOpen
) :
    core(&core),
    propertiesOpen(propertiesOpen),
    preferencesOpen(preferencesOpen)
{}

void FileMenuBarUi::build()
{
    if (ImGui::BeginMainMenuBar()) {

        if (ImGui::BeginMenu("File")) {

            if (ImGui::MenuItem("New", "Ctrl+N")) {
                // Handle New file
            }
            if (ImGui::MenuItem("Open", "Ctrl+O")) {
                // Handle Open file
            }
            if (ImGui::MenuItem("Save", "Ctrl+S")) {
                // Handle Save file
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Export", "Ctrl+E")) {
                core->state.setState(StateType::Export);
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Alt+F4")) {
                core->state.setState(StateType::Exit);
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View")) {

            if (ImGui::MenuItem("Properties", "Ctrl+Shift+P"))
            {
                if (*propertiesOpen)
                    *propertiesOpen = false;
                else
                    *propertiesOpen = true;
            }
            if (ImGui::MenuItem("Preferences", "Ctrl+Shift+L"))
            {
                if (*preferencesOpen)
                    *preferencesOpen = false;
                else
                    *preferencesOpen = true;
            }
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }
}