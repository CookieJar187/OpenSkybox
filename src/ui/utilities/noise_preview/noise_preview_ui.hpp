#pragma once

#include <memory>

#include "core.hpp"

class NoisePreviewUi
{
private:
    Shader *noisePreviewShader;

    unsigned int fullscreenTriangleVAO;
    unsigned int previewTexture;
    unsigned int framebuffer;

public:
    NoisePreviewUi(Core &core);
    ~NoisePreviewUi();

    void update(
        const float &scale,
        const float &opacity,
        const float &upperThreshold,
        const float &lowerThreshold,
        const int &type
    );
    void render();
};