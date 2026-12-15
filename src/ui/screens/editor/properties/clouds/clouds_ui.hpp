#pragma once

#include "core.hpp"

#include "noise_preview_ui.hpp"

class CloudsUi
{
private:
    Core *core;
    Shader *noisePreviewProgram;
    std::vector<NoisePreviewUi> noisePreviewUis;

public:
    CloudsUi(Core &core);
    void build();
};