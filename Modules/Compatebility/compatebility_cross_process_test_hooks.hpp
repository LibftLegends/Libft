#pragma once
#ifdef LIBFT_TEST_BUILD
# ifdef _WIN32
#  include <winsock2.h>
#  include <windows.h>
# else
#  include <fcntl.h>
#  include <pthread.h>
#  include <sys/mman.h>
#  include <sys/stat.h>
#  include <unistd.h>
#  include <time.h>
# endif

struct cmp_cross_native_calls
{
# ifdef _WIN32
    decltype(&::send) call_send = ::send;
    decltype(&::recv) call_recv = ::recv;
    decltype(&::OpenFileMappingA) call_OpenFileMappingA = ::OpenFileMappingA;
    decltype(&::MapViewOfFile) call_MapViewOfFile = ::MapViewOfFile;
    decltype(&::CloseHandle) call_CloseHandle = ::CloseHandle;
    decltype(&::VirtualQuery) call_VirtualQuery = ::VirtualQuery;
    decltype(&::UnmapViewOfFile) call_UnmapViewOfFile = ::UnmapViewOfFile;
    decltype(&::WaitForSingleObject) call_WaitForSingleObject = ::WaitForSingleObject;
    decltype(&::ReleaseMutex) call_ReleaseMutex = ::ReleaseMutex;
# else
    decltype(&::write) call_write = ::write;
    decltype(&::read) call_read = ::read;
    int (*call_shm_open)(const char *, int, mode_t) = [](const char *name, int flags, mode_t mode) { return (::shm_open(name, flags, mode)); };
    int (*call_open)(const char *, int) = [](const char *name, int flags) { return (::open(name, flags)); };
    decltype(&::fstat) call_fstat = ::fstat;
    decltype(&::close) call_close = ::close;
    decltype(&::mmap) call_mmap = ::mmap;
    decltype(&::munmap) call_munmap = ::munmap;
    decltype(&::pthread_mutex_trylock) call_pthread_mutex_trylock = ::pthread_mutex_trylock;
    decltype(&::pthread_mutex_unlock) call_pthread_mutex_unlock = ::pthread_mutex_unlock;
#  if defined(__linux__)
    decltype(&::clock_gettime) call_clock_gettime = ::clock_gettime;
    decltype(&::pthread_mutex_timedlock) call_pthread_mutex_timedlock = ::pthread_mutex_timedlock;
    decltype(&::pthread_mutex_consistent) call_pthread_mutex_consistent = ::pthread_mutex_consistent;
#  endif
# endif
};

inline thread_local cmp_cross_native_calls g_cmp_cross_native;
# define CXP_NATIVE(name) g_cmp_cross_native.call_##name
#else
# define CXP_NATIVE(name) ::name
#endif
