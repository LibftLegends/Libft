#pragma once
#include "../../Modules/Compatebility/compatebility_wait_test_hooks.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cwchar>

// The adapter caches the resolved API. Each script runs in a fresh process.
namespace wait_fixture
{
using timer = std::chrono::steady_clock;
static std::atomic<uint32_t> value{37U};
static int32_t id;
static int32_t loads;
static int32_t releases;
static int32_t waits;
static int32_t sleeps;
static int32_t single;
static int32_t broadcast;
static ft_bool valid = FT_TRUE;
static timer::time_point current;

static timer::time_point now() noexcept
{
    return (current);
}

static HMODULE WINAPI load(LPCWSTR path, HANDLE file, DWORD flags)
{
    ++loads;
    if (file || flags != LOAD_LIBRARY_SEARCH_SYSTEM32
        || std::wcscmp(path, L"api-ms-win-core-synch-l1-2-0.dll") != 0)
        valid = FT_FALSE;
    if (id == 9 || id == 11)
        return (ft_nullptr);
    return (reinterpret_cast<HMODULE>(&value));
}

static BOOL WINAPI release(HMODULE module)
{
    ++releases;
    if (module != reinterpret_cast<HMODULE>(&value))
        valid = FT_FALSE;
    return (TRUE);
}

static void WINAPI poll(DWORD delay)
{
    ++sleeps;
    if (delay != 1U || sleeps > 7)
        valid = FT_FALSE;
    current += std::chrono::milliseconds(1);
    if (id != 11 || sleeps > 7)
        value.store(38U);
}

static BOOL WINAPI wait_call(volatile VOID *address, PVOID compare, SIZE_T size, DWORD delay)
{
    ++waits;
    DWORD expected = INFINITE;
    if (id >= 6)
        expected = 7U;
    if (id == 8 && waits == 1)
        expected = INFINITE - 1U;
    if (address != &value || !compare || size != 4U
        || *static_cast<uint32_t *>(compare) != 37U || delay != expected || waits > 2)
        valid = FT_FALSE;
    if (waits > 2 || id == 2 || (id == 3 && waits == 2) || id == 7)
        value.store(38U);
    if (id <= 3)
        return (TRUE);
    DWORD error = ERROR_TIMEOUT;
    if (id == 4)
        error = ERROR_ACCESS_DENIED;
    if (id == 5)
        error = 0;
    if (id >= 6)
        current += std::chrono::milliseconds(delay);
    SetLastError(error);
    return (FALSE);
}

static void WINAPI wake_one(PVOID address)
{
    ++single;
    if (address != &value)
        valid = FT_FALSE;
}

static void WINAPI wake_all(PVOID address)
{
    ++broadcast;
    if (address != &value)
        valid = FT_FALSE;
}

static FARPROC WINAPI resolve(HMODULE module, LPCSTR name)
{
    if (module != reinterpret_cast<HMODULE>(&value))
        valid = FT_FALSE;
    if (std::strcmp(name, "WaitOnAddress") == 0)
        return (reinterpret_cast<FARPROC>(reinterpret_cast<void *>(wait_call)));
    if (std::strcmp(name, "WakeByAddressSingle") == 0)
        return (reinterpret_cast<FARPROC>(reinterpret_cast<void *>(wake_one)));
    if (id != 10 && std::strcmp(name, "WakeByAddressAll") == 0)
        return (reinterpret_cast<FARPROC>(reinterpret_cast<void *>(wake_all)));
    return (ft_nullptr);
}

static int32_t run(const char *arg)
{
    id = std::atoi(arg);
    g_cmp_wait_native.load = load;
    g_cmp_wait_native.resolve = resolve;
    g_cmp_wait_native.release = release;
    g_cmp_wait_native.sleep = poll;
    g_cmp_wait_native.now = now;
    int32_t result;
    if (id == 1)
        result = cmp_thread_wake_all_uint32(ft_nullptr);
    else if (id <= 5)
        result = cmp_thread_wait_uint32(&value, 37U);
    else if (id == 12)
        result = cmp_thread_wake_one_uint32(&value);
    else if (id == 13)
        result = cmp_thread_wake_all_uint32(&value);
    else
    {
        uint64_t budget = 7U;
        if (id == 8)
            budget = uint64_t{INFINITE} + 6U;
        result = cmp_thread_wait_uint32_timed(&value, 37U, budget);
    }
    int32_t expected = FT_ERR_SUCCESS;
    if (id == 1)
        expected = FT_ERR_INVALID_ARGUMENT;
    if (id == 4)
        expected = cmp_map_system_error_to_ft(ERROR_ACCESS_DENIED);
    if (id == 5)
        expected = FT_ERR_INTERNAL;
    if (id == 6 || id == 8 || id == 11)
        expected = FT_ERR_TIMEOUT;
    if (!valid || result != expected || loads != (id != 1) || releases != (id == 10))
        return (1);
    if (single != (id == 12) || broadcast != (id == 13))
        return (2);
    if (waits != (id >= 2 && id <= 8) + (id == 3 || id == 8))
        return (3);
    if (sleeps != (id == 9 || id == 10) + 7 * (id == 11))
        return (4);
    return (0);
}
}
