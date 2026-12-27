#ifndef SYSTEM_UTILS_COPY_TEST_HOOKS_HPP
# define SYSTEM_UTILS_COPY_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "system_utils.hpp"
#  include "../Compatebility/compatebility_internal.hpp"

struct su_copy_test_hooks
{
    int32_t (*open_source)(const char *, int32_t) = su_open;
    int32_t (*open_target)(const char *, int32_t, mode_t) = su_open;
    decltype(&su_read) read_source = su_read;
    decltype(&su_write) write_target = su_write;
    decltype(&su_close) close_file = su_close;
    decltype(&cmp_directory_exists) inspect_source = cmp_directory_exists;
    decltype(&cmp_dir_open) open_directory = cmp_dir_open;
    decltype(&cmp_dir_read) read_entry = cmp_dir_read;
    decltype(&cmp_dir_close) close_directory = cmp_dir_close;
    void (*before_prefix)(const char *) = ft_nullptr;
};

extern thread_local su_copy_test_hooks g_su_copy_hooks;
# endif
#endif
