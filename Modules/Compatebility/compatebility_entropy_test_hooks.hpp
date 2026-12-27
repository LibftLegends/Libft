#pragma once
#ifdef LIBFT_TEST_BUILD
# ifdef _WIN32
#  include <windows.h>
#  include <wincrypt.h>
# else
#  include <unistd.h>
#  include <fcntl.h>
# endif
struct cmp_entropy_native_calls
{
# ifdef _WIN32
    decltype(&::LoadLibraryExW) call_LoadLibraryExW = ::LoadLibraryExW;
    decltype(&::GetProcAddress) call_GetProcAddress = ::GetProcAddress;
    decltype(&::FreeLibrary) call_FreeLibrary = ::FreeLibrary;
    decltype(&::CryptAcquireContext) call_CryptAcquireContext = ::CryptAcquireContext;
    decltype(&::CryptGenRandom) call_CryptGenRandom = ::CryptGenRandom;
    decltype(&::CryptReleaseContext) call_CryptReleaseContext = ::CryptReleaseContext;
# else
    decltype(&::open) call_open = ::open;
    decltype(&::read) call_read = ::read;
    decltype(&::close) call_close = ::close;
# endif
};
inline thread_local cmp_entropy_native_calls g_cmp_entropy_native;
# define CER_NATIVE(name) g_cmp_entropy_native.call_##name
#else
# define CER_NATIVE(name) ::name
#endif
