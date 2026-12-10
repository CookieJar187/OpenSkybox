#pragma once

#include <string>
#include <memory>
#include <unordered_map>

#include "texture.hpp"
#include "shader.hpp"

class ResourceManager
{
public:
    ResourceManager();
    ~ResourceManager();

    // Getter functions
    Shader* getShader(const std::string& id);
    Texture* getTexture(const std::string& id);

    // Adder functions
    void addShader(
        const std::string& id,
        const std::string& vertexShaderPath,
        const std::string& fragmentShaderPath);
    void addTexture(
        const std::string& id,
        const std::string& path);

private:
    std::unordered_map<std::string, std::unique_ptr<Shader>> shaders;
    std::unordered_map<std::string, std::unique_ptr<Texture>> textures;
};