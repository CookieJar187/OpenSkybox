#pragma once

#include "core.hpp"

class AtmosphereUi
{
private:
    Core *core;

public:
    AtmosphereUi(Core &core);
    void build();
};