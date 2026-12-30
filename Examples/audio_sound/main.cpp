#include "../../Modules/Audio/Sound/sound.hpp"
#include <cstdio>

int main(int argc, char **argv)
{
    ft_audio_mixer mixer;
    const int16_t hit[] = {12000, -12000, 3000, -3000};
    int16_t output[4] = {};

    if (argc > 2 || mixer.initialize() != FT_ERR_SUCCESS)
        return (1);
    {
        ft_sound sound;
        int32_t status = sound.initialize(48000);

        if (status != FT_ERR_SUCCESS)
            return (1);
        if (argc == 2)
            status = sound.load_wav(argv[1]);
        else
            status = sound.assign({hit, 4U});
        if (status != FT_ERR_SUCCESS)
        {
            std::fprintf(stderr, "Sound load failed (%d).\n", status);
            return (2);
        }
        if (sound.play(mixer, 1U) != FT_ERR_SUCCESS
            || sound.play(mixer, 2U, 500U) != FT_ERR_SUCCESS)
            return (3);
    }
    // Both voices retain their samples after the sound leaves scope.
    if (mixer.mix(output, 4U) != FT_ERR_SUCCESS)
        return (4);
    if (argc == 1 && (output[0] != 18000 || output[1] != -18000
            || output[2] != 4500 || output[3] != -4500 || mixer.active_count()))
        return (5);
    std::printf("First stereo frame (%d, %d)\n", output[0], output[1]);
    return (0);
}
