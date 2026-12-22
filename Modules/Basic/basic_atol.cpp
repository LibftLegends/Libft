#include "basic.hpp"
#include "../Basic/class_nullptr.hpp"
#include "limits.hpp"

int64_t ft_atol(const char *string)
{
    if (string == ft_nullptr)
        return (0);
    const char *cursor = string;
    while (*cursor == ' ' || (*cursor >= '\t' && *cursor <= '\r'))
        cursor++;
    ft_bool negative = FT_FALSE;
    if (*cursor == '+' || *cursor == '-')
    {
        negative = (*cursor == '-');
        cursor++;
    }
    uint64_t value = 0;
    while (*cursor >= '0' && *cursor <= '9')
    {
        value = value * 10U + static_cast<uint64_t>(*cursor - '0');
        cursor++;
    }
    if (negative == FT_TRUE)
        value = 0U - value;
    constexpr uint64_t SIGN_BIT = static_cast<uint64_t>(FT_LLONG_MAX) + 1U;
    if (value >= SIGN_BIT)
        return (FT_LLONG_MIN + static_cast<int64_t>(value - SIGN_BIT));
    return (static_cast<int64_t>(value));
}
