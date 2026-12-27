#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Sink/sink.hpp"

static thread_local int32_t g_tracer_order[9];
static thread_local ft_size_t g_tracer_count;

template <int32_t Index>
static void record_tracer(const char *)
{
    if (g_tracer_count < 9U)
        g_tracer_order[g_tracer_count] = Index;
    ++g_tracer_count;
    return ;
}

static ft_bool tracer_denial(const cma_malloc_failure &failure, ft_size_t count)
{
    return (failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0
        && failure.error == FT_ERR_NO_MEMORY && failure.allocation_limit == 1U
        && failure.size >= count * sizeof(t_su_resource_tracer));
}

// SU-TR-01
FT_TEST(test_system_utils_tracer_insert_denied)
{
    su_clear_resource_tracers();
    g_tracer_count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    g_cma_malloc_failure_for_test = {};
    const int32_t result = su_register_resource_tracer(record_tracer<1>);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const int32_t reset = cma_set_alloc_limit(0U);
    const int32_t absent = su_unregister_resource_tracer(record_tracer<1>);
    const int32_t retry = su_register_resource_tracer(record_tracer<1>);
    su_run_resource_tracers("insert retry");
    su_clear_resource_tracers();
    sink_clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(tracer_denial(failure, 1U));
    FT_ASSERT_EQ(-1, absent);
    FT_ASSERT_EQ(0, retry);
    FT_ASSERT_EQ(1U, g_tracer_count);
    FT_ASSERT_EQ(1, g_tracer_order[0]);
    return (1);
}

// SU-TR-02
FT_TEST(test_system_utils_tracer_snapshot_denied)
{
    const t_su_resource_tracer callbacks[] = {
        record_tracer<1>, record_tracer<2>, record_tracer<3>,
        record_tracer<4>, record_tracer<5>, record_tracer<6>,
        record_tracer<7>, record_tracer<8>, record_tracer<9>
    };
    su_clear_resource_tracers();
    g_tracer_count = 0U;
    ft_size_t index = 0U;
    while (index < 9U && su_register_resource_tracer(callbacks[index]) == 0)
        ++index;
    if (index != 9U || cma_set_alloc_limit(1U) != FT_ERR_SUCCESS)
    {
        su_clear_resource_tracers();
        return (0);
    }
    g_cma_malloc_failure_for_test = {};
    su_run_resource_tracers("denied");
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const int32_t reset = cma_set_alloc_limit(0U);
    const ft_size_t premature = g_tracer_count;
    su_run_resource_tracers("snapshot retry");
    su_clear_resource_tracers();
    sink_clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT(tracer_denial(failure, 9U));
    FT_ASSERT_EQ(0U, premature);
    FT_ASSERT_EQ(9U, g_tracer_count);
    index = 0U;
    while (index < 9U)
    {
        FT_ASSERT_EQ(index + 1U, static_cast<ft_size_t>(g_tracer_order[index]));
        ++index;
    }
    return (1);
}
