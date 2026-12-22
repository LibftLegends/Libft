#ifndef BYTE_BUFFER_INTERNAL_HPP
# define BYTE_BUFFER_INTERNAL_HPP

#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header. Define LIBFT_INTERNAL_HEADERS only when building libft internals."
#endif

#include "byte_buffer.hpp"

// The writer must append exactly length bytes on success. It may inspect or
// overwrite its fixed-capacity view. It must keep the view's storage and
// lifecycle intact and must not access the owner.
int32_t ft_byte_buffer_append_sized(ft_byte_buffer &buffer, ft_size_t length,
    int32_t (*writer)(ft_byte_buffer &tail, void *context) noexcept,
    void *context) noexcept;

#endif
