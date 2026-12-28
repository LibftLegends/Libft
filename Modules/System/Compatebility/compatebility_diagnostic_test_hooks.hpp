#pragma once
#ifdef LIBFT_TEST_BUILD
# include "compatebility_stack_trace.hpp"
# include <cstdlib>
# include <new>
#if defined(_WIN32)
# include <windows.h>
# include <dbghelp.h>
#endif

#if defined(__linux__) || defined(__APPLE__)
# include <execinfo.h>
#endif

#if defined(__linux__) || defined(__APPLE__)
# include <dlfcn.h>
#endif

#if defined(__linux__)
# include <algorithm>
# include <cerrno>
# include <charconv>
# include <climits>
# include <elf.h>
# include <fcntl.h>
# include <spawn.h>
# include <sys/wait.h>
# include <unistd.h>
#endif


# if !defined(_WIN32)
#  include <syslog.h>
# endif
struct cmp_diagnostic_native_calls
{
# if !defined(_WIN32)
    char *(*allocate)(ft_size_t) = ft_nullptr;
    decltype(&::openlog) call_openlog = ::openlog;
    decltype(&::closelog) call_closelog = ::closelog;
    decltype(&::syslog) call_syslog = ::syslog;
# endif
# if defined(_WIN32)
    decltype(&::RtlCaptureStackBackTrace) call_RtlCaptureStackBackTrace = ::RtlCaptureStackBackTrace;
    decltype(&::SymInitialize) call_SymInitialize = ::SymInitialize;
    decltype(&::SymFromAddr) call_SymFromAddr = ::SymFromAddr;
    decltype(&::SymGetLineFromAddr64) call_SymGetLineFromAddr64 = ::SymGetLineFromAddr64;
    decltype(&::SymSetOptions) call_SymSetOptions = ::SymSetOptions;
    decltype(&::popen) call_popen = ::popen;
    decltype(&::pclose) call_pclose = ::pclose;
    decltype(&::cmp_stack_trace_symbolize_address) call_cmp_stack_trace_symbolize_address = ::cmp_stack_trace_symbolize_address;
# endif
# if defined(__linux__) || defined(__APPLE__)
    decltype(&::backtrace) call_backtrace = ::backtrace;
    decltype(&::dladdr) call_dladdr = ::dladdr;
# endif
# if defined(__APPLE__)
    decltype(&::backtrace_symbols) call_backtrace_symbols = ::backtrace_symbols;
    decltype(&::free) call_free = ::free;
# endif
# if defined(__linux__)
    decltype(&::pipe2) call_pipe2 = ::pipe2;
    decltype(&::fdopen) call_fdopen = ::fdopen;
    decltype(&::close) call_close = ::close;
    decltype(&::fclose) call_fclose = ::fclose;
    decltype(&::posix_spawn_file_actions_init) call_posix_spawn_file_actions_init = ::posix_spawn_file_actions_init;
    decltype(&::posix_spawn_file_actions_adddup2) call_posix_spawn_file_actions_adddup2 = ::posix_spawn_file_actions_adddup2;
    decltype(&::posix_spawn_file_actions_destroy) call_posix_spawn_file_actions_destroy = ::posix_spawn_file_actions_destroy;
    decltype(&::posix_spawnp) call_posix_spawnp = ::posix_spawnp;
    decltype(&::waitpid) call_waitpid = ::waitpid;
# endif
};

inline thread_local cmp_diagnostic_native_calls g_cmp_diagnostic_native;
# define CMP_DIAG(name) g_cmp_diagnostic_native.call_##name
#else
# define CMP_DIAG(name) name
#endif
