#pragma once
#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/GetNextLine/gnl_stream.hpp"
#include "../../Modules/GetNextLine/gnl_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "test_gnl_file.hpp"
#include <cerrno>

namespace
{
struct line_operations;
thread_local line_operations *current_line_ops;

struct line_operations
{
    test_cma_failure_controller control{};
    const char *target = "";
    int32_t occurrence = 1;
    int32_t matches = 0;
    int32_t reads = 0;
    int32_t reject_read = 0;
    int32_t opened = -1;
    int32_t closed = -1;
    int32_t close_count = 0;
    int32_t close_error = FT_ERR_SUCCESS;
    int32_t close_status = FT_ERR_INTERNAL;
    int32_t close_errno = 0;
    int32_t armed = FT_ERR_INTERNAL;
    const char *stages[128]{};
    ft_size_t sizes[128]{};
    int32_t used = 0;
    ft_bool active = FT_FALSE;
    gnl_observer old_observer = g_gnl_observer;
    gnl_reader old_reader = g_gnl_reader;
    decltype(g_gnl_close) old_close = g_gnl_close;

    static void observe(const char *stage, ft_size_t size) noexcept
    {
        auto &ops = *current_line_ops;
        if (ops.used < 128)
        {
            ops.stages[ops.used] = stage;
            ops.sizes[ops.used++] = size;
        }
        if (std::strcmp(stage, "opened") == 0)
            ops.opened = static_cast<int32_t>(size);
        if (std::strcmp(stage, ops.target) != 0 || ++ops.matches != ops.occurrence)
            return ;
        auto operation = TEST_CMA_FAILURE_ALLOCATE;
        if (std::strcmp(stage, "combine") == 0 && ops.matches > 1)
            operation = TEST_CMA_FAILURE_REALLOCATE;
        ops.armed = test_cma_failure_controller_fail_next(ops.control, operation);
    }

    static int64_t read_chunk(gnl_stream &stream, char *buffer, ft_size_t size) noexcept
    {
        auto &ops = *current_line_ops;
        ++ops.reads;
        if (ops.reads == ops.reject_read)
            return (-1);
        return (stream.read(buffer, size));
    }

    static int32_t close_file(int32_t fd)
    {
        auto &ops = *current_line_ops;
        ++ops.close_count;
        ops.closed = fd;
        ops.close_status = cmp_close(fd);
        errno = 0;
        if (lseek(fd, 0, SEEK_CUR) == -1)
            ops.close_errno = errno;
        if (ops.close_status != FT_ERR_SUCCESS)
            return (ops.close_status);
        return (ops.close_error);
    }

    int32_t begin()
    {
        gnl_destroy_streams_for_tests();
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS
            || test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS)
            return (0);
        active = FT_TRUE;
        current_line_ops = this;
        g_gnl_observer = observe;
        g_gnl_reader = read_chunk;
        g_gnl_close = close_file;
        gnl_reset_all_streams();
        return (control.allocation_slots > 0U);
    }

    int32_t finish()
    {
        g_gnl_observer = old_observer;
        g_gnl_reader = old_reader;
        g_gnl_close = old_close;
        current_line_ops = ft_nullptr;
        gnl_destroy_streams_for_tests();
        const auto live = control.allocation_slots;
        active = FT_FALSE;
        const auto ended = test_cma_failure_controller_end(control);
        return (live == 0U && ended == FT_ERR_SUCCESS);
    }

    ~line_operations()
    {
        if (active)
            (void)finish();
    }

    int32_t count(const char *stage) const
    {
        int32_t index = 0;
        int32_t total = 0;
        while (index < used)
        {
            if (std::strcmp(stage, stages[index]) == 0)
                ++total;
            ++index;
        }
        return (total);
    }

    ft_size_t request(const char *stage, int32_t ordinal = 1) const
    {
        int32_t index = 0;
        while (index < used)
        {
            if (std::strcmp(stage, stages[index]) == 0 && --ordinal == 0)
                return (sizes[index]);
            ++index;
        }
        return (0U);
    }
};
}
