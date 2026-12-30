#include "../../Modules/Audio/Effects/effects.hpp"
#include "../../Modules/Audio/Sound/sound.hpp"
#include "../../Modules/Audio/Spatial/spatial.hpp"
#include <cstdio>
#include <cstring>

namespace
{
constexpr uint32_t TICK = 800U;
constexpr uint32_t TICKS = 3600U;
constexpr uint32_t COUNT = FT_MIXER_VOICES;

static int32_t replace_voice(ft_sound &asset, ft_audio_mixer &whole, ft_audio_mixer &split,
    uint32_t step)
{
    const uint64_t id = 1U + step % COUNT;
    const int16_t amplitude = static_cast<int16_t>(1000U + step % 5000U);
    const int16_t data[] = {amplitude, amplitude, -100, 200, 400, -500, 60, 70, 0, 0};
    if (asset.assign_resampled({data, 10U}, 32000, 8U) || asset.play(whole, id, 0U, FT_TRUE)
        || asset.play(split, id, 0U, FT_TRUE) || asset.unload())
        return (1);
    if (whole.fade_gain(id, 800U, TICK) || split.fade_gain(id, 800U, TICK))
        return (1);
    return (0);
}

static int32_t update(ft_audio_mixer &mixer, uint32_t tick)
{
    uint32_t index = 0U;
    while (index < COUNT)
    {
        const int32_t x = static_cast<int32_t>((index * 7U + tick) % 25U) - 12;
        const ft_audio_source source = {{static_cast<double>(x), 0, 0}, 3, 10};
        if (audio_position_voice(mixer, index + 1U, {}, source, TICK))
            return (1);
        ++index;
    }
    if (mixer.active_count() != COUNT || mixer.fade_out(1U + tick % COUNT, TICK))
        return (1);
    return (0);
}

static int32_t render(ft_audio_mixer &mixer, ft_audio_delay &delay, int16_t *output,
    uint32_t frames)
{
    if (mixer.mix(output, frames * 2U) || delay.process(output, frames * 2U))
        return (1);
    return (0);
}

static int32_t transfer(ft_audio_mixer &mixer, ft_audio_delay &delay)
{
    ft_audio_mixer moved;
    ft_audio_delay history;

    if (moved.move(mixer) || history.move(delay) || mixer.move(moved) || delay.move(history))
        return (1);
    return (0);
}
}

int main()
{
    ft_audio_mixer whole;
    ft_audio_mixer split;
    ft_audio_delay first;
    ft_audio_delay second;
    ft_sound asset;
    const ft_delay_mix gains = {800U, 550U, 625U};
    if (whole.initialize() || split.initialize() || first.initialize(1601U, gains)
        || second.initialize(1601U, gains) || asset.initialize(48000)
        || whole.set_master_gain(400U) || split.set_master_gain(400U))
        return (1);
    uint32_t index = 0U;
    while (index < COUNT)
    {
        if (replace_voice(asset, whole, split, index))
            return (2);
        ++index;
    }
    uint32_t tick = 0U;
    while (tick < TICKS)
    {
        int16_t block[TICK * 2U] = {};
        int16_t pieces[TICK * 2U] = {};

        if (tick && replace_voice(asset, whole, split, tick - 1U + COUNT))
            return (3);
        if (update(whole, tick) || update(split, tick) || render(whole, first, block, TICK))
            return (4);
        uint32_t offset = 0U;
        while (offset < TICK)
        {
            uint32_t count = (tick * 13U + offset * 3U) % 241U + 1U;
            if (count > TICK - offset)
                count = TICK - offset;
            if (render(split, second, pieces + 2U * offset, count))
                return (5);
            offset += count;
            if (offset == count && tick % 31U == 0U && transfer(split, second))
                return (6);
        }
        if (std::memcmp(block, pieces, sizeof(block)) || whole.active_count() != COUNT - 1U
            || split.active_count() != COUNT - 1U)
        {
            std::fprintf(stderr, "Audio scene diverged at tick %u\n", tick);
            return (7);
        }
        ++tick;
    }
    if (whole.stop_all() || split.stop_all() || whole.active_count() || split.active_count())
        return (8);
    std::puts("2880000 stereo frames matched with 32 voices and repeated reloads.");
    return (0);
}
