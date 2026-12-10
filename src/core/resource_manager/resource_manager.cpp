#include "resource_manager.hpp"

#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "shader_loader.hpp"
#include "texture_loader.hpp"

ResourceManager::ResourceManager()
{
}

ResourceManager::~ResourceManager()
{
    /* // Move shader deletion handling here
    for (const auto &shader : shaders)
    {
        glDeleteShader()
    }
    */
}

// Getter functions
Shader *ResourceManager::getShader(const std::string& id)
{
    if (!this->shaders[id])
    {
        std::cerr << "ResourceManager: shader `" << id << "` not found\n";
        return nullptr;
    }
    return this->shaders[id].get();
}
Texture *ResourceManager::getTexture(const std::string& id)
{
    if (!this->textures[id])
    {
        std::cerr << "ResourceManager: texture `" << id << "` not found\n";
        return nullptr;
    }
    return this->textures[id].get();
}

// Adder functions
void ResourceManager::addShader(
    const std::string& id,
    const std::string& vertexShaderPath,
    const std::string& fragmentShaderPath
)
{
    Shader shader;
    shader.id = make_shader(vertexShaderPath, fragmentShaderPath);

    shader.textureLoc = glGetUniformLocation(shader.id, "spriteTexture");

    this->shaders[id] = std::make_unique<Shader>(std::move(shader));
}
void ResourceManager::addTexture(
    const std::string& id,
    const std::string& path
)
{
    try {
        Texture texture = TextureLoader::load(path);
        this->textures[id] = std::make_unique<Texture>(std::move(texture));
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}