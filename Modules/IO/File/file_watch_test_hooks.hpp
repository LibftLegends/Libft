#ifndef FILE_WATCH_TEST_HOOKS_HPP
# define FILE_WATCH_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "../../Core/Basic/basic.hpp"
#  include "file_watch_event.hpp"
#  include "../../Core/Basic/class_nullptr.hpp"

struct file_watch_test_hooks
{
    void (*before_context)(ft_size_t);
    void (*before_path)();
    void (*before_launch)();
    ft_bool fail_start;
    int32_t starts;
    int32_t stops;
    int32_t destroys;
    int32_t requests;
    int32_t cleanups;
    int32_t destroy_error;
    void (*after_join)();
    ft_bool (*next_event)(cmp_file_watch_event *);
};

inline thread_local file_watch_test_hooks *g_watch_test_hooks = ft_nullptr;
# endif
#endif
