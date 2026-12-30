#include "../../Modules/Audio/Device/device.hpp"
#include "../../Modules/Backends/DUMB/sound_device.hpp"
#include <atomic>
#include <chrono>
#include <cstring>
#include <cstdio>
#include <thread>

namespace
{
constexpr uint32_t TOTAL = 1048576U;
constexpr uint32_t PERIOD = 997U;

struct threaded_backend : ft_sound_device
{
    ft_sound_spec spec{};
    std::atomic<ft_bool> running{FT_FALSE};
    std::thread worker;
    uint32_t received = 0U;

    int32_t open(const ft_sound_spec *request) override
    {
        spec = *request;
        return (FT_ERR_SUCCESS);
    }

    void consume()
    {
        int16_t block[514] = {};
        uint32_t size = 1U;

        while (running.load() && received < TOTAL)
        {
            spec.callback(spec.userdata, reinterpret_cast<uint8_t *>(block),
                static_cast<int32_t>(size * 4U));
            uint32_t index = 0U;
            ft_bool silence = FT_FALSE;
            while (index < size)
            {
                const int32_t left = block[index * 2U];
                const int32_t right = block[index * 2U + 1U];
                const int32_t expected = static_cast<int32_t>(received % PERIOD) + 1;
                if (left == 0 && right == 0)
                    silence = FT_TRUE;
                else if (silence || left != expected || right != -expected)
                {
                    running.store(FT_FALSE);
                    return ;
                }
                else
                    ++received;
                ++index;
            }
            size = size % 257U + 1U;
            if (silence)
                std::this_thread::yield();
        }
        running.store(FT_FALSE);
        return ;
    }

    int32_t start_stream() override
    {
        running.store(FT_TRUE);
        worker = std::thread(&threaded_backend::consume, this);
        return (FT_ERR_SUCCESS);
    }

    void stop() override
    {
        running.store(FT_FALSE);
        if (worker.joinable())
            worker.join();
        return ;
    }

    void close() override
    {
        stop();
        return ;
    }

    void pause(int32_t) override
    {
        return ;
    }

    void play(const ft_sound_clip *) override
    {
        return ;
    }
};
}

static int32_t submit_block(ft_audio_device &device, ft_audio_mixer &mixer,
    uint32_t count, ft_bool processed)
{
    if (!processed)
        return (device.submit(mixer, count));
    int16_t block[2048] = {};
    if (count > 1024U || mixer.mix(block, count * 2U) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    const int32_t status = device.submit_pcm({block, count * 2U});
    std::memset(block, 0, sizeof(block));
    return (status);
}

static int32_t run_stream(ft_bool processed)
{
    int16_t samples[PERIOD * 2U] = {};
    threaded_backend backend;
    ft_audio_mixer mixer;
    ft_audio_device first;
    ft_audio_device device;
    uint32_t index = 0U;

    while (index < PERIOD)
    {
        const int32_t value = static_cast<int32_t>(index) + 1;
        samples[index * 2U] = static_cast<int16_t>(value);
        samples[index * 2U + 1U] = static_cast<int16_t>(-value);
        ++index;
    }
    if (backend.initialize() || mixer.initialize()
        || mixer.play(1U, {samples, PERIOD * 2U}, 1000U, FT_TRUE)
        || first.initialize(backend, 48000, 256) || submit_block(first, mixer, 1024U, processed)
        || first.start() || device.move(first))
        return (1);
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    uint32_t sent = 1024U;
    while (backend.running.load() && std::chrono::steady_clock::now() < deadline)
    {
        uint32_t count = 1U + sent % 503U;
        if (count > TOTAL - sent)
            count = TOTAL - sent;
        if (count && device.queued_frames() <= FT_AUDIO_QUEUE_FRAMES - count)
        {
            if (submit_block(device, mixer, count, processed) != FT_ERR_SUCCESS)
                return (2);
            sent += count;
        }
        else
            std::this_thread::yield();
    }
    if (device.stop() || sent != TOTAL || backend.received != TOTAL)
        return (3);
    return (0);
}

int main()
{
    if (run_stream(FT_FALSE) || run_stream(FT_TRUE))
        return (1);
    std::puts("1048576 stereo frames verified per submission path across concurrent refills.");
    return (0);
}
