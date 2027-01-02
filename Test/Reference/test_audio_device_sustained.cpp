#include "../../Modules/Audio/Device/device.hpp"
#include "../../Modules/Backends/DUMB/sound_device.hpp"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <memory>
#include <thread>

namespace
{
using steady = std::chrono::steady_clock;
constexpr uint32_t RATE = 48000U;
constexpr uint32_t TOTAL = RATE * 20U;
constexpr uint32_t TARGET = 4096U;

// The real output buffer is always silent. Only the private scratch buffer
// receives the numbered frames used to detect gaps, swaps and repeats.
struct silent_monitor final : ft_sound_device
{
    std::unique_ptr<ft_sound_device> output{ft_create_sound_device()};
    ft_sound_spec source{};
    int16_t scratch[FT_AUDIO_QUEUE_FRAMES * 2U]{};
    steady::time_point last{};
    double maximum_gap_ms = 0;
    uint32_t calls = 0;
    uint32_t received = 0;
    uint32_t missing = 0;
    uint32_t corrupt = 0;

    static void consume(void *context, uint8_t *bytes, int32_t length)
    {
        silent_monitor &monitor = *static_cast<silent_monitor *>(context);
        if (!bytes || length <= 0)
        {
            ++monitor.corrupt;
            return ;
        }
        std::memset(bytes, 0, static_cast<size_t>(length));
        if (length % 4 || static_cast<size_t>(length) > sizeof(monitor.scratch))
        {
            ++monitor.corrupt;
            return ;
        }
        const auto now = steady::now();
        if (monitor.calls)
        {
            const double gap = std::chrono::duration<double, std::milli>(now - monitor.last).count();
            if (gap > monitor.maximum_gap_ms)
                monitor.maximum_gap_ms = gap;
        }
        monitor.last = now;
        ++monitor.calls;
        monitor.source.callback(monitor.source.userdata,
            reinterpret_cast<uint8_t *>(monitor.scratch), length);
        int32_t index = 0;
        while (index < length / 2)
        {
            const int32_t left = monitor.scratch[index++];
            const int32_t right = monitor.scratch[index++];
            if (!left && !right)
            {
                if (monitor.received < TOTAL)
                    ++monitor.missing;
                continue;
            }
            const int32_t expected = static_cast<int32_t>(monitor.received % 30000U) + 1;
            if (left != expected || right != -expected || monitor.received >= TOTAL)
                ++monitor.corrupt;
            ++monitor.received;
        }
        return ;
    }

    int32_t open(const ft_sound_spec *request) override
    {
        source = *request;
        ft_sound_spec spec = source;
        spec.callback = consume;
        spec.userdata = this;
        return (output->open(&spec));
    }

    int32_t start_stream() override
    {
        return (output->start_stream());
    }

    void stop() override
    {
        output->stop();
        return ;
    }

    void close() override
    {
        output->close();
        return ;
    }

    void pause(int32_t value) override
    {
        output->pause(value);
        return ;
    }

    void play(const ft_sound_clip *) override
    {
        return ;
    }
};

static int32_t run_period(int32_t period)
{
    silent_monitor monitor;
    ft_audio_device device;
    if (!monitor.output || monitor.initialize() || device.initialize(monitor, RATE, period))
        return (1);
    int16_t samples[TARGET * 2U]{};
    uint32_t sent = 0;
    const auto start = steady::now();
    const auto deadline = start + std::chrono::seconds(30);
    while (sent < TOTAL || device.queued_frames())
    {
        if (steady::now() >= deadline)
            break;
        const uint32_t queued = device.queued_frames();
        if (queued > TARGET)
            return (3);
        uint32_t count = TARGET - queued;
        if (count > TOTAL - sent)
            count = TOTAL - sent;
        if (!count)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            continue;
        }
        uint32_t index = 0;
        while (index < count)
        {
            const int32_t tag = static_cast<int32_t>((sent + index) % 30000U) + 1;
            samples[index * 2U] = static_cast<int16_t>(tag);
            samples[index * 2U + 1U] = static_cast<int16_t>(-tag);
            ++index;
        }
        if (device.submit_pcm({samples, count * 2U}) || (!sent && device.start()))
            return (4);
        sent += count;
    }
    // Read callback statistics only after shutdown has joined the backend.
    if (device.stop() || device.destroy())
        return (5);
    const double seconds = std::chrono::duration<double>(steady::now() - start).count();
    std::printf("Period %d, %.3f s, %u callbacks, %u frames, %u missing, %u corrupt, max gap %.3f ms\n",
        period, seconds, monitor.calls, monitor.received, monitor.missing,
        monitor.corrupt, monitor.maximum_gap_ms);
    std::fflush(stdout);
    if (sent != TOTAL || monitor.received != TOTAL)
        return (2);
    if (monitor.missing || monitor.corrupt || seconds < 19.0 || seconds > 21.0)
        return (6);
    return (0);
}
}

int main()
{
    int32_t failure = 0;
    int32_t period = 256;
    while (period <= 1024)
    {
        const int32_t status = run_period(period);
        if (status)
        {
            std::fprintf(stderr, "Silent device check failed for period %d with status %d\n",
                period, status);
            failure = status;
        }
        period *= 2;
    }
    return (failure);
}
