#include "../../../Modules/SCMA/SCMA.hpp"
#include "../../../Modules/SCMA/scma_internal.hpp"
#include <cstdio>
#include <thread>

int main()
{
    if (scma_enable_thread_safety_timed(1000U) != FT_ERR_SUCCESS)
        return (1);
    int32_t worker_result = FT_ERR_INVALID_STATE;
    std::thread worker([&worker_result]()
    {
        worker_result = scma_mutex_lock();
        if (worker_result == FT_ERR_SUCCESS)
            worker_result = scma_mutex_lock();
        // Thread-exit cleanup is responsible for both outstanding acquisitions.
        return ;
    });
    worker.join();
    if (worker_result != FT_ERR_SUCCESS)
        return (2);
    const int32_t disable_result = scma_disable_thread_safety_timed(500U);
    if (disable_result != FT_ERR_SUCCESS)
    {
        std::fprintf(stderr, "SCMA transition after worker exit failed with %d\n", disable_result);
        return (3);
    }
    return (scma_enable_thread_safety_timed(1000U) != FT_ERR_SUCCESS);
}
