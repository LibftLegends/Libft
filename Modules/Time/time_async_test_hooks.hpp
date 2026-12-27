#pragma once
#include "time.hpp"

int32_t event_loop_run(event_loop *loop, int32_t timeout_milliseconds);

#ifdef LIBFT_TEST_BUILD
inline thread_local auto g_time_async_now = &time_monotonic;
inline thread_local auto g_time_async_run = &event_loop_run;
# define TIME_ASYNC_NOW g_time_async_now
# define TIME_ASYNC_RUN g_time_async_run
#else
# define TIME_ASYNC_NOW time_monotonic
# define TIME_ASYNC_RUN event_loop_run
#endif
