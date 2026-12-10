#pragma once

#include "core.hpp"

class SunUi
{
private:
    Core *core;

public:
    SunUi(Core &core);
    void build();
};