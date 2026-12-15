#include "noise_preview_ui.hpp"

#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

NoisePreviewUi::NoisePreviewUi(Core &core)
{
    // Create texture
    glGenTextures(1, &previewTexture);
    glBindTexture(GL_TEXTURE_2D, previewTexture);

    glTexImage2D(
        GL_TEXTURE_2D, 0, GL_RGBA8,
        256, 256, 0,
        GL_RGBA, GL_UNSIGNED_BYTE, nullptr
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_2D, 0);

    // Create framebuffer
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);

    glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        GL_COLOR_ATTACHMENT0,
        GL_TEXTURE_2D,
        previewTexture,
        0
    );
    
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "Framebuffer incomplete!\n";

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Create VAO
    glGenVertexArrays(1, &fullscreenTriangleVAO);

    // Get shader
    noisePreviewShader =
        core.resourceManager.getShader("noisePreviewProgram");
}

NoisePreviewUi::~NoisePreviewUi()
{
    
}

void NoisePreviewUi::update(
    const float &scale,
    const float &opacity,
    const float &upperThreshold,
    const float &lowerThreshold,
    const int &type
)
{
    // Render shader into texture
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glViewport(0, 0, 256, 256);

    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(noisePreviewShader->id);
    
    // Set uniforms here
    glUniform1f(
        glGetUniformLocation(noisePreviewShader->id, "uNoiseLayer.scale"),
        scale
    );
    glUniform1f(
        glGetUniformLocation(noisePreviewShader->id, "uNoiseLayer.opacity"),
        opacity
    );
    glUniform1f(
        glGetUniformLocation(noisePreviewShader->id, "uNoiseLayer.upperThreshold"),
        upperThreshold
    );
    glUniform1f(
        glGetUniformLocation(noisePreviewShader->id, "uNoiseLayer.lowerThreshold"),
        lowerThreshold
    );
    glUniform1i(
        glGetUniformLocation(noisePreviewShader->id, "uNoiseLayer.type"),
        type
    );

    //
    glBindVertexArray(fullscreenTriangleVAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Restore application viewport
    glViewport(0, 0, 200.0f, 200.0f);
}

void NoisePreviewUi::render()
{
    ImGui::Image(
        (ImTextureID)(intptr_t)previewTexture,
        ImVec2(200.0f, 200.0f)
    );
}