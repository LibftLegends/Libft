#ifndef REGEX_TEST_HOOKS_HPP
# define REGEX_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD

enum class regex_test_stage
{
    uncached,
    hit,
    miss,
    insert,
    match,
    search,
    iterator,
    advance,
    replace,
    capture
};

using regex_test_callback = void (*)(regex_test_stage);
extern thread_local regex_test_callback g_regex_before_operation;
# endif
#endif
