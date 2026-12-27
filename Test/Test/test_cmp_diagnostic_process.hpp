#pragma once
#include <windows.h>
#include <process.h>

static intptr_t run_diagnostic_fixture(const wchar_t *id)
{
    wchar_t file[32768] = {};
    const DWORD count = GetModuleFileNameW(ft_nullptr, file, 32768);
    if (!count || count >= 32768U)
        return (-1);
    return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-diagnostic-test",
            id, static_cast<const wchar_t *>(ft_nullptr)));
}
