#ifndef FT_AUDIO_STORAGE_INTERNAL_HPP
# define FT_AUDIO_STORAGE_INTERNAL_HPP

#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header."
#endif

#include "mixer.hpp"
#include <atomic>

struct ft_audio_storage
{
    std::atomic<uint64_t> references{1U};
    int16_t *samples;
    ft_size_t count;
};

void audio_release_storage(ft_audio_storage *storage) noexcept;

#endif
