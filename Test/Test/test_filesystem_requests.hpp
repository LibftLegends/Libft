#ifndef TEST_FILESYSTEM_REQUESTS_HPP
#define TEST_FILESYSTEM_REQUESTS_HPP
#include "../test_internal.hpp"
#include "../../Modules/Filesystem/filesystem.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cstring>
#include "test_cma_failure_injection.hpp"
#include <initializer_list>
#include <cstdio>
#include <cinttypes>

namespace
{
struct path_requests
{
    test_cma_failure_controller memory = {};
    inline static thread_local path_requests *active = ft_nullptr;
    ft_size_t sizes[16] = {};
    ft_bool growth[16] = {};
    ft_size_t count = 0U;
    ft_size_t deny = 0U;
    ft_size_t live_at_failure = 0U;

    static ft_bool reject(ft_size_t size, ft_bool resizing)
    {
        if (active->count >= 16U)
            return (FT_TRUE);
        active->sizes[active->count] = size;
        active->growth[active->count] = resizing;
        ++active->count;
        if (active->count != active->deny)
            return (FT_FALSE);
        active->live_at_failure = active->memory.allocation_slots;
        return (FT_TRUE);
    }

    static void *allocate(ft_size_t size, void *data)
    {
        if (reject(size, FT_FALSE))
            return (ft_nullptr);
        return (active->memory.hooks.allocate(size, data));
    }

    static void *resize(void *pointer, ft_size_t size, void *data)
    {
        if (reject(size, pointer != ft_nullptr))
            return (ft_nullptr);
        return (active->memory.hooks.reallocate(pointer, size, data));
    }

    ft_bool begin(ft_size_t failure = 0U)
    {
        if (test_cma_failure_controller_initialize(memory) != FT_ERR_SUCCESS
            || test_cma_failure_controller_begin(memory) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        active = this;
        deny = failure;
        cma_backend_hooks hooks = memory.hooks;
        hooks.allocate = allocate;
        hooks.reallocate = resize;
        return (cma_set_backend(&hooks) == FT_ERR_SUCCESS);
    }

    ~path_requests()
    {
        if (memory.active)
            (void)test_cma_failure_controller_end(memory);
        active = ft_nullptr;
    }

    ft_bool verify(std::initializer_list<ft_size_t> expected,
        ft_size_t live, ft_bool resize_failure = FT_FALSE)
    {
        const ft_size_t outstanding = memory.allocation_slots;
        const int32_t status = test_cma_failure_controller_end(memory);
        active = ft_nullptr;
        ft_bool ok = status == FT_ERR_SUCCESS && outstanding == 0U
            && count == expected.size() && live_at_failure == live
            && (deny == 0U || (count == deny && growth[deny - 1U] == resize_failure));
        ft_size_t index = 0U;
        while (index < expected.size())
        {
            if (sizes[index] != expected.begin()[index])
                ok = FT_FALSE;
            ++index;
        }
        if (!ok)
        {
            char message[384] = {};
            std::snprintf(message, sizeof(message),
                "requests=%" PRIu64 " live=%" PRIu64 " outstanding=%" PRIu64
                " sizes=%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64
                ",%" PRIu64 ",%" PRIu64,
                count, live_at_failure, outstanding, sizes[0], sizes[1], sizes[2],
                sizes[3], sizes[4], sizes[5]);
            ft_test_fail(message, __FILE__, __LINE__);
        }
        return (ok);
    }
};
}

#endif
