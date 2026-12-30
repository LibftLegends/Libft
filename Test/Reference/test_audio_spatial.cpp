#include "../../Modules/Audio/Spatial/spatial.hpp"
#include <cmath>
#include <cstdio>
#include <random>

static double coordinate(std::mt19937_64 &random)
{
    return (static_cast<double>(random() % 20001U) / 1000.0 - 10.0);
}

// A floor-plane orbit with changing height and listener yaw. Compute the
// projection analytically, without normalizing either input vector.
static int32_t check_position(std::mt19937_64 &random, uint32_t step)
{
    const double yaw = coordinate(random);
    const double azimuth = coordinate(random);
    const double scale = 11.0 + coordinate(random);
    const double radius = 10.0 + coordinate(random);
    const double height = coordinate(random);
    const ft_audio_listener listener = {{coordinate(random), coordinate(random), coordinate(random)},
        {std::cos(yaw) * scale, 0.0, std::sin(yaw) * scale}};
    const ft_audio_source source = {{listener.position.x + radius * std::cos(azimuth),
        listener.position.y + height, listener.position.z + radius * std::sin(azimuth)},
        4.0, 16.0};
    ft_stereo_gain channels;

    if (audio_spatial_gains(listener, source, channels) != FT_ERR_SUCCESS)
        return (1);
    const double distance = std::hypot(radius, height);
    const double level = std::fmax(0.0, std::fmin(1.0, (16.0 - distance) / 12.0));
    const double lateral = radius * std::cos(azimuth - yaw) / std::fmax(4.0, distance);
    const double left = 1000.0 * level * std::fmin(1.0, 1.0 - lateral);
    const double right = 1000.0 * level * std::fmin(1.0, 1.0 + lateral);
    if (std::abs(left - channels.left) > 0.500001 || std::abs(right - channels.right) > 0.500001)
    {
        std::fprintf(stderr, "Spatial mismatch at step %u\n", step);
        return (1);
    }
    return (0);
}

int main()
{
    std::mt19937_64 random(48051U);
    uint32_t index = 0U;

    while (index < 100000U)
    {
        if (check_position(random, index))
            return (1);
        ++index;
    }
    std::puts("100000 spatial positions matched the analytic projection.");
    return (0);
}
