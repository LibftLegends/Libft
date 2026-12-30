#ifndef FT_DUMB_WAV_INTERNAL_HPP
# define FT_DUMB_WAV_INTERNAL_HPP

#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header."
#endif

#include "../../Core/Errno/errno.hpp"
#include <cstdio>

struct dumb_wav_payload
{
    int32_t sample_rate;
    int32_t channels;
    ft_size_t sample_offset;
    ft_size_t sample_size;
};

// Close every non-null file, including after a metadata error.
int32_t dumb_wav_open(const char *path, FILE *&file, ft_size_t &position,
    dumb_wav_payload &payload) noexcept;
int32_t dumb_wav_close(FILE *file) noexcept;
ft_bool dumb_wav_read_at(FILE *file, ft_size_t &position, ft_size_t offset,
    uint8_t *bytes, ft_size_t count) noexcept;

#endif
