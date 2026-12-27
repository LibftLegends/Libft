#pragma once
#include "../../Modules/Compatebility/compatebility_diagnostic_test_hooks.hpp"
#include "../../Modules/Printf/printf.hpp"
#include <atomic>
#include <thread>

namespace diagnostic_child
{
static int32_t script;
static std::atomic<int32_t> opens{0};
static std::atomic<int32_t> closes{0};
static std::atomic<int32_t> initializes{0};
static std::atomic<int32_t> symbols{0};
static std::atomic<int32_t> lines{0};
static std::atomic<int32_t> failures{0};
static const void *dll_address;

static FILE *open_helper(const char *command, const char *mode)
{
    ++opens;
    if (!std::strstr(command, "addr2line") || std::strcmp(mode, "r") != 0)
        ++failures;
    FILE *stream = std::tmpfile();
    if (stream)
    {
        std::fputs("fixture_main\n", stream);
        if (script == 2)
            std::fputs("fixture.cpp:17\n", stream);
        std::rewind(stream);
    }
    return (stream);
}

static int close_helper(FILE *stream)
{
    ++closes;
    return (std::fclose(stream));
}

static DWORD WINAPI options(DWORD flags)
{
    return (flags);
}

static BOOL WINAPI initialize(HANDLE, PCSTR, BOOL)
{
    ++initializes;
    if (script == 21)
        return (FALSE);
    return (TRUE);
}

static BOOL WINAPI lookup(HANDLE, DWORD64 address, PDWORD64 displacement, PSYMBOL_INFO info)
{
    ++symbols;
    if (script == 23)
    {
        if (closes.load() != 1)
            ++failures;
    }
    else if (address != reinterpret_cast<DWORD64>(dll_address))
        ++failures;
    if (script == 22)
        return (FALSE);
    *displacement = 0;
    std::strcpy(info->Name, "fixture_fallback");
    return (TRUE);
}

static BOOL WINAPI line(HANDLE, DWORD64, PDWORD, PIMAGEHLP_LINE64)
{
    ++lines;
    return (FALSE);
}

static void install()
{
    auto &calls = g_cmp_diagnostic_native;
    calls.call_popen = open_helper;
    calls.call_pclose = close_helper;
    calls.call_SymSetOptions = options;
    calls.call_SymInitialize = initialize;
    calls.call_SymFromAddr = lookup;
    calls.call_SymGetLineFromAddr64 = line;
}

static ft_bool matches(const void *address, const char *name, const char *source)
{
    char symbol[128] = "seed";
    char location[128] = "seed";
    return (cmp_stack_trace_symbolize_address(address, symbol, sizeof(symbol),
            location, sizeof(location)) == FT_ERR_SUCCESS
        && std::strcmp(symbol, name) == 0 && std::strcmp(location, source) == 0);
}

static void repeat()
{
    install();
    int32_t left = 16;
    while (left-- > 0)
    {
        if (!matches(reinterpret_cast<const void *>(&repeat), "fixture_main", "fixture.cpp:17")
            || !matches(dll_address, "fixture_fallback", ""))
            ++failures;
    }
}

static int32_t run(const char *arg)
{
    script = std::atoi(arg);
    dll_address = reinterpret_cast<const void *>(GetProcAddress(
            GetModuleHandleA("kernel32.dll"), "GetCurrentProcessId"));
    if (!dll_address)
        return (1);
    install();
    const void *executable = reinterpret_cast<const void *>(&repeat);
    if (script == 2)
    {
        if (!matches(executable, "fixture_main", "fixture.cpp:17"))
            return (2);
        std::thread first(repeat);
        std::thread second(repeat);
        first.join();
        second.join();
        if (opens != 1 || closes != 1 || symbols != 32 || lines != 32)
            return (3);
    }
    else if (script == 21)
    {
        char symbol[64] = "seed";
        char location[64] = "seed";
        if (cmp_stack_trace_symbolize_address(dll_address, symbol, sizeof(symbol),
                location, sizeof(location)) != FT_ERR_NOT_FOUND
            || symbol[0] || location[0] || opens || symbols || lines)
            return (4);
    }
    else if (script == 22)
    {
        char raw[64]{};
        if (pf_snprintf(raw, sizeof(raw), "%p", dll_address) <= 0
            || !matches(dll_address, raw, "") || opens || symbols != 1 || lines != 1)
            return (5);
    }
    else if (script == 23)
    {
        if (!matches(executable, "fixture_fallback", "") || opens != 1
            || closes != 1 || symbols != 1 || lines != 1)
            return (6);
    }
    if (failures || initializes != 1)
        return (7);
    return (0);
}
}
