#pragma once

#include "core.hpp"

struct MainMenuUi {
private:
    Core *core;
    Texture appIcon;

public:
    MainMenuUi(Core &core);
    ~MainMenuUi();

    void build();
};