cmake_minimum_required(VERSION 3.20)

project(program LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Stb REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

set(NFD_WAYLAND OFF CACHE BOOL "Disable Wayland support" FORCE)
add_subdirectory(dependencies/nativefiledialog-extended)

add_executable(program
    src/main.cpp
    src/core/camera/camera.cpp
    src/core/loaders/shader_loader/shader_loader.cpp
    src/core/loaders/texture_loader/texture_loader.cpp

    # Config
    src/core/config/config.cpp
    src/core/config_applier/config_applier.cpp

    # Skybox exporter
    src/core/skybox_exporter/skybox_exporter.cpp

    # Resource manager
    src/core/resource_manager/resource_manager.cpp

    # UI
    src/ui/ui_root.cpp
    src/ui/utilities/file_dialog/file_dialog.cpp
    src/ui/utilities/noise_preview/noise_preview_ui.cpp
    src/ui/screens/main_menu/main_menu_ui.cpp
    src/ui/screens/export/export_ui.cpp
    src/ui/screens/editor/editor_ui.cpp
    src/ui/screens/editor/camera_settings/camera_settings.cpp
    src/ui/screens/editor/file_menu_bar/file_menu_bar_ui.cpp
    src/ui/screens/editor/properties/properties_ui.cpp
    src/ui/screens/editor/properties/atmosphere/atmosphere_ui.cpp
    src/ui/screens/editor/properties/sun/sun_ui.cpp
    src/ui/screens/editor/properties/clouds/clouds_ui.cpp
)

target_include_directories(program PRIVATE
    src/core

    src/core/camera
    src/core/state
    src/core/loaders/shader_loader
    src/core/loaders/texture_loader

    # Resources
    src/core/resources

    # Config
    src/core/config
    src/core/config_applier

    # Skybox exporter
    src/core/skybox_exporter

    # Resource manager
    src/core/resource_manager

    # UI
    src/ui
    src/ui/utilities/file_dialog
    src/ui/utilities/noise_preview
    src/ui/screens/main_menu
    src/ui/screens/export
    src/ui/screens/editor
    src/ui/screens/editor/camera_settings
    src/ui/screens/editor/file_menu_bar
    src/ui/screens/editor/properties
    src/ui/screens/editor/properties/atmosphere
    src/ui/screens/editor/properties/sun
    src/ui/screens/editor/properties/clouds

    # Dependencies
    dependencies/GLSL-Include/src
    ${Stb_INCLUDE_DIR}
)

target_link_libraries(program PRIVATE
    glfw
    glad::glad
    imgui::imgui
    nfd
)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(program PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror=return-type
    )
endif()