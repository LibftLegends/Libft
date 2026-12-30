#include "../../Modules/Audio/Mixer/mixer.hpp"

// Replace the loop over four stereo frames, without needing a sound device.
int main()
{
    static constexpr int16_t first[] = {8000, 0};
    static constexpr int16_t second[] = {0, 8000};
    ft_audio_mixer mixer;
    int16_t output[8] = {};

    if (mixer.initialize() != FT_ERR_SUCCESS
        || mixer.play(1U, {first, 2U}, FT_MIXER_UNITY, FT_TRUE) != FT_ERR_SUCCESS
        || mixer.play(2U, {second, 2U}, 0U, FT_TRUE) != FT_ERR_SUCCESS)
        return (1);
    if (mixer.fade_out(1U, 4U) != FT_ERR_SUCCESS
        || mixer.fade_gain(2U, FT_MIXER_UNITY, 4U) != FT_ERR_SUCCESS
        || mixer.mix(output, 8U) != FT_ERR_SUCCESS)
        return (1);
    uint32_t frame = 0U;

    while (frame < 4U)
    {
        if (output[frame * 2U] != static_cast<int32_t>(3U - frame) * 2000
            || output[frame * 2U + 1U] != static_cast<int32_t>(frame + 1U) * 2000)
            return (1);
        ++frame;
    }
    if (mixer.active_count() != 1U || mixer.stop(2U) != FT_ERR_SUCCESS)
        return (1);
    return (0);
}
