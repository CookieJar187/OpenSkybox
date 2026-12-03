vec3 getClouds(const vec3 skyColor, const vec3 direction)
{
    vec3 color = skyColor;

    for (int i = 0; i < uCloudLayerCount; i++)
    {
        Cloud layer = uCloudLayers[i];

        if (!layer.enabled)
            continue;

        if (direction.y > 0.0)
        {
            float t = layer.altitude / direction.y;

            vec3 intersection = direction * t;
            vec2 cloudUV = intersection.xz * layer.scale * 0.01;

            float cloudNoise = valueNoise(cloudUV);

            float alpha = smoothstep(0.4, 0.7, cloudNoise);
            alpha *= layer.opacity;

            vec3 cloudColor = vec3(1.0);

            color = mix(color, cloudColor, alpha);
        }
    }

    return color;
}