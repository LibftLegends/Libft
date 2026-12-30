#include "../../Modules/Audio/Device/device.hpp"
#include "../../Modules/Audio/Effects/effects.hpp"
#include "../../Modules/Audio/Sound/sound.hpp"
#include "../../Modules/Audio/Spatial/spatial.hpp"
#include "../../Modules/Audio/WavStream/wav_stream.hpp"
#include "../../Modules/Backends/DUMB/sound_device.hpp"
#include <charconv>
#include <cstdio>
#include <cstring>

namespace
{
constexpr uint32_t TICK = 800U; // 48 kHz at 60 updates per second.
constexpr uint64_t VOICE = 1U;

// A synchronous test sink makes the example independent of audio hardware.
struct capture_device : ft_sound_device
{
    ft_sound_spec spec{};

    int32_t open(const ft_sound_spec *request) override
    {
        spec = *request;
        return (FT_ERR_SUCCESS);
    }

    int32_t start_stream() override
    {
        return (FT_ERR_SUCCESS);
    }

    void close() override
    {
        spec = {};
        return ;
    }

    void stop() override
    {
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

    void drain(int16_t *samples, uint32_t frames)
    {
        spec.callback(spec.userdata, reinterpret_cast<uint8_t *>(samples),
            static_cast<int32_t>(frames * 4U));
        return ;
    }
};

static int32_t start_beacon(ft_audio_mixer &mixer)
{
    // A short impulse fixture at 24 kHz. The voice retains the converted copy.
    static constexpr int16_t input[] = {8000, 8000, -4000, -4000, 0, 0, 0, 0};
    ft_sound sound;
    int32_t status = sound.initialize(48000);

    if (status == FT_ERR_SUCCESS)
        status = sound.assign_resampled({input, 8U}, 24000, 8U);
    if (status == FT_ERR_SUCCESS)
        status = sound.play(mixer, VOICE, 1000U, FT_TRUE);
    if (status == FT_ERR_SUCCESS)
        status = audio_position_voice(mixer, VOICE, {}, {{-1, 0, 0}});
    return (status);
}

static int32_t update_scene(uint32_t tick, ft_audio_mixer &mixer, ft_music_stream &track)
{
    if (tick == 1U)
        return (audio_position_voice(mixer, VOICE, {}, {{1, 0, 0}}, TICK));
    if (tick == 3U)
        return (audio_position_voice(mixer, VOICE, {}, {{0, 0, -2}, 1, 3}, TICK));
    if (tick == 5U)
        return (mixer.fade_out(VOICE, TICK));
    if (tick == 7U)
        return (track.stop());
    return (FT_ERR_SUCCESS);
}

static int32_t render_block(ft_audio_mixer &mixer, ft_music_stream &track,
    ft_audio_delay &delay, ft_audio_device &device, uint32_t frames)
{
    if (frames > FT_AUDIO_QUEUE_FRAMES - device.queued_frames())
        return (FT_ERR_FULL);
    int16_t samples[2U * TICK] = {};
    const uint32_t count = 2U * frames;
    int32_t status = mixer.mix(samples, count);

    if (status == FT_ERR_SUCCESS)
        status = track.mix(samples, count);
    if (status == FT_ERR_SUCCESS)
        status = delay.process(samples, count);
    if (status == FT_ERR_SUCCESS)
        status = device.submit_pcm({samples, count});
    return (status);
}

static int32_t run(const char *path, uint32_t block)
{
    capture_device capture;
    ft_audio_device device;
    ft_audio_mixer mixer;
    ft_audio_delay delay;
    ft_wav_reader file;
    ft_music_stream track;

    if (capture.initialize() || device.initialize(capture, 48000, 256)
        || mixer.initialize() || delay.initialize(1200U, {1000U, 500U, 250U})
        || file.initialize(path, 48000) || track.initialize(file.source(), block)
        || track.set_loop(0U, file.source().frames) || track.set_gain(250U)
        || track.play() || start_beacon(mixer))
        return (1);
    uint32_t tick = 0U;
    while (tick < 12U)
    {
        if (update_scene(tick, mixer, track))
            return (2);
        uint32_t left = TICK;
        while (left)
        {
            uint32_t frames = block;
            if (frames > left)
                frames = left;
            if (render_block(mixer, track, delay, device, frames))
                return (3);
            left -= frames;
        }
        if (!tick && device.start())
            return (4);
        int16_t output[TICK * 2U] = {};
        if (device.queued_frames() != TICK)
            return (5);
        capture.drain(output, TICK);
        uint32_t index = 0U;
        while (index < TICK)
        {
            if (std::printf("%d %d\n", output[index * 2U], output[index * 2U + 1U]) < 0)
                return (6);
            ++index;
        }
        ++tick;
    }
    if (device.queued_frames() || mixer.active_count() || track.is_playing()
        || device.stop() || track.destroy() || file.destroy())
        return (7);
    return (0);
}
}

int main(int argc, char **argv)
{
    uint32_t block = 256U;

    if (argc != 2 && argc != 3)
    {
        std::fprintf(stderr, "Usage: audio-scene input-48000-hz.wav [frames-per-block]\n");
        return (1);
    }
    if (argc == 3)
    {
        const char *end = argv[2] + std::strlen(argv[2]);
        const auto parsed = std::from_chars(argv[2], end, block);
        if (parsed.ec != std::errc{} || parsed.ptr != end || !block || block > TICK)
            return (1);
    }
    return (run(argv[1], block));
}
