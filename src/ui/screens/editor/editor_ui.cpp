#include "editor_ui.hpp"

EditorUi::EditorUi(
    Core &core
) : core(&core) {}

void EditorUi::build()
{
    fileMenuBarUi.build();
    propertiesUi.build();
    cameraSettingsUi.build();
}