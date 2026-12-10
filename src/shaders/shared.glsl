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
    float altitude;
    float scale;
    float opacity;

    int noiseOffset;
    int noiseCount;
};