#ifndef SYSTEM_UTILS_ENV_TEST_HOOKS_HPP
# define SYSTEM_UTILS_ENV_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "../../Core/Basic/basic.hpp"

struct su_environment_probe
{
    char **entries;
    int32_t (*apply)(const char *name, const char *value);
    int32_t lock_error;
    int32_t unlock_error;
    uint32_t enumerations;
    ft_size_t parsed_bytes;
    ft_size_t change_bytes;
    void (*before_change)();
};

extern thread_local su_environment_probe *su_environment_probe_for_test;
# endif
#endif
