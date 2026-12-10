//#include "utils.glsl"
//#include "value_noise.glsl"
//#include "perlin_noise.glsl"
//#include "voronoi_noise.glsl"
//#include "simplex_noise.glsl"

float evaluateNoise(
    vec2 uv,
    NoiseLayer noise
){
    float cloudNoise = valueNoise(uv);

    switch (noise.type) {

        case 0:
            cloudNoise = valueNoise(uv);
            break;
        case 1:
            cloudNoise = perlinNoise(uv);
            break;
        case 2:
            cloudNoise = voronoiNoise(uv);
            break;
        case 3:
            cloudNoise = simplexNoise(uv);
            break;
        default:
            cloudNoise = 1.0;
            break;
    }

    float alpha = smoothstep(
        noise.lowerThreshold,
        noise.upperThreshold,
        cloudNoise
    );

    return alpha;
}