#ifndef ANALYTICS_TEST_IO_HPP
# define ANALYTICS_TEST_IO_HPP

#ifdef LIBFT_TEST_BUILD
#include "../../Core/Basic/basic.hpp"
#include <cstdio>

struct analytics_test_io
{
    ft_size_t (*write)(const char *, ft_size_t, std::FILE *);
    int32_t (*flush)(std::FILE *);
    int32_t (*close)(std::FILE *);
    ft_bool fail_worker_start;
    uint32_t worker_attempts;
};

extern thread_local analytics_test_io analytics_io;
#endif
#endif
