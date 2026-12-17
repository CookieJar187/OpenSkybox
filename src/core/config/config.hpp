#pragma once

#include <iostream>
#include <array>
#include <vector>

class Config
{
friend class ConfigApplier;

private:
    // ---- SKY PROPERTIES ---- //
    struct Properties
    {
        // Dirty flag
        bool dirty = true;

        // Helper structs
        struct GradientTransition
        {
            float position = 0.0f;
            float width = 0.5f;

            static constexpr float minPosition = -1.0f;
            static constexpr float maxPosition = 1.0f;

            static constexpr float minWidth = 0.01f;
            static constexpr float maxWidth = 2.0f;
        } static gradientTransition;

        // Atmosphere
        const char *atmosphereTypes[3] = {
            "Solid Color",
            "Two-Color Gradient",
            "Three-Color Gradient"
        };
        int currentAtmosphereType = 2;

        struct SolidColor
        {
            std::array<float, 3> color =
                {0.05f, 0.25f, 0.65f};
        } solid;
        
        struct TwoColorGradient
        {
            std::array<float, 3> zenith =
                {0.65f, 0.80f, 0.95f};
            std::array<float, 3> nadir =
                {0.25f, 0.35f, 0.45f};

            GradientTransition transition;
        } twoColor;

        struct ThreeColorGradient
        {
            std::array<float, 3> zenith =
                {0.05f, 0.25f, 0.65f};
            std::array<float, 3> horizon =
                {0.65f, 0.80f, 0.95f};
            std::array<float, 3> nadir =
                {0.25f, 0.35f, 0.45f};

            GradientTransition upperTransition{0.5f, 0.5f};
            GradientTransition lowerTransition{-0.5f, 0.5f};
        } threeColor;

        // Sun
        bool sunEnabled = true;
        std::array<float, 3> sunColor = {1.0f, 0.9f, 0.65f};
        float sunAzimuth = 0.0f;
        float sunElevation = 0.785398f;
        float sunIntensity = 1.0f;
        float sunGlare = 0.25f;
        float sunSize = 1.0f;

        // Clouds
        const char *noiseTypes[4] = {
            "Value Noise",
            "Perlin Noise",
            "Voronoi Noise",
            "Simplex Noise"
        };

        struct Noise
        {
            float scale = 0.1f;
            float opacity = 1.0f;

            float upperThreshold = 0.7f;
            float lowerThreshold = 0.3f;

            int type = 0;
            bool enabled = true;
        };

        struct Cloud
        {
            std::vector<Noise> noise = { Noise() };
            std::array<float, 3> color = {0.95f, 0.95f, 0.9f};
            float altitude = 1000.0f;
            float scale = 1.0f;
            float opacity = 1.0f;
            bool enabled = true;
        };

        bool cloudsEnabled = true;

        std::vector<Cloud> cloudLayers = {};

    } sky;

    // ---- CAMERA PROPERTIES ---- //
    struct Preferences
    {
        // dirty flag
        bool dirty = true;

        // camera
        float fov = 70.0f;
        float mouseSensitivity = 0.15f;
        
    } editor;

public:
    const Properties &getProperties() const;
    const Preferences &getPreferences() const;

    Properties &editProperties();
    Preferences &editPreferences();
};