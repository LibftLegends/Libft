#include "../../Modules/Audio/Streaming/streaming.hpp"
#include "../../Modules/Audio/AdaptiveMusic/adaptive_music.hpp"
#include <chrono>
#include <cstdio>
#include <functional>
#include <thread>

namespace
{
constexpr uint32_t BLOCKS = 10000U;
constexpr uint32_t FRAMES = 512U;
constexpr uint64_t START = UINT64_MAX - BLOCKS * FRAMES;

struct decode_pair
{
    ft_decode_block blocks[2]{};
    int16_t samples[2][2 * FRAMES]{};
    std::atomic<ft_bool> stop{FT_FALSE};
    std::atomic<ft_bool> hold_first{FT_TRUE};
    std::atomic<uint32_t> reads{0U};
    ft_bool fail[2]{};
};

static int32_t read_counter(void *context, uint64_t first, int16_t *output, ft_size_t frames) noexcept
{
    decode_pair &pair = *static_cast<decode_pair *>(context);
    if (first < START || frames != FRAMES || (first - START) % FRAMES)
        return (FT_ERR_INVALID_ARGUMENT);
    pair.reads++;
    while (first == START && pair.hold_first.load())
        std::this_thread::yield();
    const uint64_t slot = (first - START) / FRAMES % 2U;
    if (pair.fail[slot])
    {
        output[0] = -1;
        if (slot)
            return (FT_ERR_INVALID_OPERATION);
        return (FT_ERR_IO);
    }
    ft_size_t index = 0;
    while (index < frames)
    {
        const int16_t value = static_cast<int16_t>((first + index) % 32767U);
        output[2 * index] = value;
        output[2 * index + 1] = static_cast<int16_t>(-value);
        index++;
    }
    return (FT_ERR_SUCCESS);
}

static void worker(decode_pair &pair)
{
    while (!pair.stop.load())
    {
        if (!audio_decode_work(pair.blocks[0]) && !audio_decode_work(pair.blocks[1]))
            std::this_thread::yield();
    }
    return ;
}

static int32_t queue_block(decode_pair &pair, uint32_t number, ft_bool fail)
{
    const uint32_t slot = number % 2U;
    pair.fail[slot] = fail;
    return (audio_queue_decode(pair.blocks[slot], {read_counter, &pair, UINT64_MAX},
        START + number * FRAMES, pair.samples[slot], 2U * FRAMES, FRAMES));
}

static int32_t consume(decode_pair &pair)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    if (queue_block(pair, 0, FT_FALSE) || queue_block(pair, 1, FT_FALSE))
        return (4);
    // Force the second result to arrive while the first reader owns its buffer.
    while (pair.blocks[1].phase.load() != FT_DECODE_READY || pair.blocks[0].phase.load() != FT_DECODE_BUSY)
    {
        if (std::chrono::steady_clock::now() >= deadline)
            return (5);
        std::this_thread::yield();
    }
    const int16_t sentinel = 42;
    ft_pcm_view view{&sentinel, 1};
    if (audio_collect_decode(pair.blocks[0], view) != FT_ERR_INVALID_OPERATION
        || view.samples != &sentinel || view.count != 1)
        return (6);
    pair.hold_first.store(FT_FALSE);
    uint32_t number = 0;
    uint32_t retries = 0;
    while (number < BLOCKS)
    {
        const uint32_t slot = number % 2U;
        while (pair.blocks[slot].phase.load() != FT_DECODE_READY)
        {
            if (std::chrono::steady_clock::now() >= deadline)
                return (7);
            std::this_thread::yield();
        }
        view = {&sentinel, 1};
        const int32_t status = audio_collect_decode(pair.blocks[slot], view);
        if (pair.fail[slot])
        {
            int32_t expected = FT_ERR_IO;
            if (slot)
                expected = FT_ERR_INVALID_OPERATION;
            if (status != expected || view.samples != &sentinel || view.count != 1
                || queue_block(pair, number, FT_FALSE))
                return (8);
            retries++;
            continue ;
        }
        if (status || view.samples != pair.samples[slot] || view.count != 2U * FRAMES)
            return (9);
        uint32_t index = 0;
        while (index < FRAMES)
        {
            const int32_t value = static_cast<int32_t>((START + number * FRAMES + index) % 32767U);
            if (view.samples[2 * index] != value || view.samples[2 * index + 1] != -value)
                return (10);
            index++;
        }
        const uint32_t next = number + 2U;
        if (next < BLOCKS && queue_block(pair, next, next % 97U == 0U))
            return (11);
        number++;
    }
    if (retries != (BLOCKS - 1U) / 97U || pair.reads.load() != BLOCKS + retries)
        return (12);
    std::printf("%u double-buffered blocks, %u reader retries\n", BLOCKS, retries);
    return (0);
}

static int32_t verify_blend_buffers()
{
    int16_t first[34]{};
    int16_t second[34]{};
    int16_t reference[34]{};
    int16_t in_first[34]{};
    int16_t in_second[34]{};
    uint32_t index = 0;
    while (index < 34U)
    {
        first[index] = static_cast<int16_t>(INT16_MIN + static_cast<int32_t>(index) * 157);
        second[index] = static_cast<int16_t>(INT16_MAX - static_cast<int32_t>(index) * 173);
        in_first[index] = first[index];
        in_second[index] = second[index];
        index++;
    }
    ft_track_blend blend{};
    if (audio_transition(blend, 65536U, 17U))
        return (13);
    ft_track_blend left = blend;
    ft_track_blend right = blend;
    if (audio_blend(blend, first, second, reference, 17U)
        || audio_blend(left, in_first, second, in_first, 6U)
        || audio_blend(left, in_first + 12, second + 12, in_first + 12, 11U)
        || audio_blend(right, first, in_second, in_second, 17U))
        return (14);
    index = 0;
    while (index < 34U)
    {
        if (reference[index] != in_first[index] || reference[index] != in_second[index])
            return (15);
        index++;
    }
    if (left.remaining || right.remaining || left.mix != 65536U || right.mix != left.mix)
        return (16);
    return (0);
}

static int32_t verify_workers()
{
    decode_pair pair{};
    std::thread first(worker, std::ref(pair));
    std::thread second(worker, std::ref(pair));
    const int32_t status = consume(pair);
    pair.stop.store(FT_TRUE);
    pair.hold_first.store(FT_FALSE);
    first.join();
    second.join();
    return (status);
}
}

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
    const int32_t status = verify_blend_buffers();
    if (status)
        return (status);
    return (verify_workers());
}
