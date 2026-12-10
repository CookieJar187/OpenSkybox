#pragma once

#include "core.hpp"

class CloudsUi
{
private:
    Core *core;
    Shader *noisePreviewProgram;

public:
    CloudsUi(Core &core);
    void build();
};