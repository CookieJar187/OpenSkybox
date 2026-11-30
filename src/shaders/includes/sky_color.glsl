vec3 getSkyColor(const vec3 direction)
{
    vec3 color;

    if (atmosphereMode == 0)
    {
        // Solid Color
        color = solidColor;
    }
    else if (atmosphereMode == 1)
    {
        // Two-Color Gradient
        float blend = smoothstep(
            transitionPosition - transitionWidth * 0.5,
            transitionPosition + transitionWidth * 0.5,
            direction.y
        );

        color = mix(nadirColor, zenithColor, blend);
    }
    else if (atmosphereMode == 2)
    {
        // Three-Color Gradient
        float lowerBlend = smoothstep(
            lowerTransitionPosition - lowerTransitionWidth * 0.5,
            lowerTransitionPosition + lowerTransitionWidth * 0.5,
            direction.y
        );

        float upperBlend = smoothstep(
            upperTransitionPosition - upperTransitionWidth * 0.5,
            upperTransitionPosition + upperTransitionWidth * 0.5,
            direction.y
        );

        vec3 lowerColor = mix(nadirColor, horizonColor, lowerBlend);

        color = mix(lowerColor, zenithColor, upperBlend);
    }

    // sun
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