#ifndef COMPATEBILITY_QUERY_TEST_HOOKS_HPP
# define COMPATEBILITY_QUERY_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "compatebility_internal.hpp"
#  include <cstring>
#  include <ctime>
#  if defined(_WIN32) || defined(_WIN64)
#   include "../System_utils/system_utils.hpp"
#  elif defined(__APPLE__) && defined(__MACH__)
#   include <sys/sysctl.h>
#  else
#   include <unistd.h>
#  endif

struct cmp_query_native_calls
{
    decltype(&::strerror) call_strerror = ::strerror;
#  if defined(_WIN32) || defined(_WIN64)
    decltype(&::GetSystemInfo) call_GetSystemInfo = ::GetSystemInfo;
    decltype(&::GlobalMemoryStatusEx) call_GlobalMemoryStatusEx = ::GlobalMemoryStatusEx;
    decltype(&::FormatMessageA) call_FormatMessageA = ::FormatMessageA;
    decltype(&::_mkgmtime) call__mkgmtime = ::_mkgmtime;
    decltype(&su_getenv) call_su_getenv = su_getenv;
#  else
    decltype(&::timegm) call_timegm = ::timegm;
#   if defined(__APPLE__) && defined(__MACH__)
    decltype(&::sysctlbyname) call_sysctlbyname = ::sysctlbyname;
#   else
    decltype(&::sysconf) call_sysconf = ::sysconf;
#   endif
#  endif
};

inline thread_local cmp_query_native_calls g_cmp_query_native;
# endif
#endif
