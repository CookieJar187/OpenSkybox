#include "sun_ui.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

SunUi::SunUi(
    Core &core
) : core(&core) {}

void SunUi::build()
{
    if (ImGui::CollapsingHeader("Sun"))
    {
        { // Sun Enabled
            auto value = core->config.getProperties().sunEnabled;

            if (ImGui::Checkbox(
                "Sun Enabled",
                &value
            ))
                core->config.editProperties().sunEnabled = value;
        }

        { // Sun Color
            auto value = core->config.getProperties().sunColor;

            if (ImGui::ColorEdit3(
                "Sun Color",
                value.data()
            ))
                core->config.editProperties().sunColor = value;
        }

        { // Sun Azimuth
            auto value = core->config.getProperties().sunAzimuth;

            if (ImGui::SliderAngle(
                "Sun Azimuth",
                &value,
                -180.0f,
                180.0f
            ))
                core->config.editProperties().sunAzimuth = value;
        }

        { // Sun Elevation
            auto value = core->config.getProperties().sunElevation;

            if (ImGui::SliderAngle(
                "Sun Elevation",
                &value,
                -90.0f,
                90.0f
            ))
                core->config.editProperties().sunElevation = value;
        }

        { // Sun Intensity
            auto value = core->config.getProperties().sunIntensity;

            if (ImGui::DragFloat(
                "Sun Intensity",
                &value,
                0.05f,
                0.0f,
                10.0f
            ))
                core->config.editProperties().sunIntensity = value;
        }

        { // Sun Glare
            auto value = core->config.getProperties().sunGlare;

            if (ImGui::DragFloat(
                "Sun Glare",
                &value,
                0.05f,
                0.0f,
                10.0f
            ))
                core->config.editProperties().sunGlare = value;
        }

        { // Sun Size
            auto value = core->config.getProperties().sunSize;

            if (ImGui::DragFloat(
                "Sun Size",
                &value,
                0.05f,
                0.0f,
                100.0f
            ))
                core->config.editProperties().sunSize = value;

            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("Angular radius in degrees.");
        }

    }
}