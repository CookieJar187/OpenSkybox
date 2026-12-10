#include "camera_settings.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

CameraSettingsUi::CameraSettingsUi(Core &core)
: core(&core) {}

void CameraSettingsUi::build()
{
    ImGui::Begin("Camera Settings");

    { // Field of View
        auto value = core->config.getEditor().fov;

        if (ImGui::DragFloat(
            "Field of View",
            &value,
            0.5f,
            30.0f,
            130.0f
        ))
            core->config.editEditor().fov = value;
    }

    { // Mouse Sensitivity
        auto value = core->config.getEditor().mouseSensitivity;

        if (ImGui::DragFloat(
            "Mouse Sensitivity",
            &value,
            0.005f,
            0.05f,
            1.5f
        ))
            core->config.editEditor().mouseSensitivity = value;
    }

    ImGui::End();
}