#ifndef YAML_FILE_OPERATIONS_HPP
# define YAML_FILE_OPERATIONS_HPP

#include "../../System/System_utils/system_utils.hpp"

struct yaml_file_operations
{
    decltype(&su_read) read = su_read;
    decltype(&su_close) close = su_close;
};

#ifdef LIBFT_TEST_BUILD
inline thread_local yaml_file_operations g_yaml_file_operations;
#else
inline constexpr yaml_file_operations g_yaml_file_operations = {};
#endif
#endif
