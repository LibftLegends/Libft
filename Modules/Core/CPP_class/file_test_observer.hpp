#pragma once
#ifdef LIBFT_TEST_BUILD
#include "../Basic/basic.hpp"
#include "../Errno/errno.hpp"
#include "../Basic/class_nullptr.hpp"

struct file_test_observer
{
    static inline thread_local file_test_observer *current = ft_nullptr;
    file_test_observer *previous = current;
    int32_t closed[4] = {-1, -1, -1, -1};
    uint32_t closes = 0;
    uint32_t opens = 0;
    int32_t fail_close = -1;
    int32_t fail_seek = -1;
    int32_t sought = -1;
    int64_t offset = 0;
    int32_t origin = 0;

    file_test_observer() { current = this; }
    ~file_test_observer() { current = previous; }

    int32_t released(int32_t descriptor, int32_t result)
    {
        if (closes < 4U)
            closed[closes] = descriptor;
        ++closes;
        if (result == FT_ERR_SUCCESS && descriptor == fail_close)
        {
            fail_close = -1;
            return (FT_ERR_IO);
        }
        return (result);
    }
};
#endif
