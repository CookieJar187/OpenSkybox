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
            auto value = core->config.getProperties().cloudsEnabled;

            if (ImGui::Checkbox(
                "Clouds Enabled",
                &value
            ))
                core->config.editProperties().cloudsEnabled = value;
        }

        { // Add Cloud Layer
            if (ImGui::Button("[ + Add Layer ]"))
            {
                core->config.editProperties().cloudLayers.emplace_back();
            }
        }

        ImGui::Indent();

        for (
            std::size_t cloudIndex = 0;
            cloudIndex < core->config.getProperties().cloudLayers.size();
            cloudIndex++
        ) {
            ImGui::PushID(cloudIndex);

            { // Layer Title
                ImGui::Text("Cloud Layer %zu", cloudIndex);
            }

            { // Layer Enabled
                auto value = core->config.getProperties().cloudLayers[cloudIndex].enabled;

                if (ImGui::Checkbox(
                    "Enabled",
                    &value
                ))
                    core->config.editProperties().cloudLayers[cloudIndex].enabled = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Controls if this layer is visible.");
            }

            { // Layer Color
                auto value = core->config.getProperties().cloudLayers[cloudIndex].color;

                if (ImGui::ColorEdit3(
                        "Color",
                        value.data()
                    ))
                        core->config.editProperties().cloudLayers[cloudIndex].color = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Cloud layer color.");
            }

            { // Layer Altitude
                auto value = core->config.getProperties().cloudLayers[cloudIndex].altitude;

                if (ImGui::DragFloat(
                    "Altitude",
                    &value,
                    5.0f,
                    -1000000.0f,
                    1000000.0f
                ))
                    core->config.editProperties().cloudLayers[cloudIndex].altitude = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Physical height at which the layer sits.");
            }

            { // Layer Scale
                auto value = core->config.getProperties().cloudLayers[cloudIndex].scale;

                if (ImGui::DragFloat(
                    "Scale",
                    &value,
                    0.01f,
                    0.001f,
                    100.0f
                ))
                    core->config.editProperties().cloudLayers[cloudIndex].scale = value;

                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Scaling of the texture UV.");
            }

            { // Layer Opacity
                auto value = core->config.getProperties().cloudLayers[cloudIndex].opacity;

                if (ImGui::DragFloat(
                    "Opacity",
                    &value,
                    0.005f,
                    0.0f,
                    1.0f
                ))
                    core->config.editProperties().cloudLayers[cloudIndex].opacity = value;
            }

            if (ImGui::CollapsingHeader("Noise Layers"))
            {

                { // Add Noise Layer
                    if (ImGui::Button("[ + Add Noise ]"))
                    {
                        core->config.editProperties().cloudLayers[cloudIndex].noise.emplace_back();
                    }
                }

                // Noise Layers
                for (
                    std::size_t noiseIndex = 0;
                    noiseIndex < core->config.getProperties().cloudLayers[cloudIndex].noise.size();
                    noiseIndex++
                ){
                    ImGui::PushID(noiseIndex);
                    ImGui::Indent();

                    { // Noise Type
                        if (ImGui::BeginCombo(
                            "Type",
                            core->config.getProperties().noiseTypes[core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].type]
                        ))
                        {
                            for (int n = 0; n < IM_ARRAYSIZE(core->config.getProperties().noiseTypes); n++)
                            {
                                bool is_selected = (core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].type == n);
                                
                                if (ImGui::Selectable(core->config.getProperties().noiseTypes[n], is_selected))
                                {
                                    core->config.editProperties().cloudLayers[cloudIndex].noise[noiseIndex].type = n;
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
                        auto value = core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].enabled;

                        if (ImGui::Checkbox(
                            "Enabled",
                            &value
                        ))
                            core->config.editProperties().cloudLayers[cloudIndex].noise[noiseIndex].enabled = value;
                    }

                    { // Noise Scale
                        auto value = core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].scale;

                        if (ImGui::DragFloat(
                            "Noise Scale",
                            &value,
                            0.005f,
                            0.0f,
                            1.0f
                        ))
                            core->config.editProperties().cloudLayers[cloudIndex].noise[noiseIndex].scale = value;
                    }

                    { // Noise Intensity
                        auto value = core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].opacity;

                        if (ImGui::DragFloat(
                            "Opacity",
                            &value,
                            0.005f,
                            0.0f,
                            1.0f
                        ))
                            core->config.editProperties().cloudLayers[cloudIndex].noise[noiseIndex].opacity = value;
                    }

                    { // Noise Threshold
                        auto upperValue = core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].upperThreshold;

                        if (ImGui::SliderFloat(
                            "Upper Threshold",
                            &upperValue,
                            0.0f,
                            1.0f
                        ))
                            core->config.editProperties().cloudLayers[cloudIndex].noise[noiseIndex].upperThreshold = upperValue;
                    }

                    { // Noise Lower Threshold
                        auto value = core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].lowerThreshold;

                        if (ImGui::SliderFloat(
                            "Lower Threshold",
                            &value,
                            0.0f,
                            1.0f
                        ))
                            core->config.editProperties().cloudLayers[cloudIndex].noise[noiseIndex].lowerThreshold = value;
                    }

                    { // Noise Preview
                        if (noiseIndex >= noisePreviewUis.size())
                        {
                            noisePreviewUis.emplace_back(*core);
                        }

                        if (core->config.getProperties().dirty)
                        {
                            noisePreviewUis[noiseIndex].update(
                                core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].scale,
                                core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].opacity,
                                core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].upperThreshold,
                                core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].lowerThreshold,
                                core->config.getProperties().cloudLayers[cloudIndex].noise[noiseIndex].type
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

            }

            { // Remove Cloud Layer
                if (ImGui::Button("[ - Remove Layer ]"))
                {
                    //core->config.editProperties().cloudLayers.emplace_back();
                    std::cout << "layer removal requested!\n";
                }
            }

            ImGui::Separator();

            ImGui::PopID();
        }

        ImGui::Unindent();
    }
}