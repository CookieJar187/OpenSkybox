#include "config_applier.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

ConfigApplier::ConfigApplier(
    Config &config, Camera &camera
) :
    config(&config),
    camera(&camera)
{}

void ConfigApplier::setShaderProgram(unsigned int shaderProgram)
{
    this->shaderProgram = shaderProgram;
}

void ConfigApplier::applySky()
{
    // Atmosphere
    glUniform1i(
        glGetUniformLocation(shaderProgram, "atmosphereMode"),
        config->sky.currentAtmosphereType
    );
    switch (config->sky.currentAtmosphereType)
    {
        case 0:
            glUniform3fv(
                glGetUniformLocation(shaderProgram, "solidColor"),
                1,
                config->sky.solid.color.data()
            );
            break;

        case 1:
            glUniform3fv(
                glGetUniformLocation(shaderProgram, "zenithColor"),
                1,
                config->sky.twoColor.zenith.data()
            );
            glUniform3fv(
                glGetUniformLocation(shaderProgram, "nadirColor"),
                1,
                config->sky.twoColor.nadir.data()
            );
            glUniform1f(
                glGetUniformLocation(shaderProgram, "transitionPosition"),
                config->sky.twoColor.transition.position
            );
            glUniform1f(
                glGetUniformLocation(shaderProgram, "transitionWidth"),
                config->sky.twoColor.transition.width
            );
            break;

        case 2:
            glUniform3fv(
                glGetUniformLocation(shaderProgram, "zenithColor"),
                1,
                config->sky.threeColor.zenith.data()
            );
            glUniform3fv(
                glGetUniformLocation(shaderProgram, "horizonColor"),
                1,
                config->sky.threeColor.horizon.data()
            );
            glUniform3fv(
                glGetUniformLocation(shaderProgram, "nadirColor"),
                1,
                config->sky.threeColor.nadir.data()
            );
            glUniform1f(
                glGetUniformLocation(shaderProgram, "upperTransitionPosition"),
                config->sky.threeColor.upperTransition.position
            );
            glUniform1f(
                glGetUniformLocation(shaderProgram, "upperTransitionWidth"),
                config->sky.threeColor.upperTransition.width
            );
            glUniform1f(
                glGetUniformLocation(shaderProgram, "lowerTransitionPosition"),
                config->sky.threeColor.lowerTransition.position
            );
            glUniform1f(
                glGetUniformLocation(shaderProgram, "lowerTransitionWidth"),
                config->sky.threeColor.lowerTransition.width
            );
            break;

        default:
            std::cout << "Unsupported Atmosphere Type\n";
            break;

    }

    // Sun
    glUniform1i(
        glGetUniformLocation(shaderProgram, "sunEnabled"),
        config->sky.sunEnabled ? 1 : 0
    );
    glUniform3fv(
        glGetUniformLocation(shaderProgram, "sunColor"),
        1,
        config->sky.sunColor.data()
    );
    glUniform1f(
        glGetUniformLocation(shaderProgram, "sunAzimuth"),
        config->sky.sunAzimuth
    );
    glUniform1f(
        glGetUniformLocation(shaderProgram, "sunElevation"),
        config->sky.sunElevation
    );
    glUniform1f(
        glGetUniformLocation(shaderProgram, "sunIntensity"),
        config->sky.sunIntensity
    );
    glUniform1f(
        glGetUniformLocation(shaderProgram, "sunGlare"),
        config->sky.sunGlare
    );
    glUniform1f(
        glGetUniformLocation(shaderProgram, "sunSize"),
        config->sky.sunSize
    );

    // Clouds
    glUniform1i(
        glGetUniformLocation(shaderProgram, "cloudsEnabled"),
        config->sky.cloudsEnabled
    );

    {
        int previousNoiseOffset = 0;
        int cloudCount = 0;

        for (
            std::size_t cloudIndex = 0;
            cloudIndex < config->sky.cloudLayers.size();
            cloudIndex++
        ){
            const auto& cloud = config->sky.cloudLayers[cloudIndex];

            if (!cloud.enabled)
                continue;

            // Cloud properties
            glUniform3fv(
                glGetUniformLocation(shaderProgram, ("uCloudLayers[" + std::to_string(cloudCount) + "].color").c_str()),
                1,
                cloud.color.data()
            );
            glUniform1f(
                glGetUniformLocation(shaderProgram, ("uCloudLayers[" + std::to_string(cloudCount) + "].altitude").c_str()),
                cloud.altitude
            );
            glUniform1f(
                glGetUniformLocation(shaderProgram, ("uCloudLayers[" + std::to_string(cloudCount) + "].scale").c_str()),
                cloud.scale
            );
            glUniform1f(
                glGetUniformLocation(shaderProgram, ("uCloudLayers[" + std::to_string(cloudCount) + "].opacity").c_str()),
                cloud.opacity
            );

            // Noise offset + count
            glUniform1i(
                glGetUniformLocation(shaderProgram, ("uCloudLayers[" + std::to_string(cloudCount) + "].noiseOffset").c_str()),
                previousNoiseOffset
            );

            // Noise properties
            int noiseCount = 0;

            for (
                std::size_t noiseIndex = 0;
                noiseIndex < cloud.noise.size();
                noiseIndex++
            ){
                const auto& noise = cloud.noise[noiseIndex];

                if (!noise.enabled)
                    continue;

                const std::size_t globalNoiseIndex = previousNoiseOffset + noiseCount;

                glUniform1f(
                    glGetUniformLocation(shaderProgram, ("uNoiseLayers[" + std::to_string(globalNoiseIndex) + "].scale").c_str()),
                    noise.scale
                );
                glUniform1f(
                    glGetUniformLocation(shaderProgram, ("uNoiseLayers[" + std::to_string(globalNoiseIndex) + "].opacity").c_str()),
                    noise.opacity
                );
                glUniform1i(
                    glGetUniformLocation(shaderProgram, ("uNoiseLayers[" + std::to_string(globalNoiseIndex) + "].type").c_str()),
                    static_cast<int>(noise.type)
                );
                glUniform1f(
                    glGetUniformLocation(shaderProgram, ("uNoiseLayers[" + std::to_string(globalNoiseIndex) + "].upperThreshold").c_str()),
                    noise.upperThreshold
                );
                glUniform1f(
                    glGetUniformLocation(shaderProgram, ("uNoiseLayers[" + std::to_string(globalNoiseIndex) + "].lowerThreshold").c_str()),
                    noise.lowerThreshold
                );

                noiseCount++;
            }

            glUniform1i(
                glGetUniformLocation(shaderProgram, ("uCloudLayers[" + std::to_string(cloudCount) + "].noiseCount").c_str()),
                noiseCount
            );

            previousNoiseOffset += noiseCount;
            cloudCount++;
        }

        glUniform1i(
            glGetUniformLocation(shaderProgram, "uCloudLayerCount"),
            cloudCount
        );
    }

    // Unmark dirty
    config->sky.dirty = false;
}

void ConfigApplier::applyEditor()
{
    glUniform1f(
        glGetUniformLocation(shaderProgram, "uCameraFov"),
        config->editor.fov
    );

    camera->setSensitivity(config->editor.mouseSensitivity);

    // Unmark dirty
    config->editor.dirty = false;
}

void ConfigApplier::applyIfDirty()
{
    if (config->sky.dirty)
    {
        applySky();
    }
    if (config->editor.dirty)
    {
        applyEditor();
    }
}