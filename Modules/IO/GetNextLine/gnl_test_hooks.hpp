#pragma once

#ifdef LIBFT_TEST_BUILD
# include "../../Core/Basic/basic.hpp"
# include "../../Core/Basic/class_nullptr.hpp"

class gnl_stream;
using gnl_reader = int64_t (*)(gnl_stream &, char *, ft_size_t) noexcept;
inline thread_local gnl_reader g_gnl_reader = ft_nullptr;
inline thread_local int32_t (*g_gnl_close)(int32_t) = ft_nullptr;

using gnl_observer = void (*)(const char *, ft_size_t) noexcept;
inline thread_local gnl_observer g_gnl_observer = ft_nullptr;

inline void gnl_observe(const char *operation, ft_size_t size = 0U) noexcept
{
    if (g_gnl_observer != ft_nullptr)
        g_gnl_observer(operation, size);
}
#else
# define gnl_observe(...) ((void)0)
#endif
