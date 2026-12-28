#ifndef FILESYSTEM_TEST_HOOKS_HPP
# define FILESYSTEM_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "../File/file_internal.hpp"
#  include "../../System/Compatebility/compatebility_internal.hpp"

struct filesystem_test_hooks
{
    decltype(&file_opendir) open = file_opendir;
    decltype(&file_directory_read_entry) read = file_directory_read_entry;
    decltype(&file_closedir) close = file_closedir;
    decltype(&cmp_get_temp_directory) temp = cmp_get_temp_directory;
};

inline thread_local filesystem_test_hooks g_filesystem_hooks;
# endif
#endif
