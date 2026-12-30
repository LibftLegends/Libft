#include "../../Modules/Audio/Device/device.hpp"
#include <chrono>
#include <cstdio>
#include <thread>

// Send only silence. Observe the queue draining beyond initial priming.
int main()
{
    ft_audio_mixer mixer;
    ft_audio_device device;

    if (mixer.initialize() != FT_ERR_SUCCESS)
        return (1);
    const int32_t status = device.initialize(48000, 256);
    if (status != FT_ERR_SUCCESS)
    {
        std::fprintf(stderr, "Audio output open failed (%d).\n", status);
        return (2);
    }
    uint32_t pass = 0U;
    while (pass < 2U)
    {
        int32_t queued;
        if (!pass)
            queued = device.submit(mixer, FT_AUDIO_QUEUE_FRAMES);
        else
        {
            static constexpr int16_t silence[FT_AUDIO_QUEUE_FRAMES * 2U] = {};
            queued = device.submit_pcm({silence, FT_AUDIO_QUEUE_FRAMES * 2U});
        }
        if (queued != FT_ERR_SUCCESS || device.start() != FT_ERR_SUCCESS)
            return (3);
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
        while (device.queued_frames() != 0U)
        {
            if (std::chrono::steady_clock::now() >= deadline)
                return (4);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        if (device.stop() != FT_ERR_SUCCESS)
            return (5);
        ++pass;
    }
    if (device.destroy() != FT_ERR_SUCCESS)
        return (6);
    std::puts("Two silent streams drained and the device closed.");
    return (0);
}
