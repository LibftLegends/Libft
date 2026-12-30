#ifndef FT_AUDIO_WAV_STREAM_HPP
# define FT_AUDIO_WAV_STREAM_HPP

#include "../Music/music.hpp"

struct ft_wav_input;

// Keep the open file alive while streams borrow source().
class ft_wav_reader
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_wav_input *_input;

    public:
        ft_wav_reader() noexcept;
        ~ft_wav_reader() noexcept;
        ft_wav_reader(const ft_wav_reader &other) = delete;
        ft_wav_reader(ft_wav_reader &&other) = delete;
        ft_wav_reader &operator=(const ft_wav_reader &other) = delete;
        ft_wav_reader &operator=(ft_wav_reader &&other) = delete;

        int32_t initialize(const char *path, int32_t output_rate) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_wav_reader &other) noexcept;
        ft_music_source source() const noexcept;
};

#endif
