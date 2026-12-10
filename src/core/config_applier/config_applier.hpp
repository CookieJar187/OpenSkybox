#pragma once

#include "config.hpp"
#include "camera.hpp"

class ConfigApplier
{
private:
    Config *config;
    Camera *camera;

    unsigned int shaderProgram;

    void applySky();
    void applyEditor();

public:
    ConfigApplier(
        Config &config,
        Camera &camera
    );

    void setShaderProgram(unsigned int shaderProgram);

    void applyIfDirty();
};