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

vec3 getClouds(const vec3 skyColor, const vec3 direction)
{
    vec3 color = skyColor;

    for (
        int cloudIndex = 0;
        cloudIndex < uCloudLayerCount;
        cloudIndex++
    ){
        Cloud cloud = uCloudLayers[cloudIndex];

        if (direction.y > 0.0)
        {
            float t = cloud.altitude / direction.y;

            vec3 intersection = direction * t;
            vec2 cloudUV = intersection.xz * cloud.scale * 0.01;

            // additive cloud noise for each cloud
            float totalNoise = 0.0;

            for (
                int noiseIndex = 0;
                noiseIndex < cloud.noiseCount;
                noiseIndex++
            ){
                int index = cloud.noiseOffset + noiseIndex;

                NoiseLayer noise = uNoiseLayers[index];

                float value = evaluateNoise(
                    cloudUV * noise.scale,
                    noise
                );

                totalNoise += value * noise.opacity;
            }

            float alpha = clamp(totalNoise * cloud.opacity, 0.0, 1.0);
        
            vec3 cloudColor = vec3(1.0);
            color = mix(color, cloudColor, alpha);
        }
    }

    return color;
}