#include "../../Modules/Audio/Sound/sound.hpp"

// Load an optional short effect for a 48 kHz game, or convert a known stereo pair.
int main(int argc, char **argv)
{
    static constexpr int16_t input[] = {-100, 100, 100, -100};
    ft_audio_mixer mixer;
    ft_sound sound;
    int16_t output[8] = {};

    if (mixer.initialize() != FT_ERR_SUCCESS || sound.initialize(48000) != FT_ERR_SUCCESS)
        return (1);
    if (argc > 1)
    {
        if (sound.load_wav_resampled(argv[1], 48000U * 5U) != FT_ERR_SUCCESS)
            return (1);
    }
    else if (sound.assign_resampled({input, 4U}, 24000, 4U) != FT_ERR_SUCCESS)
        return (1);
    if (sound.play(mixer, 1U) != FT_ERR_SUCCESS || mixer.mix(output, 8U) != FT_ERR_SUCCESS)
        return (1);
    if (argc == 1 && (sound.frame_count() != 4U || output[0] != -100 || output[1] != 100
        || output[2] != 0 || output[3] != 0 || output[4] != 100 || output[7] != -100))
        return (1);
    return (0);
}
