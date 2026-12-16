#pragma once

#include "core.hpp"

#include "properties_ui.hpp"
#include "file_menu_bar_ui.hpp"
#include "preferences_ui.hpp"

struct EditorUi {
private:
    Core *core;

    bool propertiesOpen = true;
    bool preferencesOpen = false;

    FileMenuBarUi fileMenuBarUi{
        *core,
        &propertiesOpen,
        &preferencesOpen
    };
    PropertiesUi propertiesUi{
        *core,
        &propertiesOpen
    };
    PreferencesUi preferencesUi{
        *core,
        &preferencesOpen
    };

public:
    EditorUi(Core &core);

    void build();
};