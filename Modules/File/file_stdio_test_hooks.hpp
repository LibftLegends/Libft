#ifndef FILE_STDIO_TEST_HOOKS_HPP
# define FILE_STDIO_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include <cstdio>

struct file_stdio_test_hooks
{
    decltype(&std::fseek) seek = std::fseek;
    decltype(&std::ftell) tell = std::ftell;
    decltype(&std::fwrite) write = std::fwrite;
    decltype(&std::fclose) close = std::fclose;
};

inline thread_local file_stdio_test_hooks g_file_stdio;
# endif
#endif
