#pragma once

#include "core.hpp"

class PreferencesUi
{
private:
    Core *core;

    bool *preferencesOpen;

public:
    PreferencesUi(
        Core &core,
        bool *preferencesOpen
    );
    void build();
};