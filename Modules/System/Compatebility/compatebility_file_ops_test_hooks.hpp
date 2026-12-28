#ifndef COMPATEBILITY_FILE_OPS_TEST_HOOKS_HPP
# define COMPATEBILITY_FILE_OPS_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "compatebility_internal.hpp"
#  include <sys/stat.h>
#  if defined(_WIN32) || defined(_WIN64)
#   include <windows.h>
#   include <io.h>
#  else
#   include <filesystem>
#   include <cstdio>
#   include <unistd.h>
#  endif

struct cmp_file_native_calls
{
#  if defined(_WIN32) || defined(_WIN64)
    decltype(&::GetFileAttributesA) call_GetFileAttributesA = &::GetFileAttributesA;
    decltype(&::DeleteFileA) call_DeleteFileA = &::DeleteFileA;
    decltype(&::MoveFileExA) call_MoveFileExA = &::MoveFileExA;
    decltype(&::GetTickCount64) call_GetTickCount64 = &::GetTickCount64;
    decltype(&::Sleep) call_Sleep = &::Sleep;
    decltype(&::CopyFileA) call_CopyFileA = &::CopyFileA;
    decltype(&::CreateDirectoryA) call_CreateDirectoryA = &::CreateDirectoryA;
    decltype(&::_stat64) call__stat64 = &::_stat64;
    decltype(&::_chmod) call__chmod = &::_chmod;
    decltype(&::FlushFileBuffers) call_FlushFileBuffers = &::FlushFileBuffers;
#  else
    decltype(&::lstat) call_lstat = &::lstat;
    decltype(&::stat) call_stat = &::stat;
    decltype(&::chmod) call_chmod = &::chmod;
    decltype(&::fsync) call_fsync = &::fsync;
    decltype(&::cmp_close) call_cmp_close = &::cmp_close;
    decltype(&::rename) call_rename = &::rename;
    decltype(&::unlink) call_unlink = &::unlink;
    bool (*is_directory)(const std::filesystem::path &, std::error_code &)
        = std::filesystem::is_directory;
    bool (*copy_file)(const std::filesystem::path &, const std::filesystem::path &,
        std::filesystem::copy_options, std::error_code &) = std::filesystem::copy_file;
    bool (*remove)(const std::filesystem::path &, std::error_code &) = std::filesystem::remove;
#  endif
};

inline thread_local cmp_file_native_calls g_cmp_file_native;
# endif
#endif
