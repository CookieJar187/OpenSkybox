#include "atmosphere_ui.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

AtmosphereUi::AtmosphereUi(Core &core)
: core(&core) {}

void AtmosphereUi::build()
{
    if (ImGui::CollapsingHeader("Atmosphere"))
    {
        if (ImGui::BeginCombo(
            "Atmosphere Type",
            core->config.getSky().atmosphereTypes[core->config.getSky().currentAtmosphereType]
        ))
        {
            for (int n = 0; n < IM_ARRAYSIZE(core->config.getSky().atmosphereTypes); n++)
            {
                bool is_selected = (core->config.getSky().currentAtmosphereType == n);
                
                if (ImGui::Selectable(core->config.getSky().atmosphereTypes[n], is_selected))
                {
                    core->config.editSky().currentAtmosphereType = n;
                }
                if (is_selected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }

            ImGui::EndCombo();
        }

        switch (core->config.getSky().currentAtmosphereType)
        {
            case 0: // Solid Color

                { // Color
                    auto value = core->config.getSky().solid.color;

                    if (ImGui::ColorEdit3(
                        "Color",
                        value.data()
                    ))
                        core->config.editSky().solid.color = value;
                }

                break;

            case 1: // Two-Color Gradient

                { // Zenith
                    auto value = core->config.getSky().twoColor.zenith;

                    if (ImGui::ColorEdit3(
                        "Zenith",
                        value.data()
                    ))
                        core->config.editSky().twoColor.zenith = value;
                }

                { // Nadir
                    auto value = core->config.getSky().twoColor.nadir;

                    if (ImGui::ColorEdit3(
                        "Nadir",
                        value.data()
                    ))
                        core->config.editSky().twoColor.nadir = value;
                }

                { // Transition Position
                    auto value = core->config.getSky().twoColor.transition.position;

                    if (ImGui::DragFloat(
                        "Transition Position",
                        &value,
                        0.005f,
                        core->config.getSky().gradientTransition.minPosition,
                        core->config.getSky().gradientTransition.maxPosition
                    ))
                        core->config.editSky().twoColor.transition.position = value;
                }

                { // Transition Width
                    auto value = core->config.getSky().twoColor.transition.width;

                    if (ImGui::DragFloat(
                        "Transition Width",
                        &value,
                        0.005f,
                        core->config.getSky().gradientTransition.minWidth,
                        core->config.getSky().gradientTransition.maxWidth
                    ))
                        core->config.editSky().twoColor.transition.width = value;
                }

                break;

            case 2: // Three-Color Gradient

                { // Zenith
                    auto value = core->config.getSky().threeColor.zenith;

                    if (ImGui::ColorEdit3(
                        "Zenith",
                        value.data()
                    ))
                        core->config.editSky().threeColor.zenith = value;
                }

                { // Horizon
                    auto value = core->config.getSky().threeColor.horizon;

                    if (ImGui::ColorEdit3(
                        "Horizon",
                        value.data()
                    ))
                        core->config.editSky().threeColor.horizon = value;
                }

                { // Nadir
                    auto value = core->config.getSky().threeColor.nadir;

                    if (ImGui::ColorEdit3(
                        "Nadir",
                        value.data()
                    ))
                        core->config.editSky().threeColor.nadir = value;
                }

                { // Upper Transition Position
                    auto value = core->config.getSky().threeColor.upperTransition.position;

                    if (ImGui::DragFloat(
                        "Upper Transition Position",
                        &value,
                        0.005f,
                        core->config.getSky().gradientTransition.minPosition,
                        core->config.getSky().gradientTransition.maxPosition
                    ))
                        core->config.editSky().threeColor.upperTransition.position = value;
                }

                { // Upper Transition Width
                    auto value = core->config.getSky().threeColor.upperTransition.width;

                    if (ImGui::DragFloat(
                        "Upper Transition Width",
                        &value,
                        0.005f,
                        core->config.getSky().gradientTransition.minWidth,
                        core->config.getSky().gradientTransition.maxWidth
                    ))
                        core->config.editSky().threeColor.upperTransition.width = value;
                }

                { // Lower Transition Position
                    auto value = core->config.getSky().threeColor.lowerTransition.position;

                    if (ImGui::DragFloat(
                        "Lower Transition Position",
                        &value,
                        0.005f,
                        core->config.getSky().gradientTransition.minPosition,
                        core->config.getSky().gradientTransition.maxPosition
                    ))
                        core->config.editSky().threeColor.lowerTransition.position = value;
                }

                { // Lower Transition Width
                    auto value = core->config.getSky().threeColor.lowerTransition.width;

                    if (ImGui::DragFloat(
                        "Lower Transition Width",
                        &value,
                        0.005f,
                        core->config.getSky().gradientTransition.minWidth,
                        core->config.getSky().gradientTransition.maxWidth
                    ))
                        core->config.editSky().threeColor.lowerTransition.width = value;
                }

                break;
        }
    }
}