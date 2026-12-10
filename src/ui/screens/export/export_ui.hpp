#pragma once

#include "core.hpp"
#include "file_dialog.hpp"

struct ExportUi {
private:
    Core *core;
    FileDialog *fileDialog;

public:
    ExportUi(
        Core &core,
        FileDialog &fileDialog
    );
    ~ExportUi();

    void build();
};