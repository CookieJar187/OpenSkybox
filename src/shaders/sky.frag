#version 330 core

//#include "includes/noise.glsl"
//#include "includes/clouds.glsl"

out vec4 FragColor;

uniform vec2 uResolution;
uniform vec2 uCameraAngles;
uniform float uCameraFov;

uniform bool exportMode;
uniform int exportFace;

uniform int atmosphereMode;

uniform vec3 solidColor;
uniform vec3 zenithColor;
uniform vec3 horizonColor;
uniform vec3 nadirColor;

// Two-color gradient
uniform float transitionPosition;
uniform float transitionWidth;

// Three-color gradient
uniform float upperTransitionPosition;
uniform float upperTransitionWidth;
uniform float lowerTransitionPosition;
uniform float lowerTransitionWidth;

uniform bool sunEnabled;
uniform vec3 sunColor;
uniform float sunAzimuth;
uniform float sunElevation;
uniform float sunIntensity;
uniform float sunGlare;
uniform float sunSize;

uniform bool cloudsEnabled;

vec3 getCubemapDirection(vec2 uv, int face)
{
    // uv ranges from -1 to +1 on both axes.

    if (face == 0) return normalize(vec3( 1.0, uv.y, -uv.x)); // +X
    if (face == 1) return normalize(vec3(-1.0, uv.y,  uv.x)); // -X
    if (face == 2) return normalize(vec3( uv.x,  1.0,  uv.y)); // +Y
    if (face == 3) return normalize(vec3( uv.x, -1.0, -uv.y)); // -Y
    if (face == 4) return normalize(vec3( uv.x, uv.y,  1.0)); // +Z

    return normalize(vec3(-uv.x, uv.y, -1.0)); // -Z
}

vec3 getSunDirection(float azimuth, float elevation)
{
    return normalize(vec3(
        cos(elevation) * sin(azimuth),
        sin(elevation),
        -cos(elevation) * cos(azimuth)
    ));
}

//#include "includes/sky_color.glsl"

void main()
{
    vec3 direction;

    if (exportMode) // Export mode
    {
        vec2 uv = (gl_FragCoord.xy / uResolution) * 2.0 - 1.0;
        direction = getCubemapDirection(uv, exportFace);
    }
    else // Camera mode
    {
        vec2 uv = (gl_FragCoord.xy / uResolution) * 2.0 - 1.0;

        uv.x *= uResolution.x / uResolution.y;

        float fov = radians(uCameraFov);
        float distance = 1.0 / tan(fov * 0.5);

        float yaw = radians(uCameraAngles.x);
        float pitch = radians(uCameraAngles.y);

        direction = normalize(vec3(uv.x, uv.y, -distance));

        // pitch
        mat3 pitchRotation = mat3(
            1.0, 0.0, 0.0,
            0.0, cos(pitch), -sin(pitch),
            0.0, sin(pitch), cos(pitch)
        );

        // yaw
        mat3 yawRotation = mat3(
            cos(yaw), 0.0, sin(yaw),
            0.0, 1.0, 0.0,
            -sin(yaw), 0.0, cos(yaw)
        );

        direction = yawRotation * pitchRotation * direction;
    }

    vec3 color = getSkyColor(direction);

    if (cloudsEnabled)
        color = getClouds(color, direction);

    FragColor = vec4(color, 1.0);
}