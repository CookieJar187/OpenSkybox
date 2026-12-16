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
            core->config.getProperties().atmosphereTypes[core->config.getProperties().currentAtmosphereType]
        ))
        {
            for (int n = 0; n < IM_ARRAYSIZE(core->config.getProperties().atmosphereTypes); n++)
            {
                bool is_selected = (core->config.getProperties().currentAtmosphereType == n);
                
                if (ImGui::Selectable(core->config.getProperties().atmosphereTypes[n], is_selected))
                {
                    core->config.editProperties().currentAtmosphereType = n;
                }
                if (is_selected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }

            ImGui::EndCombo();
        }

        switch (core->config.getProperties().currentAtmosphereType)
        {
            case 0: // Solid Color

                { // Color
                    auto value = core->config.getProperties().solid.color;

                    if (ImGui::ColorEdit3(
                        "Color",
                        value.data()
                    ))
                        core->config.editProperties().solid.color = value;
                }

                break;

            case 1: // Two-Color Gradient

                { // Zenith
                    auto value = core->config.getProperties().twoColor.zenith;

                    if (ImGui::ColorEdit3(
                        "Zenith",
                        value.data()
                    ))
                        core->config.editProperties().twoColor.zenith = value;
                }

                { // Nadir
                    auto value = core->config.getProperties().twoColor.nadir;

                    if (ImGui::ColorEdit3(
                        "Nadir",
                        value.data()
                    ))
                        core->config.editProperties().twoColor.nadir = value;
                }

                { // Transition Position
                    auto value = core->config.getProperties().twoColor.transition.position;

                    if (ImGui::DragFloat(
                        "Transition Position",
                        &value,
                        0.005f,
                        core->config.getProperties().gradientTransition.minPosition,
                        core->config.getProperties().gradientTransition.maxPosition
                    ))
                        core->config.editProperties().twoColor.transition.position = value;
                }

                { // Transition Width
                    auto value = core->config.getProperties().twoColor.transition.width;

                    if (ImGui::DragFloat(
                        "Transition Width",
                        &value,
                        0.005f,
                        core->config.getProperties().gradientTransition.minWidth,
                        core->config.getProperties().gradientTransition.maxWidth
                    ))
                        core->config.editProperties().twoColor.transition.width = value;
                }

                break;

            case 2: // Three-Color Gradient

                { // Zenith
                    auto value = core->config.getProperties().threeColor.zenith;

                    if (ImGui::ColorEdit3(
                        "Zenith",
                        value.data()
                    ))
                        core->config.editProperties().threeColor.zenith = value;
                }

                { // Horizon
                    auto value = core->config.getProperties().threeColor.horizon;

                    if (ImGui::ColorEdit3(
                        "Horizon",
                        value.data()
                    ))
                        core->config.editProperties().threeColor.horizon = value;
                }

                { // Nadir
                    auto value = core->config.getProperties().threeColor.nadir;

                    if (ImGui::ColorEdit3(
                        "Nadir",
                        value.data()
                    ))
                        core->config.editProperties().threeColor.nadir = value;
                }

                { // Upper Transition Position
                    auto value = core->config.getProperties().threeColor.upperTransition.position;

                    if (ImGui::DragFloat(
                        "Upper Transition Position",
                        &value,
                        0.005f,
                        core->config.getProperties().gradientTransition.minPosition,
                        core->config.getProperties().gradientTransition.maxPosition
                    ))
                        core->config.editProperties().threeColor.upperTransition.position = value;
                }

                { // Upper Transition Width
                    auto value = core->config.getProperties().threeColor.upperTransition.width;

                    if (ImGui::DragFloat(
                        "Upper Transition Width",
                        &value,
                        0.005f,
                        core->config.getProperties().gradientTransition.minWidth,
                        core->config.getProperties().gradientTransition.maxWidth
                    ))
                        core->config.editProperties().threeColor.upperTransition.width = value;
                }

                { // Lower Transition Position
                    auto value = core->config.getProperties().threeColor.lowerTransition.position;

                    if (ImGui::DragFloat(
                        "Lower Transition Position",
                        &value,
                        0.005f,
                        core->config.getProperties().gradientTransition.minPosition,
                        core->config.getProperties().gradientTransition.maxPosition
                    ))
                        core->config.editProperties().threeColor.lowerTransition.position = value;
                }

                { // Lower Transition Width
                    auto value = core->config.getProperties().threeColor.lowerTransition.width;

                    if (ImGui::DragFloat(
                        "Lower Transition Width",
                        &value,
                        0.005f,
                        core->config.getProperties().gradientTransition.minWidth,
                        core->config.getProperties().gradientTransition.maxWidth
                    ))
                        core->config.editProperties().threeColor.lowerTransition.width = value;
                }

                break;
        }
    }
}