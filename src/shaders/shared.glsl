struct NoiseLayer
{
    float scale;
    float opacity;

    float upperThreshold;
    float lowerThreshold;

    int type;
};

struct Cloud
{
    vec3 color;

    float altitude;
    float scale;
    float opacity;

    int noiseOffset;
    int noiseCount;
};