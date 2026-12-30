#include "spatial.hpp"
#include <cmath>

static ft_bool finite_position(ft_audio_position value) noexcept
{
    return (std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z));
}

// Scale before squaring so both tiny and very large axes can be normalized.
static double normalize(ft_audio_position &vector) noexcept
{
    const double scale = std::fmax(std::abs(vector.x),
        std::fmax(std::abs(vector.y), std::abs(vector.z)));

    if (scale <= 0.0)
        return (0.0);
    vector.x /= scale;
    vector.y /= scale;
    vector.z /= scale;
    const double length = std::sqrt(vector.x * vector.x + vector.y * vector.y
        + vector.z * vector.z);
    vector.x /= length;
    vector.y /= length;
    vector.z /= length;
    return (scale * length);
}

static uint32_t channel_gain(double value) noexcept
{
    if (value <= 0.0)
        return (0U);
    if (value >= 1.0)
        return (FT_MIXER_UNITY);
    return (static_cast<uint32_t>(value * FT_MIXER_UNITY + 0.5));
}

int32_t audio_spatial_gains(const ft_audio_listener &listener, const ft_audio_source &source,
    ft_stereo_gain &output) noexcept
{
    ft_audio_position right = listener.right;

    if (!finite_position(listener.position) || !finite_position(source.position)
        || !finite_position(right) || !std::isfinite(source.inner_radius)
        || !std::isfinite(source.outer_radius) || source.inner_radius < 0.0
        || source.outer_radius <= source.inner_radius || normalize(right) <= 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_audio_position direction = {source.position.x - listener.position.x,
        source.position.y - listener.position.y, source.position.z - listener.position.z};
    if (!finite_position(direction))
        return (FT_ERR_OUT_OF_RANGE);
    const double distance = normalize(direction);
    if (distance >= source.outer_radius)
    {
        output = {0U, 0U};
        return (FT_ERR_SUCCESS);
    }
    double level = 1.0;
    double pan = direction.x * right.x + direction.y * right.y + direction.z * right.z;

    // Cross the listener smoothly instead of switching ears at the origin.
    if (distance < source.inner_radius)
        pan *= distance / source.inner_radius;
    if (distance > source.inner_radius)
        level = (source.outer_radius - distance) / (source.outer_radius - source.inner_radius);
    const double left = level * (1.0 - std::fmax(pan, 0.0));
    const double right_level = level * (1.0 + std::fmin(pan, 0.0));
    output = {channel_gain(left), channel_gain(right_level)};
    return (FT_ERR_SUCCESS);
}

int32_t audio_position_voice(ft_audio_mixer &mixer, uint64_t id,
    const ft_audio_listener &listener, const ft_audio_source &source,
    uint32_t transition_frames) noexcept
{
    ft_stereo_gain channels;
    const int32_t status = audio_spatial_gains(listener, source, channels);

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (mixer.fade_channels(id, channels, transition_frames));
}
