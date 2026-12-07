#version 330 core

#define MAX_NOISE_LAYERS 16
#define MAX_CLOUD_LAYERS 16

//#include "includes/noise/utils.glsl"
//#include "includes/noise/value_noise.glsl"
//#include "includes/noise/perlin_noise.glsl"
//#include "includes/noise/voronoi_noise.glsl"
//#include "includes/noise/simplex_noise.glsl"

out vec4 FragColor;

uniform vec2 uResolution;
uniform vec2 uCameraAngles;
uniform float uCameraFov;

uniform bool exportMode;
uniform int exportFace;

// Atmosphere
uniform int atmosphereMode;

uniform vec3 solidColor;
uniform vec3 zenithColor;
uniform vec3 horizonColor;
uniform vec3 nadirColor;

uniform float transitionPosition;
uniform float transitionWidth;

uniform float upperTransitionPosition;
uniform float upperTransitionWidth;
uniform float lowerTransitionPosition;
uniform float lowerTransitionWidth;

// Sun
uniform bool sunEnabled;
uniform vec3 sunColor;
uniform float sunAzimuth;
uniform float sunElevation;
uniform float sunIntensity;
uniform float sunGlare;
uniform float sunSize;

// Noise

struct NoiseLayer
{
    float scale;
    float opacity;
    float upperThreshold;
    float lowerThreshold;
    int type;
};

uniform NoiseLayer uNoiseLayers[MAX_NOISE_LAYERS];
uniform int uNoiseLayerCount;

// Clouds
struct Cloud
{
    float altitude;
    float scale;
    float opacity;

    int noiseOffset;
    int noiseCount;
};

uniform bool cloudsEnabled;
uniform Cloud uCloudLayers[MAX_CLOUD_LAYERS];
uniform int uCloudLayerCount;

//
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

//#include "includes/sky_color.glsl"
//#include "includes/sun.glsl"
//#include "includes/clouds.glsl"

void main()
{
    vec3 direction;

    if (exportMode) // Export mode
    {
        vec2 uv = (gl_FragCoord.xy / uResolution) * 2.0 - 1.0;
        direction = getCubemapDirection(uv, exportFace);
    }
    else // Editor(camera) mode
    {
        vec2 uv = (gl_FragCoord.xy / uResolution) * 2.0 - 1.0;

        uv.x *= uResolution.x / uResolution.y;

        float fov = radians(uCameraFov);
        float distance = 1.0 / tan(fov * 0.5);

        float yaw = radians(uCameraAngles.x);
        float pitch = radians(uCameraAngles.y);

        direction = normalize(vec3(uv.x, uv.y, -distance));

        mat3 pitchRotation = mat3(
            1.0, 0.0, 0.0,
            0.0, cos(pitch), -sin(pitch),
            0.0, sin(pitch), cos(pitch)
        );

        mat3 yawRotation = mat3(
            cos(yaw), 0.0, sin(yaw),
            0.0, 1.0, 0.0,
            -sin(yaw), 0.0, cos(yaw)
        );

        direction = yawRotation * pitchRotation * direction;
    }

    vec3 color = getSkyColor(direction);

    if (sunEnabled)
        color = getSun(color, direction);
    if (cloudsEnabled)
        color = getClouds(color, direction);

    FragColor = vec4(color, 1.0);
}