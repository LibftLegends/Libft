#pragma once

#ifdef LIBFT_TEST_BUILD
# include "time.hpp"

inline thread_local auto g_time_pacing_now = &std::chrono::steady_clock::now;
inline thread_local auto g_time_pacing_sleep = &time_sleep_ms;
# define TIME_PACING_NOW g_time_pacing_now
# define TIME_PACING_SLEEP g_time_pacing_sleep
#else
# define TIME_PACING_NOW std::chrono::steady_clock::now
# define TIME_PACING_SLEEP time_sleep_ms
#endif
