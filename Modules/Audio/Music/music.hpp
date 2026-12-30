#ifndef FT_AUDIO_MUSIC_HPP
# define FT_AUDIO_MUSIC_HPP

#include "../Mixer/mixer.hpp"

// Fill exactly frames stereo pairs from first, or return an FT_ERR_* status.
using ft_music_reader = int32_t (*)(void *context, uint64_t first,
    int16_t *output, ft_size_t frames) noexcept;

struct ft_music_source
{
    ft_music_reader read;
    void *context;
    uint64_t frames;
};

// The caller owns the source and mixes on the control thread.
class ft_music_stream
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_music_source _source;
        int16_t *_buffer;
        ft_size_t _capacity;
        uint64_t _position;
        uint64_t _loop_start;
        uint64_t _loop_end;
        uint32_t _gain;
        ft_bool _playing;

    public:
        ft_music_stream() noexcept;
        ~ft_music_stream() noexcept;
        ft_music_stream(const ft_music_stream &other) = delete;
        ft_music_stream(ft_music_stream &&other) = delete;
        ft_music_stream &operator=(const ft_music_stream &other) = delete;
        ft_music_stream &operator=(ft_music_stream &&other) = delete;

        int32_t initialize(ft_music_source source, ft_size_t block_frames = 2048U) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_music_stream &other) noexcept;
        int32_t play() noexcept;
        int32_t pause() noexcept;
        int32_t stop() noexcept;
        int32_t seek(uint64_t frame) noexcept;
        int32_t set_loop(uint64_t first, uint64_t end) noexcept;
        int32_t clear_loop() noexcept;
        int32_t set_gain(uint32_t gain) noexcept;
        uint64_t position() const noexcept;
        ft_bool is_playing() const noexcept;
        int32_t mix(int16_t *samples, ft_size_t count) noexcept;
};

#endif
