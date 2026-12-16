#include "editor_ui.hpp"

EditorUi::EditorUi(
    Core &core
) : core(&core) {}

void EditorUi::build()
{
    fileMenuBarUi.build();

    if (propertiesOpen)
        propertiesUi.build();

    if (preferencesOpen)
        preferencesUi.build();
}