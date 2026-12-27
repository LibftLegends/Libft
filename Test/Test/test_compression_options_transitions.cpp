#include "../test_internal.hpp"
#include "../../Modules/Compression/compression.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/Compression/compression_options_internal.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include <zlib.h>


// CSO-L01
FT_TEST(test_compression_options_fresh)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, owner._mutex);
    FT_ASSERT(!owner._thread_safety_enabled.load());
    return (1);
}

// CSO-L02
FT_TEST(test_compression_options_initialize)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, owner._mutex);
    FT_ASSERT(!owner._thread_safety_enabled.load());
    return (1);
}

// CSO-L03
FT_TEST(test_compression_options_destroy)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, owner._mutex);
    FT_ASSERT(!owner._thread_safety_enabled.load());
    return (1);
}

// CSO-L04
FT_TEST(test_compression_options_reactivate)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_input_buffer_size(512U));
    FT_ASSERT_EQ(512U, owner.get_input_buffer_size().value);
    return (1);
}

// CSO-L05
FT_TEST(test_compression_options_enable_twice)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    const pt_recursive_mutex *original = owner._mutex;
    FT_ASSERT(original != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(original, owner._mutex);
    return (1);
}

// CSO-L06
FT_TEST(test_compression_options_disable_twice)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(ft_nullptr, owner._mutex);
    FT_ASSERT(!owner._thread_safety_enabled.load());
    return (1);
}

// CSO-L07
FT_TEST(test_compression_options_outer_mutex_denial)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(sizeof(pt_recursive_mutex) - 1U);
    const int32_t status = owner.enable_thread_safety();
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), failure.size);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(ft_nullptr, owner._mutex);
    FT_ASSERT(!owner._thread_safety_enabled.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// CSO-L08
FT_TEST(test_compression_options_scoped_mutex_cleanup)
{
    test_cma_failure_controller memory{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(memory));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(memory));
    ft_bool owned = FT_FALSE;
    {
        t_compress_stream_options owner;
        owned = owner.initialize() == FT_ERR_SUCCESS
            && owner.enable_thread_safety() == FT_ERR_SUCCESS
            && owner._mutex != ft_nullptr && memory.allocation_slots == 1U
            && memory.allocations[0].memory_pointer == owner._mutex;
    }
    const ft_size_t remaining = memory.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(memory));
    FT_ASSERT(owned);
    FT_ASSERT_EQ(0U, remaining);
    return (1);
}

// CMP-LM01
FT_TEST(test_compression_options_duplicate_initialize)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
    }));
    return (1);
}

// CMP-LM02a
FT_TEST(test_compression_options_destroy_uninitialised)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, owner._mutex);
    FT_ASSERT(!owner._thread_safety_enabled.load());
    return (1);
}

// CMP-LM02b
FT_TEST(test_compression_options_destroy_destroyed)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(ft_nullptr, owner._mutex);
    FT_ASSERT(!owner._thread_safety_enabled.load());
    return (1);
}

// CMP-LM03
FT_TEST(test_compression_options_native_mutex_denial)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const int32_t status = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(ft_nullptr, owner._mutex);
    FT_ASSERT(!owner._thread_safety_enabled.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// CSK-01
FT_TEST(test_compression_options_speed_fresh)
{
    t_compress_stream_options owner;
    ft_compress_stream_apply_speed_preset(&owner);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    s_compress_stream_options_snapshot view{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.snapshot(&view));
    FT_ASSERT_EQ(16384U, view.input_buffer_size);
    FT_ASSERT_EQ(16384U, view.output_buffer_size);
    FT_ASSERT_EQ(Z_BEST_SPEED, view.compression_level);
    FT_ASSERT_EQ(MAX_WBITS - 2, view.window_bits);
    FT_ASSERT_EQ(MAX_MEM_LEVEL - 2, view.memory_level);
    FT_ASSERT_EQ(Z_DEFAULT_STRATEGY, view.strategy);
    return (1);
}

// CSK-02
FT_TEST(test_compression_options_speed_destroyed)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_compress_stream_apply_speed_preset(&owner);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    s_compress_stream_options_snapshot view{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.snapshot(&view));
    FT_ASSERT_EQ(16384U, view.input_buffer_size);
    FT_ASSERT_EQ(16384U, view.output_buffer_size);
    FT_ASSERT_EQ(Z_BEST_SPEED, view.compression_level);
    FT_ASSERT_EQ(MAX_WBITS - 2, view.window_bits);
    FT_ASSERT_EQ(MAX_MEM_LEVEL - 2, view.memory_level);
    FT_ASSERT_EQ(Z_DEFAULT_STRATEGY, view.strategy);
    return (1);
}

// CSK-03
FT_TEST(test_compression_options_ratio_fresh)
{
    t_compress_stream_options owner;
    ft_compress_stream_apply_ratio_preset(&owner);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    s_compress_stream_options_snapshot view{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.snapshot(&view));
    FT_ASSERT_EQ(32768U, view.input_buffer_size);
    FT_ASSERT_EQ(32768U, view.output_buffer_size);
    FT_ASSERT_EQ(Z_BEST_COMPRESSION, view.compression_level);
    FT_ASSERT_EQ(MAX_WBITS, view.window_bits);
    FT_ASSERT_EQ(MAX_MEM_LEVEL, view.memory_level);
    FT_ASSERT_EQ(Z_DEFAULT_STRATEGY, view.strategy);
    return (1);
}

// CSK-04
FT_TEST(test_compression_options_ratio_destroyed)
{
    t_compress_stream_options owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_compress_stream_apply_ratio_preset(&owner);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    s_compress_stream_options_snapshot view{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.snapshot(&view));
    FT_ASSERT_EQ(32768U, view.input_buffer_size);
    FT_ASSERT_EQ(32768U, view.output_buffer_size);
    FT_ASSERT_EQ(Z_BEST_COMPRESSION, view.compression_level);
    FT_ASSERT_EQ(MAX_WBITS, view.window_bits);
    FT_ASSERT_EQ(MAX_MEM_LEVEL, view.memory_level);
    FT_ASSERT_EQ(Z_DEFAULT_STRATEGY, view.strategy);
    return (1);
}
