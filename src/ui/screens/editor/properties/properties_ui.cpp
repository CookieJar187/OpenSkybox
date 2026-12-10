#include "properties_ui.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

PropertiesUi::PropertiesUi(Core &core)
: core(&core) {}

void PropertiesUi::build()
{
    ImGui::Begin("Properties");

    atmosphereUi.build();
    sunUi.build();
    cloudsUi.build();

    ImGui::End();
}