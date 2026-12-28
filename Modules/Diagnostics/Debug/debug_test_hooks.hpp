#ifndef DEBUG_TEST_HOOKS_HPP
# define DEBUG_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "../../System/Compatebility/compatebility_stack_trace.hpp"
#  include "../../Core/Basic/class_nullptr.hpp"

struct debug_test_hooks
{
    inline static thread_local decltype(&cmp_stack_trace_symbolize_address) symbolize = ft_nullptr;
    inline static thread_local int32_t (*format)(char *, std::size_t, const char *) = ft_nullptr;
};
# endif
#endif
