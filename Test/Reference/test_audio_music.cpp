#include "../../Modules/Audio/Music/music.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <random>

namespace
{
constexpr uint32_t LENGTH = 499U;

static int32_t read_at(void *context, uint64_t first, int16_t *output, ft_size_t count) noexcept
{
    if (!count || first >= LENGTH || count > LENGTH - first)
        return (FT_ERR_OUT_OF_RANGE);
    const int16_t *source = static_cast<const int16_t *>(context);
    std::memcpy(output, source + first * 2U, count * 2U * sizeof(int16_t));
    return (FT_ERR_SUCCESS);
}

struct model
{
    uint32_t position = 0U;
    uint32_t first = 0U;
    uint32_t end = 0U;
    int32_t gain = 1000;
    ft_bool playing = FT_FALSE;
};

static int32_t command(ft_music_stream &stream, model &state, std::mt19937 &rng)
{
    std::uniform_int_distribution<uint32_t> event(0U, 15U);
    std::uniform_int_distribution<uint32_t> frame(0U, LENGTH - 1U);
    const uint32_t action = event(rng);

    if (action == 0U)
    {
        state.playing = FT_FALSE;
        return (stream.pause());
    }
    if (action == 1U)
    {
        state.position = frame(rng);
        return (stream.seek(state.position));
    }
    if (action == 2U)
    {
        state.end = 0U;
        return (stream.clear_loop());
    }
    if (action == 3U)
    {
        state.position = 0U;
        state.playing = FT_FALSE;
        return (stream.stop());
    }
    if (action == 4U)
    {
        std::uniform_int_distribution<int32_t> level(0, 1000);
        state.gain = level(rng);
        return (stream.set_gain(static_cast<uint32_t>(state.gain)));
    }
    if (action <= 6U)
    {
        state.first = frame(rng);
        std::uniform_int_distribution<uint32_t> end(state.first + 1U, LENGTH);
        state.end = end(rng);
        return (stream.set_loop(state.first, state.end));
    }
    if (state.position == LENGTH)
        state.position = 0U;
    state.playing = FT_TRUE;
    return (stream.play());
}

static void advance(model &state, const int16_t *data, int16_t *block, uint32_t count)
{
    uint32_t index = 0U;
    while (state.playing && index < count)
    {
        const int32_t scaled = data[state.position * 2U + index % 2U] * state.gain;
        block[index] = static_cast<int16_t>(std::clamp<int32_t>(block[index] + scaled / 1000,
            INT16_MIN, INT16_MAX));
        ++index;
        if (!(index % 2U))
        {
            ++state.position;
            if (state.position == state.end)
                state.position = state.first;
            if (state.position == LENGTH)
                state.playing = FT_FALSE;
        }
    }
    return ;
}
}

int main()
{
    std::mt19937 rng(3207U);
    std::uniform_int_distribution<int32_t> pcm(INT16_MIN, INT16_MAX);
    std::uniform_int_distribution<uint32_t> size(1U, 257U);
    ft_music_stream stream;
    int16_t data[LENGTH * 2U] = {};
    model state;
    uint32_t index = 0U;

    while (index < LENGTH * 2U)
        data[index++] = static_cast<int16_t>(pcm(rng));
    if (stream.initialize({read_at, data, LENGTH}, 257U))
        return (1);
    uint32_t trial = 0U;
    while (trial < 20000U)
    {
        int16_t block[514] = {};
        int16_t expected[514] = {};
        const uint32_t count = size(rng) * 2U;

        if (command(stream, state, rng))
            return (1);
        index = 0U;
        while (index < count)
            block[index++] = static_cast<int16_t>(pcm(rng));
        std::memcpy(expected, block, sizeof(block));
        advance(state, data, expected, count);
        if (stream.mix(block, count) || stream.position() != state.position
            || stream.is_playing() != state.playing || std::memcmp(expected, block, sizeof(block)))
        {
            std::fprintf(stderr, "Stream mismatch at trial %u\n", trial);
            return (1);
        }
        ++trial;
    }
    std::puts("20000 stream commands and variable blocks matched frame-by-frame playback.");
    return (0);
}
