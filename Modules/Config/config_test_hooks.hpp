#ifndef CONFIG_TEST_HOOKS_HPP
# define CONFIG_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "config.hpp"

struct config_test_hooks
{
    inline static thread_local char **(*environment)() = ft_nullptr;
    inline static thread_local void (*before_entry_mutex)(config_entry *) = ft_nullptr;
    inline static thread_local void (*before_entry_initialize)() = ft_nullptr;
    inline static thread_local int32_t fail_read = 0;
    inline static thread_local int32_t reads = 0;
    inline static thread_local int32_t closes = 0;
    inline static thread_local int32_t lines = 0;
    inline static thread_local ft_bool read_error = FT_FALSE;
};
# endif
#endif
