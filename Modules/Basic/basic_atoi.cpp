#include "basic.hpp"
#include "../Basic/class_nullptr.hpp"
#include "limits.hpp"

int32_t ft_atoi(const char *string)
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
    uint32_t value = 0;
    while (*cursor >= '0' && *cursor <= '9')
    {
        value = value * 10U + static_cast<uint32_t>(*cursor - '0');
        cursor++;
    }
    if (negative == FT_TRUE)
        value = 0U - value;
    constexpr uint32_t SIGN_BIT = static_cast<uint32_t>(FT_INT32_MAX) + 1U;
    if (value >= SIGN_BIT)
        return (FT_INT32_MIN + static_cast<int32_t>(value - SIGN_BIT));
    return (static_cast<int32_t>(value));
}
