vec3 getClouds(const vec3 skyColor, const vec3 direction)
{
    vec3 color = skyColor;

    float planeHeight = 10.0;

    if (direction.y > 0.0)
    {
        float t = planeHeight / direction.y;

        vec3 intersection = direction * t;
        vec2 cloudUV = intersection.xz * 0.1;

        float cloudNoise = valueNoise(cloudUV);

        float alpha = smoothstep(0.4, 0.7, cloudNoise);

        vec3 cloudColor = vec3(1.0);

        color = mix(color, cloudColor, alpha);
    }

    return color;
}