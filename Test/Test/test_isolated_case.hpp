#pragma once
#include "../test_internal.hpp"
#include <cerrno>
#include <cstdio>
#include <cwchar>
#ifdef _WIN32
# include <windows.h>
# include <process.h>
#else
# include <spawn.h>
# include <sys/wait.h>
# ifdef __APPLE__
#  include <mach-o/dyld.h>
# endif
extern char **environ;
#endif

enum isolated_suite
{
    isolated_registry,
    isolated_json,
    isolated_playback,
    isolated_logger,
    isolated_storage,
    isolated_geometry,
    isolated_cma_leak,
    isolated_scma,
    isolated_trace,
    isolated_submission,
    isolated_queuepop,
    isolated_handoff,
    isolated_blocking,
    isolated_pool,
    isolated_schedops,
    isolated_service_signals,
    isolated_scheduler_submit,
    isolated_schedtimer,
    isolated_pendingvoid,
    isolated_dispatch,
    isolated_save_arguments,
    isolated_tracking
};

static intptr_t run_isolated_case(int32_t id, isolated_suite suite)
{
#ifdef _WIN32
    wchar_t file[32768]{};
    const DWORD count = GetModuleFileNameW(ft_nullptr, file, 32768);
    if (!count || count >= 32768U)
        return (-1);
    wchar_t number[16]{};
    std::swprintf(number, 16, L"%d", id);
    if (suite == isolated_geometry)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-geometry",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_cma_leak)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-cma_leak",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_scma)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-scma",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_trace)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-trace",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_submission)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-submission",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_queuepop)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-queuepop",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_handoff)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-handoff",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_blocking)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-blocking",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_pool)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-pool",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_schedops)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-schedops",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_scheduler_submit)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-scheduler_submit",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_schedtimer)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-schedtimer",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_pendingvoid)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-pendingvoid",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_dispatch)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-dispatch",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_save_arguments)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-save_arguments",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_tracking)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-tracking",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_storage)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-storage",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_logger)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-logger",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    if (suite == isolated_playback)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-playback",
            number, static_cast<wchar_t *>(ft_nullptr)));
    if (suite == isolated_json)
        return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-json-tree",
            number, static_cast<const wchar_t *>(ft_nullptr)));
    return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-readline-registry",
        number, static_cast<const wchar_t *>(ft_nullptr)));
#else
# ifdef __APPLE__
    char file[4096]{};
    uint32_t length = sizeof(file);
    if (_NSGetExecutablePath(file, &length) != 0)
        return (-1);
# else
    char file[] = "/proc/self/exe";
# endif
    char geometry[] = "--libft-geometry";
    char cma_leak[] = "--libft-cma_leak";
    char scma[] = "--libft-scma";
    char trace[] = "--libft-trace";
    char submission[] = "--libft-submission";
    char queuepop[] = "--libft-queuepop";
    char handoff[] = "--libft-handoff";
    char blocking[] = "--libft-blocking";
    char pool[] = "--libft-pool";
    char schedops[] = "--libft-schedops";
    char service_signals[] = "--libft-service-signals";
    char scheduler_submit[] = "--libft-scheduler_submit";
    char schedtimer[] = "--libft-schedtimer";
    char pendingvoid[] = "--libft-pendingvoid";
    char dispatch[] = "--libft-dispatch";
    char save_arguments[] = "--libft-save_arguments";
    char tracking[] = "--libft-tracking";
    char storage[] = "--libft-storage";
    char logger[] = "--libft-logger";
    char mode[] = "--libft-readline-registry";
    char tree[] = "--libft-json-tree";
    char number[16]{};
    std::snprintf(number, sizeof(number), "%d", id);
    char *args[] = {file, mode, number, ft_nullptr};
    if (suite == isolated_geometry)
        args[1] = geometry;
    if (suite == isolated_cma_leak)
        args[1] = cma_leak;
    if (suite == isolated_scma)
        args[1] = scma;
    if (suite == isolated_trace)
        args[1] = trace;
    if (suite == isolated_submission)
        args[1] = submission;
    if (suite == isolated_queuepop)
        args[1] = queuepop;
    if (suite == isolated_handoff)
        args[1] = handoff;
    if (suite == isolated_blocking)
        args[1] = blocking;
    if (suite == isolated_pool)
        args[1] = pool;
    if (suite == isolated_schedops)
        args[1] = schedops;
    if (suite == isolated_service_signals)
        args[1] = service_signals;
    if (suite == isolated_scheduler_submit)
        args[1] = scheduler_submit;
    if (suite == isolated_schedtimer)
        args[1] = schedtimer;
    if (suite == isolated_pendingvoid)
        args[1] = pendingvoid;
    if (suite == isolated_dispatch)
        args[1] = dispatch;
    if (suite == isolated_save_arguments)
        args[1] = save_arguments;
    if (suite == isolated_tracking)
        args[1] = tracking;
    if (suite == isolated_storage)
        args[1] = storage;
    if (suite == isolated_json)
        args[1] = tree;
    if (suite == isolated_logger)
        args[1] = logger;
    pid_t pid;
    if (posix_spawn(&pid, file, ft_nullptr, ft_nullptr, args, environ) != 0)
        return (-1);
    int status;
    pid_t waited;
    do
    {
        waited = waitpid(pid, &status, 0);
    }
    while (waited < 0 && errno == EINTR);
    if (waited != pid || !WIFEXITED(status))
        return (-1);
    return (WEXITSTATUS(status));
#endif
}
