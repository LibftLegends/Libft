#ifndef FT_AUDIO_MIXER_HPP
# define FT_AUDIO_MIXER_HPP

#include "../../Core/Errno/errno.hpp"

constexpr uint32_t FT_MIXER_VOICES = 32U;
constexpr uint32_t FT_MIXER_UNITY = 1000U;

// Interleaved signed 16-bit stereo at the output rate. Count individual samples.
struct ft_pcm_view
{
    const int16_t *samples;
    ft_size_t count;
};

struct ft_stereo_gain
{
    uint32_t left = FT_MIXER_UNITY;
    uint32_t right = FT_MIXER_UNITY;
};

struct ft_audio_storage;

// Single owner. Keep each sample buffer immutable until completion or stop.
class ft_audio_mixer
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        friend class ft_sound;
        struct gain_fade
        {
            uint32_t start;
            uint32_t target;
            uint32_t frames;
            uint32_t elapsed;
            ft_bool stop;
        };

        struct channel_fade
        {
            ft_stereo_gain start;
            ft_stereo_gain target;
            uint32_t frames;
            uint32_t elapsed;
        };

        struct voice
        {
            uint64_t id;
            ft_pcm_view clip;
            ft_size_t cursor;
            uint32_t gain;
            ft_bool loop;
            ft_bool paused;
            ft_audio_storage *storage;
            ft_stereo_gain channels;
            gain_fade volume;
            channel_fade balance;
        };

        uint8_t _initialised_state;
        uint32_t _master_gain;
        voice _voices[FT_MIXER_VOICES];

        voice *find(uint64_t id) noexcept;
        static void release(voice &slot) noexcept;
        static void advance_fades(voice &slot) noexcept;
        void clear() noexcept;

    public:
        ft_audio_mixer() noexcept;
        ~ft_audio_mixer() noexcept;
        ft_audio_mixer(const ft_audio_mixer &other) = delete;
        ft_audio_mixer(ft_audio_mixer &&other) = delete;
        ft_audio_mixer &operator=(const ft_audio_mixer &other) = delete;
        ft_audio_mixer &operator=(ft_audio_mixer &&other) = delete;

        int32_t initialize() noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_audio_mixer &other) noexcept;
        int32_t play(uint64_t id, ft_pcm_view clip, uint32_t gain, ft_bool loop) noexcept;
        int32_t stop(uint64_t id) noexcept;
        int32_t stop_all() noexcept;
        int32_t set_gain(uint64_t id, uint32_t gain) noexcept;
        int32_t set_channel_gain(uint64_t id, ft_stereo_gain channels) noexcept;
        int32_t fade_gain(uint64_t id, uint32_t target, uint32_t frames) noexcept;
        int32_t fade_out(uint64_t id, uint32_t frames) noexcept;
        int32_t fade_channels(uint64_t id, ft_stereo_gain target, uint32_t frames) noexcept;
        int32_t set_paused(uint64_t id, ft_bool paused) noexcept;
        int32_t set_master_gain(uint32_t gain) noexcept;
        uint32_t active_count() const noexcept;
        int32_t mix(int16_t *output, ft_size_t count) noexcept;
};

#endif
