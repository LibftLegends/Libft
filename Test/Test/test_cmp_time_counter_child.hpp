#ifndef TEST_CMP_TIME_COUNTER_CHILD_HPP
#define TEST_CMP_TIME_COUNTER_CHILD_HPP
#include "../../Modules/Compatebility/compatebility_time_test_hooks.hpp"
#include "../../Modules/Errno/errno.hpp"

namespace
{
struct counter_case
{
    int32_t id;
    int64_t ticks;
    int64_t frequency;
    int32_t status;
    int64_t expected;
};

// Each process loads one frequency. The adapter caches it for the process lifetime.
constexpr counter_case cases[] = {
    {15, 0, 0, FT_ERR_NO_MEMORY, -73},
    {16, 1, 0, FT_ERR_NO_MEMORY, -73},
    {17, 1, 0, FT_ERR_INVALID_OPERATION, -73},
    {18, 123, 10000000, FT_ERR_SUCCESS, 12300},
    {19, 4, 3, FT_ERR_SUCCESS, 1333333333},
    {20, INT64_MAX, 1, FT_ERR_OUT_OF_RANGE, -73},
    {25, 0, 0, FT_ERR_INVALID_OPERATION, 73},
    {26, 1999, 1000000000, FT_ERR_SUCCESS, 1}
};
const counter_case *selected = ft_nullptr;
int32_t counter_calls = 0;
int32_t frequency_calls = 0;

static BOOL WINAPI read_counter(LARGE_INTEGER *counter)
{
    ++counter_calls;
    if (selected->id == 15 || selected->id == 25)
    {
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return (FALSE);
    }
    counter->QuadPart = selected->ticks;
    return (TRUE);
}

static BOOL WINAPI read_frequency(LARGE_INTEGER *frequency)
{
    ++frequency_calls;
    if (counter_calls != 1 || selected->id == 16)
    {
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return (FALSE);
    }
    frequency->QuadPart = selected->frequency;
    return (TRUE);
}

static int32_t run_counter_child(const char *id)
{
    if (!id || id[0] < '0' || id[0] > '9' || id[1] < '0' || id[1] > '9' || id[2] != 0)
        return (2);
    const int32_t number = (id[0] - '0') * 10 + id[1] - '0';
    ft_size_t index = 0;
    while (index < sizeof(cases) / sizeof(cases[0]))
    {
        if (cases[index].id == number)
            selected = &cases[index];
        ++index;
    }
    if (!selected)
        return (2);
    g_cmp_time_native.call_QueryPerformanceCounter = read_counter;
    g_cmp_time_native.call_QueryPerformanceFrequency = read_frequency;
    int32_t status;
    int64_t observed = -73;
    if (selected->id == 25 || selected->id == 26)
    {
        uint64_t micros = 73;
        status = cmp_active_clock_now_microseconds(&micros);
        observed = static_cast<int64_t>(micros);
    }
    else
        status = cmp_high_resolution_time(&observed);
    int32_t expected_calls = 1;
    if (selected->id == 15 || selected->id == 25)
        expected_calls = 0;
    if (counter_calls != 1 || frequency_calls != expected_calls)
        return (3);
    if (status != selected->status)
        return (4);
    if (observed != selected->expected)
        return (5);
    return (0);
}
}
#endif
