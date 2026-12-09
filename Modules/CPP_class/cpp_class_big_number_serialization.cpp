#include "class_big_number.hpp"
#include "class_string.hpp"
#include <new>

ft_string *big_number_to_hex_string(const ft_big_number& number) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(number._initialised_state,
        "big_number_to_hex_string");
    return (number.format_base(16));
}

ft_big_number *big_number_from_hex_string(const char* hex_digits) noexcept
{
    int32_t error_out;
    return (big_number_from_hex_string(hex_digits, error_out));
}

ft_big_number *big_number_from_hex_string(const char *hex_digits,
    int32_t &error_out) noexcept
{
    ft_big_number *result = new (std::nothrow) ft_big_number();
    if (result == ft_nullptr)
    {
        error_out = ft_big_number::set_error(FT_ERR_NO_MEMORY);
        return (ft_nullptr);
    }
    error_out = result->initialize();
    if (error_out != FT_ERR_SUCCESS)
    {
        delete result;
        return (ft_nullptr);
    }
    if (!hex_digits)
    {
        error_out = ft_big_number::set_error(FT_ERR_INVALID_ARGUMENT);
        return (result);
    }
    const char *digits = hex_digits;
    const ft_bool negative = (digits[0] == '-');
    if (negative == FT_TRUE || digits[0] == '+')
        ++digits;
    if (digits[0] == '0' && (digits[1] == 'x' || digits[1] == 'X'))
        digits += 2;
    error_out = result->assign_base_digits(digits, 16U, negative);
    return (result);
}
