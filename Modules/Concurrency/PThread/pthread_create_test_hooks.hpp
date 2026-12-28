#ifndef PTHREAD_CREATE_TEST_HOOKS_HPP
# define PTHREAD_CREATE_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "../../Core/Basic/class_nullptr.hpp"

#include <cstdint>
#include "../../Core/Basic/basic.hpp"
struct pt_start_observer
{
    ft_bool reject{};
    int32_t attempts{};
    int32_t releases{};
    uintptr_t allocated{};
    uintptr_t released{};
    void (*before_entry)(){};
    void (*after_cleanup)(){};
};
inline thread_local pt_start_observer *pt_start_for_test{};
inline thread_local int (*pt_create_error_for_test)() = ft_nullptr;
# endif
#endif
