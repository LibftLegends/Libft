#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/CMA/cma_internal.hpp"
#include <cstdio>
#include <thread>

int main()
{
    if (cma_enable_thread_safety_timed(1000U) != FT_ERR_SUCCESS)
        return (1);
    int32_t worker_result = FT_ERR_INVALID_STATE;
    std::thread worker([&worker_result]()
    {
        ft_bool outer_lock = FT_FALSE;
        ft_bool inner_lock = FT_FALSE;
        worker_result = cma_lock_allocator(&outer_lock);
        if (worker_result == FT_ERR_SUCCESS && outer_lock == FT_TRUE)
            worker_result = cma_lock_allocator(&inner_lock);
        if (inner_lock != FT_TRUE)
            worker_result = FT_ERR_INVALID_STATE;
        // Thread-exit cleanup is responsible for both outstanding acquisitions.
        return ;
    });
    worker.join();
    if (worker_result != FT_ERR_SUCCESS)
        return (2);
    const int32_t disable_result = cma_disable_thread_safety_timed(500U);
    if (disable_result != FT_ERR_SUCCESS)
    {
        std::fprintf(stderr, "CMA transition after worker exit failed with %d\n", disable_result);
        return (3);
    }
    return (cma_enable_thread_safety_timed(1000U) != FT_ERR_SUCCESS);
}
