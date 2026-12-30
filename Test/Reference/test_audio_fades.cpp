#include "../../Modules/Audio/Mixer/mixer.hpp"
#include <cstdio>
#include <random>

namespace
{
struct scenario
{
    int16_t samples[10];
    uint32_t from;
    uint32_t to;
    uint32_t duration;
    uint32_t pan_duration;
    ft_stereo_gain channels;
    ft_stereo_gain target;
    ft_bool stop;
};

// Compute the nearest thousandth directly from absolute time. Exact ties round up.
static int64_t level(uint32_t from, uint32_t to, uint32_t time, uint32_t duration)
{
    if (time >= duration)
        return (to);
    const int64_t delta = static_cast<int64_t>(to) - from;
    const int64_t doubled = (static_cast<int64_t>(from) * duration + delta * time) * 2;

    return ((doubled / duration + 1) / 2);
}

static int16_t reference(const scenario *voices, uint32_t count, uint32_t sample,
    uint32_t master)
{
    const uint32_t time = sample / 2U + 1U;
    int64_t sum = 0;
    uint32_t index = 0U;

    while (index < count)
    {
        const scenario &v = voices[index++];
        int64_t balance;
        if (sample % 2U)
            balance = level(v.channels.right, v.target.right, time, v.pan_duration);
        else
            balance = level(v.channels.left, v.target.left, time, v.pan_duration);
        sum += v.samples[sample % 10U] * balance * level(v.from, v.to, time, v.duration);
    }
    sum = sum * master / 1000000000;
    if (sum < INT16_MIN)
        return (INT16_MIN);
    if (sum > INT16_MAX)
        return (INT16_MAX);
    return (static_cast<int16_t>(sum));
}

static int32_t prepare(ft_audio_mixer &mixer, uint64_t id, const scenario &v)
{
    if (mixer.play(id, {v.samples, 10U}, v.from, FT_TRUE) != FT_ERR_SUCCESS
        || mixer.set_channel_gain(id, v.channels) != FT_ERR_SUCCESS
        || mixer.fade_channels(id, v.target, v.pan_duration) != FT_ERR_SUCCESS)
        return (0);
    if (v.stop)
        return (mixer.fade_out(id, v.duration) == FT_ERR_SUCCESS);
    return (mixer.fade_gain(id, v.to, v.duration) == FT_ERR_SUCCESS);
}

static int32_t compare(std::mt19937 &rng, uint32_t count)
{
    ft_audio_mixer whole;
    ft_audio_mixer pieces;
    scenario voices[FT_MIXER_VOICES] = {};
    std::uniform_int_distribution<uint32_t> gain(0U, 1000U);
    std::uniform_int_distribution<uint32_t> duration(0U, 280U);
    std::uniform_int_distribution<int32_t> pcm(INT16_MIN, INT16_MAX);
    const uint32_t master = gain(rng);

    if (whole.initialize() || pieces.initialize()
        || whole.set_master_gain(master) || pieces.set_master_gain(master))
        return (0);
    uint32_t index = 0U;
    while (index < count)
    {
        scenario &v = voices[index];
        uint32_t sample = 0U;

        while (sample < 10U)
            v.samples[sample++] = static_cast<int16_t>(pcm(rng));
        v.from = gain(rng);
        v.stop = static_cast<ft_bool>(index % 3U == 1U);
        if (!v.stop)
            v.to = gain(rng);
        v.duration = duration(rng);
        v.pan_duration = duration(rng);
        v.channels = {gain(rng), gain(rng)};
        v.target = {gain(rng), gain(rng)};
        ++index;
        if (!prepare(whole, index, v) || !prepare(pieces, index, v))
            return (0);
    }
    int16_t output[512] = {};
    int16_t split[512] = {};
    uint32_t offset = 0U;
    std::uniform_int_distribution<uint32_t> chunk(1U, 31U);

    if (whole.mix(output, 512U))
        return (0);
    while (offset < 512U)
    {
        uint32_t size = chunk(rng) * 2U;

        if (size > 512U - offset)
            size = 512U - offset;
        if (pieces.mix(split + offset, size))
            return (0);
        offset += size;
        index = 0U;
        uint32_t active = count;
        while (index < count)
        {
            if (voices[index].stop && voices[index].duration <= offset / 2U)
                --active;
            ++index;
        }
        if (pieces.active_count() != active)
            return (0);
    }
    index = 0U;
    while (index < 512U)
    {
        if (output[index] != split[index]
            || output[index] != reference(voices, count, index, master))
            return (0);
        ++index;
    }
    return (whole.active_count() == pieces.active_count());
}
}

int main()
{
    std::mt19937 rng(1739U);
    uint32_t trial = 0U;

    while (trial < 1024U)
    {
        if (!compare(rng, trial % FT_MIXER_VOICES + 1U))
        {
            std::fprintf(stderr, "Fade comparison failed at trial %u\n", trial);
            return (1);
        }
        ++trial;
    }
    std::puts("524288 samples matched absolute-time fades and variable buffer sizes");
    return (0);
}
