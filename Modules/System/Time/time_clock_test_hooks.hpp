#pragma once

#ifdef LIBFT_TEST_BUILD
# include "time.hpp"
# include "../Compatebility/compatebility_internal.hpp"

inline thread_local auto g_time_active_read = &cmp_active_clock_now_microseconds;
inline thread_local auto g_time_anchor_read = &time_monotonic;
# define TIME_ACTIVE_READ g_time_active_read
# define TIME_ANCHOR_READ g_time_anchor_read
#else
# define TIME_ACTIVE_READ cmp_active_clock_now_microseconds
# define TIME_ANCHOR_READ time_monotonic
#endif
