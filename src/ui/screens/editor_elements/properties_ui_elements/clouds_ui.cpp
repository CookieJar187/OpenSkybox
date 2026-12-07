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
            }
        }

        ImGui::Indent();

        for (
            std::size_t cloudIndex = 0;
            cloudIndex < config->getSky().cloudLayers.size();
            cloudIndex++
        ) {
            ImGui::PushID(cloudIndex);

            { // Layer Title
                ImGui::Text("Cloud Layer %zu", cloudIndex);
            }

            { // Layer Enabled
                auto value = config->getSky().cloudLayers[cloudIndex].enabled;

                if (ImGui::Checkbox(
                    "Layer Enabled",
                    &value
                ))
                    config->editSky().cloudLayers[cloudIndex].enabled = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Controls if this layer is visible.");
            }

            { // Layer Altitude
                auto value = config->getSky().cloudLayers[cloudIndex].altitude;

                if (ImGui::DragFloat(
                    "Layer Altitude",
                    &value,
                    5.0f,
                    -1000000.0f,
                    1000000.0f
                ))
                    config->editSky().cloudLayers[cloudIndex].altitude = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Physical height at which the layer sits.");
            }

            { // Layer Scale
                auto value = config->getSky().cloudLayers[cloudIndex].scale;

                if (ImGui::DragFloat(
                    "Layer Scale",
                    &value,
                    0.01f,
                    0.001f,
                    100.0f
                ))
                    config->editSky().cloudLayers[cloudIndex].scale = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Scaling of the texture UV.");
            }

            { // Layer Opacity
                auto value = config->getSky().cloudLayers[cloudIndex].opacity;

                if (ImGui::DragFloat(
                    "Layer Opacity",
                    &value,
                    0.005f,
                    0.0f,
                    1.0f
                ))
                    config->editSky().cloudLayers[cloudIndex].opacity = value;
            }

            { // Add Noise Layer
                if (ImGui::Button("[ + Add Noise ]"))
                {
                    config->editSky().cloudLayers[cloudIndex].noise.emplace_back();
                }
            }

            // Noise Layers
            for (
                std::size_t noiseIndex = 0;
                noiseIndex < config->getSky().cloudLayers[cloudIndex].noise.size();
                noiseIndex++
            ){
                ImGui::PushID(noiseIndex);
                ImGui::Indent();

                { // Noise Type
                    if (ImGui::BeginCombo(
                        "Noise Type",
                        config->getSky().noiseTypes[config->getSky().cloudLayers[cloudIndex].noise[noiseIndex].type]
                    ))
                    {
                        for (int n = 0; n < IM_ARRAYSIZE(config->getSky().noiseTypes); n++)
                        {
                            bool is_selected = (config->getSky().cloudLayers[cloudIndex].noise[noiseIndex].type == n);
                            
                            if (ImGui::Selectable(config->getSky().noiseTypes[n], is_selected))
                            {
                                config->editSky().cloudLayers[cloudIndex].noise[noiseIndex].type = n;
                            }
                            if (is_selected)
                            {
                                ImGui::SetItemDefaultFocus();
                            }
                        }

                        ImGui::EndCombo();
                    }
                }

                { // Noise Enabled
                    auto value = config->getSky().cloudLayers[cloudIndex].noise[noiseIndex].enabled;

                    if (ImGui::Checkbox(
                        "Noise Enabled",
                        &value
                    ))
                        config->editSky().cloudLayers[cloudIndex].noise[noiseIndex].enabled = value;
                }

                { // Noise Scale
                    auto value = config->getSky().cloudLayers[cloudIndex].noise[noiseIndex].scale;

                    if (ImGui::DragFloat(
                        "Noise Scale",
                        &value,
                        0.005f,
                        0.0f,
                        1.0f
                    ))
                        config->editSky().cloudLayers[cloudIndex].noise[noiseIndex].scale = value;
                }

                { // Noise Intensity
                    auto value = config->getSky().cloudLayers[cloudIndex].noise[noiseIndex].opacity;

                    if (ImGui::DragFloat(
                        "Noise Intensity",
                        &value,
                        0.005f,
                        0.0f,
                        1.0f
                    ))
                        config->editSky().cloudLayers[cloudIndex].noise[noiseIndex].opacity = value;
                }

                { // Noise Threshold
                    auto upperValue = config->getSky().cloudLayers[cloudIndex].noise[noiseIndex].upperThreshold;

                    if (ImGui::SliderFloat(
                        "Noise Upper Threshold",
                        &upperValue,
                        0.0f,
                        1.0f
                    ))
                        config->editSky().cloudLayers[cloudIndex].noise[noiseIndex].upperThreshold = upperValue;
                }

                { // Noise Lower Threshold
                    auto value = config->getSky().cloudLayers[cloudIndex].noise[noiseIndex].lowerThreshold;

                    if (ImGui::SliderFloat(
                        "Noise Lower Threshold",
                        &value,
                        0.0f,
                        1.0f
                    ))
                        config->editSky().cloudLayers[cloudIndex].noise[noiseIndex].lowerThreshold = value;
                }

                { // Remove Noise Layer
                    if (ImGui::Button("[ - Remove Noise ]"))
                    {
                        std::cout << "layer removal requested!\n";
                    }
                }

                ImGui::Separator();
                ImGui::Unindent();
                ImGui::PopID();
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