#include "regression.hpp"

int32_t compare_frame(const uint32_t *expected, const uint32_t *actual,
    ft_size_t pixels, uint32_t tolerance, uint64_t expected_state, uint64_t state,
    ft_regression_result &result) noexcept
{
    if (tolerance > 255 || (pixels && (!expected || !actual)))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_regression_result next{SIZE_MAX, 0, 0, expected_state != state};
    ft_size_t index = 0;
    while (index < pixels)
    {
        uint32_t shift = 0;
        uint32_t maximum = 0;
        while (shift < 32)
        {
            int32_t delta = static_cast<int32_t>((expected[index] >> shift) & 255U)
                - static_cast<int32_t>((actual[index] >> shift) & 255U);
            if (delta < 0)
                delta = -delta;
            if (static_cast<uint32_t>(delta) > maximum)
                maximum = static_cast<uint32_t>(delta);
            shift += 8;
        }
        if (maximum > next.peak)
            next.peak = maximum;
        if (maximum > tolerance)
        {
            if (!next.different)
                next.first = index;
            next.different++;
        }
        index++;
    }
    result = next;
    return (FT_ERR_SUCCESS);
}
