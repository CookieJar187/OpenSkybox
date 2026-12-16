#include "preferences_ui.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

PreferencesUi::PreferencesUi(
    Core &core,
    bool *preferencesOpen
) :
    core(&core),
    preferencesOpen(preferencesOpen)
{}

void PreferencesUi::build()
{
    ImGui::Begin("Preferences", preferencesOpen);

    if (ImGui::CollapsingHeader("Camera"))
    {
        { // Field of View
            auto value = core->config.getPreferences().fov;

            if (ImGui::DragFloat(
                "Field of View",
                &value,
                0.5f,
                30.0f,
                130.0f
            ))
                core->config.editPreferences().fov = value;
        }

        { // Mouse Sensitivity
            auto value = core->config.getPreferences().mouseSensitivity;

            if (ImGui::DragFloat(
                "Mouse Sensitivity",
                &value,
                0.005f,
                0.05f,
                1.5f
            ))
                core->config.editPreferences().mouseSensitivity = value;
        }
    }

    if (ImGui::CollapsingHeader("Noise Preview"))
    {

    }

    ImGui::End();
}