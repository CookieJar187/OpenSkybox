#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "core.hpp"
#include "file_dialog.hpp"

#include "main_menu_ui.hpp"
#include "export_ui.hpp"
#include "editor_ui.hpp"

class UiRoot{
private:
    Core *core;

    FileDialog fileDialog;

    MainMenuUi mainMenuUi{*core};
    EditorUi editorUi{*core};
    ExportUi exportUi{*core, fileDialog};
    
public:
    UiRoot(
        GLFWwindow *window,
        Core &core
    );
    ~UiRoot();

    void build();
    void draw();
};