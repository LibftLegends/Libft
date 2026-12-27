#ifndef COMPATEBILITY_DIRECTORY_TEST_HOOKS_HPP
# define COMPATEBILITY_DIRECTORY_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "compatebility_internal.hpp"
#  include "../System_utils/system_utils.hpp"
#  if defined(_WIN32) || defined(_WIN64)
#   include <windows.h>
#  else
#   include <dirent.h>
#  endif

struct cmp_directory_native_calls
{
#  if defined(_WIN32) || defined(_WIN64)
    decltype(&::FindFirstFileA) call_FindFirstFileA = ::FindFirstFileA;
    decltype(&::FindNextFileA) call_FindNextFileA = ::FindNextFileA;
    decltype(&::FindClose) call_FindClose = ::FindClose;
    decltype(&::GetTempPathA) call_GetTempPathA = ::GetTempPathA;
    decltype(&::GetFinalPathNameByHandleA) call_GetFinalPathNameByHandleA = ::GetFinalPathNameByHandleA;
    decltype(&::CloseHandle) call_CloseHandle = ::CloseHandle;
    decltype(&su_getenv) call_su_getenv = su_getenv;
#  elif defined(__linux__)
    int32_t (*call_cmp_open)(const char *, int32_t, mode_t) = cmp_open;
    decltype(&cmp_close) call_cmp_close = cmp_close;
    int64_t (*refill)(int32_t, void *, ft_size_t) = ft_nullptr;
#  else
    decltype(&::opendir) call_opendir = ::opendir;
    decltype(&::closedir) call_closedir = ::closedir;
    decltype(&::readdir) call_readdir = ::readdir;
#  endif
};

inline thread_local cmp_directory_native_calls g_cmp_directory_native;
# endif
#endif
