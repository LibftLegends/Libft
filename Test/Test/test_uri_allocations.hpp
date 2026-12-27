#ifndef TEST_URI_ALLOCATIONS_HPP
# define TEST_URI_ALLOCATIONS_HPP

# include "test_cma_failure_injection.hpp"
# include "../../Modules/CMA/cma_internal.hpp"
# include "../../Modules/URI/uri.hpp"

struct uri_allocation_probe
{
    test_cma_failure_controller controller{};
    ft_size_t sizes[24]{};
    ft_size_t attempts = 0U;
    ft_size_t frees = 0U;
    inline static thread_local uri_allocation_probe *current = ft_nullptr;
    decltype(controller.hooks.allocate) allocate = ft_nullptr;
    decltype(controller.hooks.deallocate) release = ft_nullptr;

    static void *observe_request(ft_size_t size, void *context)
    {
        if (current->attempts < 24U)
            current->sizes[current->attempts] = size;
        current->attempts++;
        return (current->allocate(size, context));
    }

    static void observe_free(void *memory, void *context)
    {
        current->frees++;
        current->release(memory, context);
        return ;
    }

    int32_t begin(ft_size_t denial = 0U)
    {
        int32_t result = test_cma_failure_controller_initialize(controller);
        if (result == FT_ERR_SUCCESS && denial != 0U)
            result = test_cma_failure_controller_fail_on_call(
                controller, TEST_CMA_FAILURE_ALLOCATE, denial);
        if (result == FT_ERR_SUCCESS)
            result = test_cma_failure_controller_begin(controller);
        if (result != FT_ERR_SUCCESS)
            return (result);
        current = this;
        allocate = controller.hooks.allocate;
        release = controller.hooks.deallocate;
        controller.hooks.allocate = observe_request;
        controller.hooks.deallocate = observe_free;
        g_cma_malloc_failure_for_test = {};
        return (cma_set_backend(&controller.hooks));
    }

    ft_bool denied(ft_size_t attempt, ft_size_t bytes) const
    {
        const cma_malloc_failure &failure = g_cma_malloc_failure_for_test;
        return (attempts == attempt && sizes[attempt - 1U] == bytes
            && controller.allocation_attempts == attempt && controller.denied_size == bytes
            && controller.allocation_slots == 0U && failure.size == bytes
            && failure.error == FT_ERR_NO_MEMORY && failure.phase != ft_nullptr
            && ft_strcmp(failure.phase, "allocation backend") == 0);
    }

    ~uri_allocation_probe()
    {
        if (controller.active)
            (void)test_cma_failure_controller_end(controller);
        current = ft_nullptr;
        g_cma_malloc_failure_for_test = {};
    }
};

#endif
