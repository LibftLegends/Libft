#ifndef FT_AUDIO_SOUND_HPP
# define FT_AUDIO_SOUND_HPP

#include "../Mixer/mixer.hpp"

// Each playback retains its current samples until stopped or completed.
class ft_sound
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        int32_t _rate;
        ft_audio_storage *_storage;

        void replace(ft_audio_storage *storage) noexcept;
        int32_t load_file(const char *path, ft_size_t max_frames, ft_bool resample) noexcept;

    public:
        ft_sound() noexcept;
        ~ft_sound() noexcept;
        ft_sound(const ft_sound &other) = delete;
        ft_sound(ft_sound &&other) = delete;
        ft_sound &operator=(const ft_sound &other) = delete;
        ft_sound &operator=(ft_sound &&other) = delete;

        int32_t initialize(int32_t sample_rate) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_sound &other) noexcept;
        int32_t assign(ft_pcm_view stereo) noexcept;
        int32_t load_wav(const char *path) noexcept;
        int32_t assign_resampled(ft_pcm_view stereo, int32_t source_rate,
            ft_size_t max_frames) noexcept;
        int32_t load_wav_resampled(const char *path, ft_size_t max_frames) noexcept;
        int32_t unload() noexcept;
        int32_t sample_rate() const noexcept;
        ft_size_t frame_count() const noexcept;
        int32_t play(ft_audio_mixer &mixer, uint64_t id, uint32_t gain = FT_MIXER_UNITY,
            ft_bool loop = FT_FALSE) const noexcept;
};

#endif
