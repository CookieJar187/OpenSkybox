#pragma once

#include "core.hpp"

class CameraSettingsUi
{
private:
    Core *core;

public:
    CameraSettingsUi(Core &core);
    void build();
};