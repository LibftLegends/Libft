#include "../../Modules/Audio/Sound/sound.hpp"
#include <cmath>
#include <cstdio>
#include <cinttypes>
#include <random>
#include <vector>

namespace
{
// Integrate a piecewise constant signal from the origin to an absolute tick.
// Taking the difference of two prefix integrals gives the area of any interval.
static int64_t integral(const std::vector<int64_t> &prefix, uint64_t tick, uint32_t rate)
{
    const uint64_t frame = tick / rate;
    const int64_t partial = static_cast<int64_t>(tick % rate);
    int64_t sum = prefix[frame] * rate;

    if (partial)
        sum += partial * (prefix[frame + 1U] - prefix[frame]);
    return (sum);
}

static int16_t expected(const std::vector<int64_t> &prefix, uint32_t from,
    uint32_t to, uint64_t index)
{
    const uint64_t end = (prefix.size() - 1U) * static_cast<uint64_t>(to);
    const uint64_t start = index * from;
    uint64_t stop = start + from;
    if (to > from)
    {
        // The average over one source period is linear between adjacent frames.
        stop = start + to;
        if (stop > end)
            return (static_cast<int16_t>(prefix.back() - prefix[prefix.size() - 2U]));
    }
    if (stop > end)
        stop = end;
    const int64_t area = integral(prefix, stop, to) - integral(prefix, start, to);
    return (static_cast<int16_t>(std::lround(static_cast<double>(area)
        / static_cast<double>(stop - start))));
}

static int32_t compare(std::mt19937 &rng, uint32_t frames, uint32_t from,
    uint32_t to, uint64_t &checked)
{
    ft_audio_mixer mixer;
    ft_sound sound;
    std::uniform_int_distribution<int32_t> pcm(INT16_MIN, INT16_MAX);
    const uint64_t ticks = static_cast<uint64_t>(frames) * to;
    const uint32_t length = static_cast<uint32_t>((ticks + from - 1U) / from);
    std::vector<int16_t> input(frames * 2U);
    std::vector<int16_t> output(length * 2U);
    std::vector<int64_t> prefix[2];
    prefix[0].push_back(0);
    prefix[1].push_back(0);
    uint32_t index = 0U;

    while (index < input.size())
    {
        input[index] = static_cast<int16_t>(pcm(rng));
        std::vector<int64_t> &channel = prefix[index % 2U];
        channel.push_back(channel.back() + input[index]);
        ++index;
    }
    if (mixer.initialize() || sound.initialize(static_cast<int32_t>(to))
        || sound.assign_resampled({input.data(), input.size()}, static_cast<int32_t>(from), length)
        || sound.frame_count() != length || sound.play(mixer, 1U)
        || mixer.mix(output.data(), output.size()) || mixer.active_count())
        return (0);
    index = 0U;
    while (index < output.size())
    {
        if (output[index] != expected(prefix[index % 2U], from, to, index / 2U))
        {
            std::fprintf(stderr, "Rate %u to %u, %u frames, sample %u\n",
                from, to, frames, index);
            return (0);
        }
        ++index;
    }
    checked += output.size();
    return (1);
}
}

int main()
{
    std::mt19937 rng(914U);
    std::uniform_int_distribution<uint32_t> rate(8000U, 192000U);
    std::uniform_int_distribution<uint32_t> count(1U, 513U);
    uint64_t checked = 0U;
    uint32_t trial = 0U;

    if (!compare(rng, 44100U, 44100U, 48000U, checked)
        || !compare(rng, 48000U, 48000U, 44100U, checked)
        || !compare(rng, 48000U, 48000U, 48000U, checked))
        return (1);
    while (trial < 2000U)
    {
        const uint32_t from = rate(rng);
        const uint32_t to = rate(rng);

        if (!compare(rng, count(rng), from, to, checked))
            return (1);
        ++trial;
    }
    std::printf("%" PRIu64 " resampled values matched prefix integrals\n", checked);
    return (0);
}
