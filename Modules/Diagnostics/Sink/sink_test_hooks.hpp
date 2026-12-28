#ifndef SINK_TEST_HOOKS_HPP
# define SINK_TEST_HOOKS_HPP

# ifdef LIBFT_TEST_BUILD
#  include "sink.hpp"
#  include "../../Concurrency/PThread/pt_buffer.hpp"

struct sink_test_hooks : pt_buffer_test_hooks<sink_record *>
{
    inline static thread_local void *(*allocate_record)(std::size_t) = ft_nullptr;
    inline static thread_local void (*release_record)(void *) = ft_nullptr;
    inline static thread_local ft_bool fail_next_lock = FT_FALSE;
    inline static thread_local void (*after_detach)() = ft_nullptr;
};
# endif
#endif
