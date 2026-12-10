#pragma once

#include "core.hpp"

#include "properties_ui.hpp"
#include "file_menu_bar_ui.hpp"
#include "camera_settings.hpp"

struct EditorUi {
private:
    Core *core;

    PropertiesUi propertiesUi{*core};
    FileMenuBarUi fileMenuBarUi{*core};
    CameraSettingsUi cameraSettingsUi{*core};

public:
    EditorUi(Core &core);

    void build();
};