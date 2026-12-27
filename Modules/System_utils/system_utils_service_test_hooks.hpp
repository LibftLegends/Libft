#ifndef SYSTEM_UTILS_SERVICE_TEST_HOOKS_HPP
# define SYSTEM_UTILS_SERVICE_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "system_utils.hpp"
#  include <cstdio>

struct su_service_test_hooks
{
    FILE *(*reopen)(const char *, const char *, FILE *);
    void (*before_open)(void);
    int32_t (*close_pid)(int32_t);
    void (*before_directory)(void);
    int32_t (*release_console)(void);
    int32_t (*fork_process)(void);
    int32_t (*start_session)(void);
    void (*set_mask)(uint32_t);
    ft_bool fail_hangup;
};

extern thread_local su_service_test_hooks g_su_service_hooks;
ft_bool cmp_service_callback_present_for_test(void);

# endif
#endif
