#include "../test_internal.hpp"
#include "test_scma_shared.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_scma_initialize_cycle)
{
    scma_test_reset();
    FT_ASSERT_EQ(0, scma_initialize(64));
    FT_ASSERT_EQ(FT_ERR_ALREADY_INITIALISED, scma_initialize(64));
    scma_shutdown();
    FT_ASSERT_EQ(0, scma_is_initialised());
    return (1);
}

FT_TEST(test_scma_allocate_zero_size_rejected)
{
    scma_handle handle;

    scma_test_reset();
    FT_ASSERT_EQ(0, scma_test_initialize(32));
    handle = scma_allocate(0);
    FT_ASSERT_EQ(0, scma_handle_is_valid(handle));
    scma_shutdown();
    return (1);
}

FT_TEST(test_scma_double_free_and_bounds_errors)
{
    scma_handle handle;
    int value;

    scma_test_reset();
    FT_ASSERT_EQ(0, scma_test_initialize(sizeof(int) * 2));
    handle = scma_allocate(sizeof(int) * 2);
    FT_ASSERT_EQ(1, scma_handle_is_valid(handle));
    value = 42;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(handle, 0, &value, sizeof(int)));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, scma_write(handle, sizeof(int) * 2,
                &value, sizeof(int)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_free(handle));
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, scma_free(handle));
    scma_shutdown();
    return (1);
}

FT_TEST(test_scma_handle_invalid_after_shutdown)
{
    scma_handle handle;
    scma_handle replacement;

    scma_test_reset();
    FT_ASSERT_EQ(0, scma_test_initialize(sizeof(int)));
    handle = scma_allocate(sizeof(int));
    FT_ASSERT_EQ(1, scma_handle_is_valid(handle));
    scma_shutdown();
    FT_ASSERT_EQ(0, scma_handle_is_valid(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(sizeof(int)));
    replacement = scma_allocate(sizeof(int));
    const int32_t replacement_valid = scma_handle_is_valid(replacement);
    scma_shutdown();
    FT_ASSERT_EQ(1, replacement_valid);
    FT_ASSERT_EQ(handle.index, replacement.index);
    FT_ASSERT(handle.generation != replacement.generation);
    return (1);
}

FT_TEST(test_scma_free_invalid_handle_reports_error)
{
    scma_handle handle;

    handle.index = 0;
    handle.generation = 0;
    scma_test_reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, scma_free(handle));
    return (1);
}

FT_TEST(test_scma_allocate_requires_runtime_online)
{
    scma_handle handle;

    scma_test_reset();
    handle = scma_allocate(sizeof(int));
    FT_ASSERT_EQ(0, scma_handle_is_valid(handle));
    return (1);
}
