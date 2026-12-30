#include "../../Modules/Audio/WavStream/wav_stream.hpp"
#include <cstdio>
#include <cinttypes>

// Read a 48 kHz PCM WAV in blocks. This example never opens a sound device.
int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::fprintf(stderr, "Usage: wavstream-example path-to-48000-hz.wav\n");
        return (1);
    }
    ft_wav_reader file;
    ft_music_stream stream;

    if (file.initialize(argv[1], 48000) != FT_ERR_SUCCESS
        || stream.initialize(file.source(), 1024U) != FT_ERR_SUCCESS
        || stream.play() != FT_ERR_SUCCESS)
        return (1);
    int32_t peak = 0;
    while (stream.is_playing())
    {
        int16_t block[2048] = {};
        if (stream.mix(block, 2048U) != FT_ERR_SUCCESS)
            return (1);
        uint32_t index = 0U;
        while (index < 2048U)
        {
            int32_t magnitude = block[index++];
            if (magnitude < 0)
                magnitude = -magnitude;
            if (peak < magnitude)
                peak = magnitude;
        }
    }
    std::printf("%" PRIu64 " frames, peak %d\n", stream.position(), peak);
    if (stream.position() != file.source().frames || stream.destroy() != FT_ERR_SUCCESS
        || file.destroy() != FT_ERR_SUCCESS)
        return (1);
    return (0);
}
