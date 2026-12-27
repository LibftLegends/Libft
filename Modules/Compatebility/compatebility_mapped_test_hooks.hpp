#ifndef COMPATEBILITY_MAPPED_TEST_HOOKS_HPP
# define COMPATEBILITY_MAPPED_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "compatebility_internal.hpp"
#  if !defined(_WIN32) && !defined(_WIN64)
#   include <fcntl.h>
#   include <sys/mman.h>
#   include <sys/stat.h>
#   include <unistd.h>
#  endif

struct cmp_mapped_native_calls
{
#  if defined(_WIN32) || defined(_WIN64)
    decltype(&::CreateFileA) call_CreateFileA = ::CreateFileA;
    decltype(&::GetFileSizeEx) call_GetFileSizeEx = ::GetFileSizeEx;
    decltype(&::SetFilePointerEx) call_SetFilePointerEx = ::SetFilePointerEx;
    decltype(&::SetEndOfFile) call_SetEndOfFile = ::SetEndOfFile;
    decltype(&::CreateFileMappingA) call_CreateFileMappingA = ::CreateFileMappingA;
    decltype(&::MapViewOfFile) call_MapViewOfFile = ::MapViewOfFile;
    decltype(&::FlushViewOfFile) call_FlushViewOfFile = ::FlushViewOfFile;
    decltype(&::UnmapViewOfFile) call_UnmapViewOfFile = ::UnmapViewOfFile;
    decltype(&::CloseHandle) call_CloseHandle = ::CloseHandle;
#  else
    decltype(&::open) call_open = ::open;
    decltype(&::fstat) call_fstat = ::fstat;
    decltype(&::ftruncate) call_ftruncate = ::ftruncate;
    decltype(&::mmap) call_mmap = ::mmap;
    decltype(&::msync) call_msync = ::msync;
    decltype(&::munmap) call_munmap = ::munmap;
    decltype(&::close) call_close = ::close;
#  endif
};

inline thread_local cmp_mapped_native_calls g_cmp_mapped_native;
# endif
#endif
