#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_cma_checked_free_releases_backend_allocation)
{
    test_cma_failure_controller controller = {};
    void *memory_pointer;
    ft_size_t slots_before_release;
    ft_size_t slots_after_release;
    ft_size_t allocation_index;
    int32_t initialize_status;
    int32_t begin_status;
    int32_t checked_free_status;
    int32_t cleanup_status;
    ft_bool setup_succeeded;

    memory_pointer = ft_nullptr;
    slots_before_release = 0U;
    slots_after_release = 0U;
    initialize_status = test_cma_failure_controller_initialize(controller);
    begin_status = FT_ERR_INVALID_STATE;
    checked_free_status = FT_ERR_INVALID_STATE;
    setup_succeeded = FT_FALSE;
    if (initialize_status == FT_ERR_SUCCESS)
        begin_status = test_cma_failure_controller_begin(controller);
    if (begin_status == FT_ERR_SUCCESS)
    {
        slots_before_release = controller.allocation_slots;
        memory_pointer = cma_malloc(64U);
        if (memory_pointer != ft_nullptr
            && controller.allocation_slots == slots_before_release + 1U)
        {
            allocation_index = 0U;
            while (allocation_index < controller.allocation_slots)
            {
                if (controller.allocations[allocation_index].memory_pointer
                    == memory_pointer)
                    setup_succeeded = FT_TRUE;
                allocation_index += 1U;
            }
        }
        if (setup_succeeded == FT_TRUE)
        {
            checked_free_status = cma_checked_free(memory_pointer);
            slots_after_release = controller.allocation_slots;
        }
    }
    cleanup_status = test_cma_failure_controller_end(controller);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, begin_status);
    FT_ASSERT_EQ(FT_TRUE, setup_succeeded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checked_free_status);
    FT_ASSERT_EQ(slots_before_release, slots_after_release);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup_status);
    return (1);
}
