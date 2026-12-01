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

    return color;
}