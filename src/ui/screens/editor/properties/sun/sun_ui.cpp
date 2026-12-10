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
            auto value = core->config.getSky().sunEnabled;

            if (ImGui::Checkbox(
                "Sun Enabled",
                &value
            ))
                core->config.editSky().sunEnabled = value;
        }

        { // Sun Color
            auto value = core->config.getSky().sunColor;

            if (ImGui::ColorEdit3(
                "Sun Color",
                value.data()
            ))
                core->config.editSky().sunColor = value;
        }

        { // Sun Azimuth
            auto value = core->config.getSky().sunAzimuth;

            if (ImGui::SliderAngle(
                "Sun Azimuth",
                &value,
                -180.0f,
                180.0f
            ))
                core->config.editSky().sunAzimuth = value;
        }

        { // Sun Elevation
            auto value = core->config.getSky().sunElevation;

            if (ImGui::SliderAngle(
                "Sun Elevation",
                &value,
                -90.0f,
                90.0f
            ))
                core->config.editSky().sunElevation = value;
        }

        { // Sun Intensity
            auto value = core->config.getSky().sunIntensity;

            if (ImGui::DragFloat(
                "Sun Intensity",
                &value,
                0.05f,
                0.0f,
                10.0f
            ))
                core->config.editSky().sunIntensity = value;
        }

        { // Sun Glare
            auto value = core->config.getSky().sunGlare;

            if (ImGui::DragFloat(
                "Sun Glare",
                &value,
                0.05f,
                0.0f,
                10.0f
            ))
                core->config.editSky().sunGlare = value;
        }

        { // Sun Size
            auto value = core->config.getSky().sunSize;

            if (ImGui::DragFloat(
                "Sun Size",
                &value,
                0.05f,
                0.0f,
                100.0f
            ))
                core->config.editSky().sunSize = value;

            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("Angular radius in degrees.");
        }

    }
}