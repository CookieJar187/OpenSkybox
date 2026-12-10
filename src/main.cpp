#include <iostream>

//#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "shader_loader.hpp"
#include "ui_root.hpp"

#include "core.hpp"

void setWindowIcon(GLFWwindow *window)
{
    int width, height, channels;

    unsigned char* pixels = stbi_load(
        "src/assets/icon.png",
        &width,
        &height,
        &channels,
        4
    );

    if (!pixels)
        throw std::runtime_error("Failed to load window icon");

    GLFWimage icon;
    icon.width = width;
    icon.height = height;
    icon.pixels = pixels;

    glfwSetWindowIcon(window, 1, &icon);

    stbi_image_free(pixels);
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    GLFWwindow *window = glfwCreateWindow(600, 400, "OpenSkybox", nullptr, nullptr);
    setWindowIcon(window);

    if (!window)
    {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    //
    GLuint skyVAO;
    glGenVertexArrays(1, &skyVAO);

    Core core{window};
    core.resourceManager.addShader(
        "skyProgram",
        "src/shaders/sky.vert",
        "src/shaders/sky.frag"
    );
    core.resourceManager.addShader(
        "noisePreviewProgram",
        "src/shaders/noise_preview/noise_preview.vert",
        "src/shaders/noise_preview/noise_preview.frag"
    );
    unsigned int skyProgram =
        core.resourceManager.getShader("skyProgram")->id;

    core.init(skyProgram, skyVAO);

    {
        UiRoot uiRoot{window, core};

        while (!glfwWindowShouldClose(window))
        {
            glfwPollEvents();

            uiRoot.build();
            core.camera.update();

            int width, height;
            glfwGetFramebufferSize(window, &width, &height);

            glViewport(0, 0, width, height);

            glUniform2f(
                glGetUniformLocation(skyProgram, "uResolution"),
                static_cast<float>(width),
                static_cast<float>(height)
            );

            glClear(GL_COLOR_BUFFER_BIT);

            glUseProgram(skyProgram);
            core.camera.apply(skyProgram);
            core.configApplier.applyIfDirty();

            glBindVertexArray(skyVAO);
            glDrawArrays(GL_TRIANGLES, 0, 3);

            uiRoot.draw();

            glfwSwapBuffers(window);

            if (core.state.getState() == StateType::Exit)
                break;
        }
    }
    
    glDeleteVertexArrays(1, &skyVAO);
    glDeleteProgram(skyProgram);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}