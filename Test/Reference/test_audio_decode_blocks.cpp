#include "../../Modules/Audio/Streaming/streaming.hpp"
#include "../../Modules/Audio/AdaptiveMusic/adaptive_music.hpp"
#include <chrono>
#include <cstdio>

int main()
{
    uint8_t bytes[1024]{};
    int16_t output[1024]{};
    int16_t zero[1024]{};
    ft_raw_audio input{bytes,1024,2,FT_PCM_U8};
    ft_track_blend blend{};
    if (audio_transition(blend,65536,5120000))
        return (1);
    auto start = std::chrono::steady_clock::now();
    uint32_t block = 0;
    while (block < 10000)
    {
        if (audio_read_pcm(&input,0,output,512)
            || audio_blend(blend,zero,output,output,512))
            return (2);
        block++;
        if (output[1023] != -static_cast<int32_t>(32768 * block / 10000))
            return (3);
    }
    std::printf("5120000 stereo frames and ramp checks in %.3f ms\n",
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    return (0);
}
