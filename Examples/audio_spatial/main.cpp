#include "../../Modules/Audio/Spatial/spatial.hpp"
#include <cstdio>

// Walk one looping, centered source past the listener, without opening a device.
int main()
{
    const int16_t marker[] = {1000, 1000};
    const ft_audio_listener listener = {};
    ft_audio_source source = {{}, 2.0, 6.0};
    ft_audio_mixer mixer;
    int32_t x = -6;

    if (mixer.initialize() != FT_ERR_SUCCESS
        || mixer.play(1U, {marker, 2U}, FT_MIXER_UNITY, FT_TRUE) != FT_ERR_SUCCESS)
        return (1);
    std::puts("   X   Left  Right");
    while (x <= 6)
    {
        int16_t frame[2] = {};

        source.position.x = x;
        if (audio_position_voice(mixer, 1U, listener, source) != FT_ERR_SUCCESS
            || mixer.mix(frame, 2U) != FT_ERR_SUCCESS)
            return (2);
        std::printf("%4d %6d %6d\n", x, frame[0], frame[1]);
        if ((x == -2 && (frame[0] != 1000 || frame[1] != 0))
            || (x == 0 && (frame[0] != 1000 || frame[1] != 1000))
            || (x == 2 && (frame[0] != 0 || frame[1] != 1000)))
            return (3);
        ++x;
    }
    return (0);
}
