#include "../test_internal.hpp"
#include "../../Modules/Compression/compression.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/Compression/compression_options_internal.hpp"
#include <zlib.h>

using options_snapshot = s_compress_stream_options_snapshot;

static int32_t progress(const t_compress_stream_progress *, void *)
{
    return (0);
}

static int32_t cancel(const t_compress_stream_progress *, void *)
{
    return (1);
}

static ft_bool equal_snapshot(const options_snapshot &left, const options_snapshot &right)
{
    return (left.input_buffer_size == right.input_buffer_size
        && left.output_buffer_size == right.output_buffer_size
        && left.progress_callback == right.progress_callback
        && left.cancel_callback == right.cancel_callback
        && left.callback_user_data == right.callback_user_data
        && left.compression_level == right.compression_level
        && left.window_bits == right.window_bits
        && left.memory_level == right.memory_level
        && left.strategy == right.strategy);
}

struct access_fixture
{
    t_compress_stream_options owner;
    int32_t context = 71;
    options_snapshot expected{128U, 256U, progress, cancel, &context, 5, 12, 6, Z_FILTERED};

    ft_bool prepare()
    {
        return (owner.initialize() == FT_ERR_SUCCESS
            && owner.set_input_buffer_size(128U) == FT_ERR_SUCCESS
            && owner.set_output_buffer_size(256U) == FT_ERR_SUCCESS
            && owner.set_callbacks(progress, cancel, &context) == FT_ERR_SUCCESS
            && owner.set_compression_level(5) == FT_ERR_SUCCESS
            && owner.set_window_bits(12) == FT_ERR_SUCCESS
            && owner.set_memory_level(6) == FT_ERR_SUCCESS
            && owner.set_strategy(Z_FILTERED) == FT_ERR_SUCCESS
            && owner.enable_thread_safety() == FT_ERR_SUCCESS && owner._mutex != ft_nullptr);
    }

    ft_bool unchanged() const
    {
        options_snapshot actual{};
        return (owner.snapshot(&actual) == FT_ERR_SUCCESS && equal_snapshot(expected, actual));
    }

    template <typename Operation>
    auto reject(Operation operation)
    {
        const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
        pt_recursive_mutex_fail_lock_for_test = owner._mutex;
        auto result = operation(owner);
        pt_recursive_mutex_fail_lock_for_test = previous;
        return (result);
    }
};

// CSK-05
FT_TEST(test_compression_options_snapshot_all_fields)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O01
FT_TEST(test_compression_options_lock_reset)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.reset());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O02
FT_TEST(test_compression_options_lock_set_input_buffer_size)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.set_input_buffer_size(512U));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O03
FT_TEST(test_compression_options_lock_set_output_buffer_size)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.set_output_buffer_size(1024U));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O04
FT_TEST(test_compression_options_lock_set_progress_callback)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t other = 3;
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.set_progress_callback(cancel, &other));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O05
FT_TEST(test_compression_options_lock_set_cancel_callback)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t other = 3;
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.set_cancel_callback(progress, &other));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O06
FT_TEST(test_compression_options_lock_set_callbacks)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t other = 3;
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.set_callbacks(cancel, progress, &other));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O07
FT_TEST(test_compression_options_lock_set_compression_level)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.set_compression_level(Z_BEST_SPEED));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O08
FT_TEST(test_compression_options_lock_set_window_bits)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.set_window_bits(15));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O09
FT_TEST(test_compression_options_lock_set_memory_level)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.set_memory_level(4));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O10
FT_TEST(test_compression_options_lock_set_strategy)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.set_strategy(Z_HUFFMAN_ONLY));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O11
FT_TEST(test_compression_options_lock_get_input_buffer_size)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.get_input_buffer_size());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(result.value == 0U);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O12
FT_TEST(test_compression_options_lock_get_output_buffer_size)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.get_output_buffer_size());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(result.value == 0U);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O13
FT_TEST(test_compression_options_lock_get_progress_callback)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.get_progress_callback());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(result.value == ft_nullptr);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O14
FT_TEST(test_compression_options_lock_get_cancel_callback)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.get_cancel_callback());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(result.value == ft_nullptr);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O15
FT_TEST(test_compression_options_lock_get_callback_user_data)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.get_callback_user_data());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(result.value == ft_nullptr);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O16
FT_TEST(test_compression_options_lock_get_compression_level)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.get_compression_level());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(result.value == Z_BEST_COMPRESSION);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O17
FT_TEST(test_compression_options_lock_get_window_bits)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.get_window_bits());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(result.value == 0);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O18
FT_TEST(test_compression_options_lock_get_memory_level)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.get_memory_level());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(result.value == 0);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O19
FT_TEST(test_compression_options_lock_get_strategy)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.get_strategy());
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(result.value == Z_DEFAULT_STRATEGY);
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CSO-O20
FT_TEST(test_compression_options_lock_snapshot)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    int32_t other = 3;
    const options_snapshot initial{1U, 2U, cancel, progress, &other, 2, 9, 3, Z_HUFFMAN_ONLY};
    options_snapshot sentinel = initial;
    const auto result = fixture.reject([&](t_compress_stream_options &owner)
    {
        return (owner.snapshot(&sentinel));
    });
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(equal_snapshot(initial, sentinel));
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CMP-OM01
FT_TEST(test_compression_options_reset_all)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.owner.reset());
    const options_snapshot defaults{0U, 0U, ft_nullptr, ft_nullptr, ft_nullptr,
        Z_BEST_COMPRESSION, 0, 0, Z_DEFAULT_STRATEGY};
    options_snapshot actual{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.owner.snapshot(&actual));
    FT_ASSERT(equal_snapshot(defaults, actual));
    return (1);
}

