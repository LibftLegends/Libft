#include "../../Modules/Audio/Device/device.hpp"
#include <chrono>
#include <thread>
#include <cstdio>

int main()
{
    ft_audio_device device;
    int16_t silence[8192]{};
    uint32_t cycle = 0;
    while (cycle < 3)
    {
        int32_t status = device.initialize(48000, 512);
        if (status)
        {
            std::printf("Audio device initialization failed %d\n", status);
            return (1);
        }
        if (device.submit_pcm({silence,8192}) || device.queued_frames() != 4096 || device.start())
            return (2);
        auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
        while (device.queued_frames() && std::chrono::steady_clock::now() < deadline)
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        if (device.queued_frames() || device.stop() || device.destroy())
            return (3);
        cycle++;
    }
    std::puts("Three silent 4096-frame device cycles drained at 48 kHz");
    return (0);
}
