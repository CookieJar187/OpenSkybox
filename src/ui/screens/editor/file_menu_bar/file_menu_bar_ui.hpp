#pragma once

#include "core.hpp"

class FileMenuBarUi
{
private:
    Core *core;

    bool *propertiesOpen;
    bool *preferencesOpen;

public:
    FileMenuBarUi(
        Core &core,
        bool *propertiesOpen,
        bool *preferencesOpen
    );
    void build();
};