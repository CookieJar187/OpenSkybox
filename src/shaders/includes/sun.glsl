vec3 getSunDirection(float azimuth, float elevation)
{
    return normalize(vec3(
        cos(elevation) * sin(azimuth),
        sin(elevation),
        -cos(elevation) * cos(azimuth)
    ));
}

vec3 getSun(const vec3 skyColor, const vec3 direction)
{
    vec3 color = skyColor;

    if (sunEnabled)
    {
        vec3 sunDirection = getSunDirection(sunAzimuth, sunElevation);

        float cosAngle = dot(direction, sunDirection);

        // Sun radius in radians
        float radius = radians(sunSize);

        float disk = smoothstep(
            cos(radius + radians(0.1)),
            cos(radius),
            cosAngle
        );

        color += sunColor * disk * sunIntensity;

        // Sun glare
        float glareRadius = radius * 5.0;

        float glow = 1.0 - smoothstep(
            radius,
            glareRadius,
            acos(clamp(cosAngle, -1.0, 1.0))
        );

        color += sunColor * glow * sunIntensity * sunGlare;
    }

    return color;
}