// CMP-OM02
FT_TEST(test_compression_options_callbacks_progress)
{
    t_compress_stream_options owner;
    int32_t context = 78;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_progress_callback(progress, &context));
    const auto data = owner.get_callback_user_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, data.key);
    FT_ASSERT_EQ(&context, data.value);
    const auto progress_result = owner.get_progress_callback();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, progress_result.key);
    FT_ASSERT(progress_result.value == progress);
    return (1);
}

// CMP-OM03
FT_TEST(test_compression_options_callbacks_cancel)
{
    t_compress_stream_options owner;
    int32_t context = 78;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_cancel_callback(cancel, &context));
    const auto data = owner.get_callback_user_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, data.key);
    FT_ASSERT_EQ(&context, data.value);
    const auto cancel_result = owner.get_cancel_callback();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cancel_result.key);
    FT_ASSERT(cancel_result.value == cancel);
    return (1);
}

// CMP-OM04
FT_TEST(test_compression_options_callbacks_both)
{
    t_compress_stream_options owner;
    int32_t context = 78;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_callbacks(progress, cancel, &context));
    const auto data = owner.get_callback_user_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, data.key);
    FT_ASSERT_EQ(&context, data.value);
    const auto progress_result = owner.get_progress_callback();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, progress_result.key);
    FT_ASSERT(progress_result.value == progress);
    const auto cancel_result = owner.get_cancel_callback();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cancel_result.key);
    FT_ASSERT(cancel_result.value == cancel);
    return (1);
}

// CMP-OM05
FT_TEST(test_compression_options_callbacks_context)
{
    t_compress_stream_options owner;
    int32_t context = 78;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_callbacks(ft_nullptr, ft_nullptr, &context));
    const auto data = owner.get_callback_user_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, data.key);
    FT_ASSERT_EQ(&context, data.value);
    return (1);
}

// CMP-OM22
FT_TEST(test_compression_options_null_snapshot)
{
    access_fixture fixture;
    FT_ASSERT(fixture.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, fixture.owner.snapshot(ft_nullptr));
    FT_ASSERT(fixture.unchanged());
    return (1);
}

// CMP-OM27
FT_TEST(test_compression_options_null_speed)
{
    ft_compress_stream_apply_speed_preset(ft_nullptr);
    return (1);
}

// CMP-OM28
FT_TEST(test_compression_options_null_ratio)
{
    ft_compress_stream_apply_ratio_preset(ft_nullptr);
    return (1);
}
