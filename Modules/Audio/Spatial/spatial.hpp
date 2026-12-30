#ifndef FT_AUDIO_SPATIAL_HPP
# define FT_AUDIO_SPATIAL_HPP

#include "../Mixer/mixer.hpp"

struct ft_audio_position
{
    double x;
    double y;
    double z;
};

struct ft_audio_listener
{
    ft_audio_position position = {};
    ft_audio_position right = {1.0, 0.0, 0.0};
};

struct ft_audio_source
{
    ft_audio_position position = {};
    double inner_radius = 1.0;
    double outer_radius = 20.0;
};

// One world unit convention for both positions and radii. Right need not be unit length.
int32_t audio_spatial_gains(const ft_audio_listener &listener, const ft_audio_source &source,
    ft_stereo_gain &output) noexcept;
int32_t audio_position_voice(ft_audio_mixer &mixer, uint64_t id,
    const ft_audio_listener &listener, const ft_audio_source &source,
    uint32_t transition_frames = 0U) noexcept;

#endif
