#pragma once
#include "../../Modules/RNG/rng.hpp"
#include "../../Modules/Compatebility/compatebility_entropy_test_hooks.hpp"
#include <bcrypt.h>
#include <cwchar>

namespace entropy_child
{
static int32_t scenario;
static char events[16];
static int32_t event_count;
static ft_bool mismatch;
static unsigned char output[6] = {11, 0, 0, 0, 0, 22};
static HMODULE module;
static DWORD requested = 4;

static void record(char event)
{
    if (event_count < 15)
        events[event_count++] = event;
    else
        mismatch = FT_TRUE;
}

static HMODULE WINAPI load(LPCWSTR path, HANDLE file, DWORD flags)
{
    record('L');
    if (std::wcscmp(path, L"bcrypt.dll") || file || flags != LOAD_LIBRARY_SEARCH_SYSTEM32)
        mismatch = FT_TRUE;
    if (scenario == 4 || scenario >= 7)
        return (ft_nullptr);
    return (module);
}

static NTSTATUS WINAPI modern(BCRYPT_ALG_HANDLE handle, PUCHAR buffer, ULONG length, ULONG flags)
{
    record('M');
    if (handle || buffer != output + 1 || length != requested || flags != BCRYPT_USE_SYSTEM_PREFERRED_RNG)
        mismatch = FT_TRUE;
    if (scenario == 6)
        return (-1);
    if (scenario != 3 && !mismatch)
        std::memcpy(buffer, "fast", 4);
    return (0);
}

static FARPROC WINAPI resolve(HMODULE handle, LPCSTR symbol)
{
    record('S');
    if (handle != module || std::strcmp(symbol, "BCryptGenRandom"))
        mismatch = FT_TRUE;
    if (scenario == 5)
        return (ft_nullptr);
    return (reinterpret_cast<FARPROC>(reinterpret_cast<void *>(&modern)));
}

static BOOL WINAPI unload(HMODULE handle)
{
    record('F');
    if (handle != module)
        mismatch = FT_TRUE;
    return (TRUE);
}

static BOOL WINAPI acquire(HCRYPTPROV *provider, LPCTSTR container, LPCTSTR name,
    DWORD type, DWORD flags)
{
    record('A');
    if (container || name || type != PROV_RSA_FULL || flags != CRYPT_VERIFYCONTEXT)
        mismatch = FT_TRUE;
    if (scenario == 7 || scenario == 8)
    {
        SetLastError(ERROR_ACCESS_DENIED);
        if (scenario == 8)
            SetLastError(0);
        return (FALSE);
    }
    *provider = 795;
    return (TRUE);
}

static BOOL WINAPI generate(HCRYPTPROV provider, DWORD length, BYTE *buffer)
{
    record('G');
    if (provider != 795 || length != requested || buffer != output + 1)
        mismatch = FT_TRUE;
    if (scenario == 9)
    {
        SetLastError(ERROR_ACCESS_DENIED);
        return (FALSE);
    }
    if (!mismatch && length == 4)
        std::memcpy(buffer, "slow", 4);
    return (TRUE);
}

static BOOL WINAPI release(HCRYPTPROV provider, DWORD flags)
{
    record('R');
    if (provider != 795 || flags)
        mismatch = FT_TRUE;
    if (scenario == 9 || scenario == 10)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return (FALSE);
    }
    return (TRUE);
}

static int32_t run(const char *id)
{
    scenario = std::atoi(id);
    if (scenario < 2 || scenario > 10)
        return (1);
    module = GetModuleHandleW(ft_nullptr);
    if (!module)
        return (2);
    if (scenario == 3)
        requested = UINT32_MAX;
    g_cmp_entropy_native = {load, resolve, unload, acquire, generate, release};
    const int32_t status = rng_secure_bytes(output + 1, requested);
    const char *expected[] = {"", "", "LSM", "LSM", "LAGR", "LSFAGR", "LSMAGR",
        "LA", "LA", "LAGR", "LAGR"};
    if (mismatch || std::strcmp(events, expected[scenario]))
        return (3);
    int32_t target = FT_ERR_SUCCESS;
    if (scenario == 7 || scenario == 9)
        target = FT_ERR_INVALID_OPERATION;
    if (scenario == 8)
        target = FT_ERR_INVALID_ARGUMENT;
    if (scenario == 10)
        target = FT_ERR_INVALID_HANDLE;
    if (status != target)
        return (4);
    if (output[0] != 11 || output[5] != 22)
        return (5);
    if (scenario == 2 && std::memcmp(output + 1, "fast", 4))
        return (6);
    if (((scenario >= 4 && scenario <= 6) || scenario == 10)
        && std::memcmp(output + 1, "slow", 4))
        return (7);
    return (0);
}
}
