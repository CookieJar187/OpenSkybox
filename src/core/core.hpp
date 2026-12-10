#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "state.hpp"
#include "config.hpp"
#include "config_applier.hpp"
#include "resource_manager.hpp"
#include "skybox_exporter.hpp"
#include "camera.hpp"

class Core
{
public:
    Core(GLFWwindow *window) : window(window) {};

    GLFWwindow *window;

    State state{};
    ResourceManager resourceManager{};
    Camera camera{window};
    Config config{};
    ConfigApplier configApplier{config, camera};
    SkyboxExporter skyboxExporter{configApplier};

    void init(unsigned int skyProgram, unsigned int skyVAO) {
        configApplier.setShaderProgram(skyProgram);
        skyboxExporter.setShaderProgram(skyProgram);
        skyboxExporter.setVAO(skyVAO);
    }
};