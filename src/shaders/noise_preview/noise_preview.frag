#version 330 core

//#include "../shared.glsl"
//#include "../includes/noise/noise.glsl"

out vec4 FragColor;

uniform NoiseLayer uNoiseLayer;

void main()
{
    vec2 uv = gl_FragCoord.xy / 1024;

    float noise = evaluateNoise(uv, uNoiseLayer);

    FragColor = vec4(vec3(noise), 1.0);
}