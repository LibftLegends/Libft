#include "basic.hpp"
#include "limits.hpp"
#include "../Errno/errno.hpp"
#include "../Basic/class_nullptr.hpp"
#include <limits>

static void parse_set_end(char **end_pointer, const char *position)
{
    if (end_pointer != ft_nullptr)
        *end_pointer = const_cast<char *>(position);
    return ;
}

template <typename UnsignedType>
static int32_t parse_unsigned_decimal(const char *string, char **end_pointer,
    UnsignedType *value_pointer)
{
    constexpr UnsignedType CUTOFF = std::numeric_limits<UnsignedType>::max() / 10U;
    constexpr UnsignedType LAST_DIGIT = std::numeric_limits<UnsignedType>::max() % 10U;
    ft_size_t index;
    UnsignedType accumulator;
    uint32_t digit;

    if (string == ft_nullptr || value_pointer == ft_nullptr)
        return (FT_ERR_INVALID_POINTER);
    parse_set_end(end_pointer, string);
    index = 0;
    while (ft_isspace(static_cast<int32_t>(string[index])) != 0)
        index++;
    if (string[index] == '+' || string[index] == '-')
    {
        if (string[index] == '-')
            return (FT_ERR_INVALID_ARGUMENT);
        index++;
    }
    accumulator = 0;
    if (string[index] < '0' || string[index] > '9')
        return (FT_ERR_INVALID_ARGUMENT);
    while (string[index] >= '0' && string[index] <= '9')
    {
        digit = static_cast<uint32_t>(string[index] - '0');
        if (accumulator > CUTOFF
            || (accumulator == CUTOFF && digit > LAST_DIGIT))
        {
            parse_set_end(end_pointer, string + index);
            return (FT_ERR_OUT_OF_RANGE);
        }
        accumulator = accumulator * 10U + digit;
        index++;
    }
    *value_pointer = accumulator;
    parse_set_end(end_pointer, string + index);
    return (FT_ERR_SUCCESS);
}

int32_t ft_parse_uint32(const char *string, char **end_pointer,
    uint32_t *value_pointer)
{
    return (parse_unsigned_decimal(string, end_pointer, value_pointer));
}

int32_t ft_parse_uint64(const char *string, char **end_pointer,
    uint64_t *value_pointer)
{
    return (parse_unsigned_decimal(string, end_pointer, value_pointer));
}

int32_t ft_parse_int64(const char *string, char **end_pointer,
    int64_t *value_pointer)
{
    ft_size_t index;
    uint64_t accumulator;
    constexpr uint64_t CUTOFF = static_cast<uint64_t>(FT_LLONG_MAX) / 10U;
    constexpr uint32_t POSITIVE_LAST_DIGIT = FT_LLONG_MAX % 10U;
    uint32_t last_digit;
    uint32_t digit;
    ft_bool negative;

    if (string == ft_nullptr || value_pointer == ft_nullptr)
        return (FT_ERR_INVALID_POINTER);
    parse_set_end(end_pointer, string);
    index = 0;
    while (ft_isspace(static_cast<int32_t>(string[index])) != 0)
        index++;
    negative = FT_FALSE;
    if (string[index] == '+' || string[index] == '-')
    {
        if (string[index] == '-')
            negative = FT_TRUE;
        index++;
    }
    if (string[index] < '0' || string[index] > '9')
        return (FT_ERR_INVALID_ARGUMENT);
    last_digit = POSITIVE_LAST_DIGIT;
    if (negative == FT_TRUE)
        ++last_digit;
    accumulator = 0;
    while (string[index] >= '0' && string[index] <= '9')
    {
        digit = static_cast<uint32_t>(string[index] - '0');
        if (accumulator > CUTOFF
            || (accumulator == CUTOFF && digit > last_digit))
        {
            parse_set_end(end_pointer, string + index);
            return (FT_ERR_OUT_OF_RANGE);
        }
        accumulator = accumulator * 10ULL + digit;
        index++;
    }
    if (negative == FT_TRUE)
    {
        if (accumulator == 9223372036854775808ULL)
            *value_pointer = FT_LLONG_MIN;
        else
            *value_pointer = -static_cast<int64_t>(accumulator);
    }
    else
        *value_pointer = static_cast<int64_t>(accumulator);
    parse_set_end(end_pointer, string + index);
    return (FT_ERR_SUCCESS);
}
