#ifndef FT_DEVELOPMENT_REGRESSION_HPP
# define FT_DEVELOPMENT_REGRESSION_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_regression_result
{
    ft_size_t first;
    ft_size_t different;
    uint32_t peak;
    ft_bool state_changed;
};

int32_t compare_frame(const uint32_t *expected, const uint32_t *actual,
    ft_size_t pixels, uint32_t tolerance, uint64_t expected_state, uint64_t state,
    ft_regression_result &result) noexcept;

#endif
