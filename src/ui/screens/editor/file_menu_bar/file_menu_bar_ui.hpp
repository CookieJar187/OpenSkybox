#pragma once

#include "core.hpp"

class FileMenuBarUi
{
private:
    Core *core;

public:
    FileMenuBarUi(Core &core);
    void build();
};