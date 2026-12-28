#ifndef COMPATEBILITY_TIME_TEST_HOOKS_HPP
# define COMPATEBILITY_TIME_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "compatebility_internal.hpp"
#  include <ctime>
#  if !defined(_WIN32) && !defined(_WIN64)
#   include <sys/time.h>
#  endif

struct cmp_time_native_calls
{
#  if defined(_WIN32) || defined(_WIN64)
    decltype(&::localtime_s) call_localtime_s = ::localtime_s;
    decltype(&::gmtime_s) call_gmtime_s = ::gmtime_s;
    decltype(&::GetSystemTimeAsFileTime) call_GetSystemTimeAsFileTime = ::GetSystemTimeAsFileTime;
    decltype(&::QueryPerformanceFrequency) call_QueryPerformanceFrequency = ::QueryPerformanceFrequency;
    decltype(&::QueryPerformanceCounter) call_QueryPerformanceCounter = ::QueryPerformanceCounter;
#  else
    decltype(&::localtime_r) call_localtime_r = ::localtime_r;
    decltype(&::gmtime_r) call_gmtime_r = ::gmtime_r;
    decltype(&::gettimeofday) call_gettimeofday = ::gettimeofday;
    decltype(&::clock_gettime) call_clock_gettime = ::clock_gettime;
#  endif
};

inline thread_local cmp_time_native_calls g_cmp_time_native;
# endif
#endif
