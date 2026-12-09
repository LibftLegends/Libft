#include "../../../Modules/DUMB/sound_device.hpp"
#include <cstdio>
#include <memory>

int main(int argument_count, char **arguments)
{
    if (argument_count != 2)
    {
        std::fprintf(stderr, "Expected the path to a 16-bit PCM WAV fixture.\n");
        return (1);
    }
    ft_sound_clip clip;
    if (clip.initialize() != FT_ERR_SUCCESS || clip.load_wav(arguments[1]) != FT_ERR_SUCCESS)
    {
        std::fprintf(stderr, "Failed to load the WAV fixture.\n");
        return (2);
    }
    const ft_sound_spec *clip_spec = clip.get_spec();
    if (clip_spec == ft_nullptr || clip.get_size() == 0U)
        return (2);
    constexpr int32_t PERIOD_FRAMES = 128;
    const ft_sound_spec spec{clip_spec->freq, clip_spec->channels, PERIOD_FRAMES,
        ft_nullptr, ft_nullptr};
    std::unique_ptr<ft_sound_device> device(ft_create_sound_device());
    if (!device || device->open(&spec) != FT_ERR_SUCCESS)
    {
        std::fprintf(stderr, "Failed to open the audio device.\n");
        return (3);
    }
    device->play(&clip);
    device->stop();
    device->play(&clip);
    device->close();
    return (0);
}
