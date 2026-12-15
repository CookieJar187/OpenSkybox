#include "clouds_ui.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <cstdint>

#include "shader_loader.hpp"

CloudsUi::CloudsUi(Core &core)
 : core(&core)
{
    noisePreviewProgram =
        core.resourceManager.getShader("noisePreviewProgram");
}

void CloudsUi::build()
{
    if (ImGui::CollapsingHeader("Clouds"))
    {
        { // Clouds Enabled
            auto value = core->config.getSky().cloudsEnabled;

            if (ImGui::Checkbox(
                "Clouds Enabled",
                &value
            ))
                core->config.editSky().cloudsEnabled = value;
        }

        { // Add Cloud Layer
            if (ImGui::Button("[ + Add Layer ]"))
            {
                core->config.editSky().cloudLayers.emplace_back();
            }
        }

        ImGui::Indent();

        for (
            std::size_t cloudIndex = 0;
            cloudIndex < core->config.getSky().cloudLayers.size();
            cloudIndex++
        ) {
            ImGui::PushID(cloudIndex);

            { // Layer Title
                ImGui::Text("Cloud Layer %zu", cloudIndex);
            }

            { // Layer Enabled
                auto value = core->config.getSky().cloudLayers[cloudIndex].enabled;

                if (ImGui::Checkbox(
                    "Layer Enabled",
                    &value
                ))
                    core->config.editSky().cloudLayers[cloudIndex].enabled = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Controls if this layer is visible.");
            }

            { // Layer Altitude
                auto value = core->config.getSky().cloudLayers[cloudIndex].altitude;

                if (ImGui::DragFloat(
                    "Layer Altitude",
                    &value,
                    5.0f,
                    -1000000.0f,
                    1000000.0f
                ))
                    core->config.editSky().cloudLayers[cloudIndex].altitude = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Physical height at which the layer sits.");
            }

            { // Layer Scale
                auto value = core->config.getSky().cloudLayers[cloudIndex].scale;

                if (ImGui::DragFloat(
                    "Layer Scale",
                    &value,
                    0.01f,
                    0.001f,
                    100.0f
                ))
                    core->config.editSky().cloudLayers[cloudIndex].scale = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Scaling of the texture UV.");
            }

            { // Layer Opacity
                auto value = core->config.getSky().cloudLayers[cloudIndex].opacity;

                if (ImGui::DragFloat(
                    "Layer Opacity",
                    &value,
                    0.005f,
                    0.0f,
                    1.0f
                ))
                    core->config.editSky().cloudLayers[cloudIndex].opacity = value;
            }

            { // Add Noise Layer
                if (ImGui::Button("[ + Add Noise ]"))
                {
                    core->config.editSky().cloudLayers[cloudIndex].noise.emplace_back();
                }
            }

            // Noise Layers
            for (
                std::size_t noiseIndex = 0;
                noiseIndex < core->config.getSky().cloudLayers[cloudIndex].noise.size();
                noiseIndex++
            ){
                ImGui::PushID(noiseIndex);
                ImGui::Indent();

                { // Noise Type
                    if (ImGui::BeginCombo(
                        "Noise Type",
                        core->config.getSky().noiseTypes[core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].type]
                    ))
                    {
                        for (int n = 0; n < IM_ARRAYSIZE(core->config.getSky().noiseTypes); n++)
                        {
                            bool is_selected = (core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].type == n);
                            
                            if (ImGui::Selectable(core->config.getSky().noiseTypes[n], is_selected))
                            {
                                core->config.editSky().cloudLayers[cloudIndex].noise[noiseIndex].type = n;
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
                    auto value = core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].enabled;

                    if (ImGui::Checkbox(
                        "Noise Enabled",
                        &value
                    ))
                        core->config.editSky().cloudLayers[cloudIndex].noise[noiseIndex].enabled = value;
                }

                { // Noise Scale
                    auto value = core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].scale;

                    if (ImGui::DragFloat(
                        "Noise Scale",
                        &value,
                        0.005f,
                        0.0f,
                        1.0f
                    ))
                        core->config.editSky().cloudLayers[cloudIndex].noise[noiseIndex].scale = value;
                }

                { // Noise Intensity
                    auto value = core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].opacity;

                    if (ImGui::DragFloat(
                        "Noise Intensity",
                        &value,
                        0.005f,
                        0.0f,
                        1.0f
                    ))
                        core->config.editSky().cloudLayers[cloudIndex].noise[noiseIndex].opacity = value;
                }

                { // Noise Threshold
                    auto upperValue = core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].upperThreshold;

                    if (ImGui::SliderFloat(
                        "Noise Upper Threshold",
                        &upperValue,
                        0.0f,
                        1.0f
                    ))
                        core->config.editSky().cloudLayers[cloudIndex].noise[noiseIndex].upperThreshold = upperValue;
                }

                { // Noise Lower Threshold
                    auto value = core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].lowerThreshold;

                    if (ImGui::SliderFloat(
                        "Noise Lower Threshold",
                        &value,
                        0.0f,
                        1.0f
                    ))
                        core->config.editSky().cloudLayers[cloudIndex].noise[noiseIndex].lowerThreshold = value;
                }

                { // Noise Preview
                    if (noiseIndex >= noisePreviewUis.size())
                    {
                        noisePreviewUis.emplace_back(*core);
                    }

                    if (core->config.getSky().dirty)
                    {
                        noisePreviewUis[noiseIndex].update(
                            core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].scale,
                            core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].opacity,
                            core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].upperThreshold,
                            core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].lowerThreshold,
                            core->config.getSky().cloudLayers[cloudIndex].noise[noiseIndex].type
                        );
                    }

                    noisePreviewUis[noiseIndex].render();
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
                    //core->config.editSky().cloudLayers.emplace_back();
                    std::cout << "layer removal requested!\n";
                }
            }

            ImGui::Separator();

            ImGui::PopID();
        }

        ImGui::Unindent();
    }
}