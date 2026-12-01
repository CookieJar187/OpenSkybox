#include "editor_elements.hpp"

EditorElements::PropertiesUiElement::CloudsUi::CloudsUi(
    State *state,
    Config *config
) : state(state), config(config)
{

}

void EditorElements::PropertiesUiElement::CloudsUi::build()
{
    if (ImGui::CollapsingHeader("Clouds"))
    {
        { // Clouds Enabled
            auto value = config->getSky().cloudsEnabled;

            if (ImGui::Checkbox(
                "Clouds Enabled",
                &value
            ))
                config->editSky().cloudsEnabled = value;
        }

        { // Add Cloud Layer
            if (ImGui::Button("[ + Add Layer ]"))
            {
                config->editSky().cloudLayers.emplace_back();
                std::cout << "new cloud layer added!\n";
            }
        }

        ImGui::Indent();

        //for (const auto &layer : config->getSky().cloudLayers)
        for (std::size_t i = 0; i < config->getSky().cloudLayers.size(); i++)
        {
            ImGui::PushID(i);

            { // Layer Title
                ImGui::Text("Cloud Layer %zu", i);
            }

            { // Layer Enabled
                auto value = config->getSky().cloudLayers[i].enabled;

                if (ImGui::Checkbox(
                    "Layer Enabled",
                    &value
                ))
                    config->editSky().cloudLayers[i].enabled = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Controls if this layer is visible.");
            }

            { // Layer Altitude
                auto value = config->getSky().cloudLayers[i].altitude;

                if (ImGui::DragFloat(
                    "Layer Altitude",
                    &value,
                    5.0f,
                    -1000000.0f,
                    1000000.0f
                ))
                    config->editSky().cloudLayers[i].altitude = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Physical height at which the layer sits.");
            }

            { // Layer Scale
                auto value = config->getSky().cloudLayers[i].scale;

                if (ImGui::DragFloat(
                    "Layer Scale",
                    &value,
                    0.01f,
                    0.001f,
                    100.0f
                ))
                    config->editSky().cloudLayers[i].scale = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Scaling of the texture UV.");
            }

            { // Layer Opacity
                auto value = config->getSky().cloudLayers[i].opacity;

                if (ImGui::DragFloat(
                    "Layer Opacity",
                    &value,
                    0.005f,
                    0.0f,
                    1.0f
                ))
                    config->editSky().cloudLayers[i].opacity = value;
            }

            { // Remove Cloud Layer
                if (ImGui::Button("[ - Remove Layer ]"))
                {
                    //config->editSky().cloudLayers.emplace_back();
                    std::cout << "layer removal requested!\n";
                }
            }

            ImGui::Separator();

            ImGui::PopID();
        }

        ImGui::Unindent();
    }
}