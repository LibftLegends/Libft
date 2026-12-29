#ifndef ERRNO_INTERNAL_HPP
# define ERRNO_INTERNAL_HPP


#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header. Define LIBFT_INTERNAL_HEADERS only when building libft internals."
#endif
#include "errno.hpp"
#include "errno_lifecycle.hpp"
#include <cstdint>

void    su_abort(void);
int64_t su_write(int32_t file_descriptor, const void *buffer,
            ft_size_t count);

#ifdef LIBFT_TEST_BUILD
struct errno_flush_probe
{
    ft_size_t bytes_written;
    ft_size_t bytes_at_flush;
    uint32_t flushes;
};

extern thread_local errno_flush_probe *g_errno_flush_probe;
using errno_lifecycle_observer = void (*)(uint8_t, const char *, const char *) noexcept;
extern thread_local errno_lifecycle_observer g_errno_lifecycle_observer;
#endif

int32_t errno_write_stderr(const char *string) noexcept;
int32_t errno_write_stderr_fragments(const char *const *fragments,
            ft_size_t fragment_count) noexcept;

#endif
