#pragma once
#ifdef LIBFT_TEST_BUILD
# include "compatebility_internal.hpp"
# if defined(_WIN32) || defined(_WIN64)
#  include <chrono>
#  include <windows.h>
# else
#  include <sched.h>
#  include <cstdlib>
#  include <pthread.h>
#  include <time.h>
# endif

struct cmp_wait_native_calls
{
    void (*observe)(std::atomic<uint32_t> *) = ft_nullptr;
# if defined(_WIN32) || defined(_WIN64)
    decltype(&::LoadLibraryExW) load = ::LoadLibraryExW;
    decltype(&::FreeLibrary) release = ::FreeLibrary;
    decltype(&::GetProcAddress) resolve = ::GetProcAddress;
    decltype(&::TerminateThread) terminate = ::TerminateThread;
    decltype(&::Sleep) sleep = ::Sleep;
    decltype(&std::chrono::steady_clock::now) now = std::chrono::steady_clock::now;
# else
    decltype(&::pthread_cancel) cancel = ::pthread_cancel;
    decltype(&::sched_yield) yield = ::sched_yield;
    decltype(&::nanosleep) sleep = ::nanosleep;
#  if defined(__linux__)
    int64_t (*futex)(uint32_t *, int32_t, uint32_t, const timespec *) = ft_nullptr;
#  else
    decltype(&pthread_mutex_lock) mutex_lock = pthread_mutex_lock;
    decltype(&pthread_mutex_unlock) mutex_unlock = pthread_mutex_unlock;
    decltype(&pthread_cond_init) cond_init = pthread_cond_init;
    decltype(&pthread_cond_destroy) cond_destroy = pthread_cond_destroy;
    decltype(&pthread_cond_timedwait) cond_timedwait = pthread_cond_timedwait;
    decltype(&pthread_cond_signal) cond_signal = pthread_cond_signal;
    decltype(&pthread_cond_broadcast) cond_broadcast = pthread_cond_broadcast;
    decltype(&::clock_gettime) clock_gettime = ::clock_gettime;
    decltype(&std::malloc) malloc = std::malloc;
    decltype(&std::free) free = std::free;
#  endif
# endif
};

inline thread_local cmp_wait_native_calls g_cmp_wait_native;
#endif
