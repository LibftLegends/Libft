#include "../test_internal.hpp"
#include "../../Modules/CPP_class/class_data_buffer.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_cma_failure_injection.hpp"
#include <cstring>
#include <new>

struct data_buffer_failing_value
{
    int32_t *attempts;
};

static std::ostream &operator<<(std::ostream &, const data_buffer_failing_value &value)
{
    ++*value.attempts;
    throw std::bad_alloc();
}

FT_TEST(test_data_buffer_serialization_allocation_exception_keeps_records)
{
    DataBuffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (buffer << 16).get_error());
    const ft_size_t before = buffer.size();
    int32_t attempts = 0;
    const int32_t status = (buffer << data_buffer_failing_value{&attempts}).get_error();
    const ft_size_t after = buffer.size();
    const int32_t retry_status = (buffer << 29).get_error();
    int32_t first = -1;
    int32_t second = -1;
    const int32_t read_status = (buffer >> first >> second).get_error();
    const int32_t cleanup = buffer.destroy();

    FT_ASSERT_EQ(1, attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(16, first);
    FT_ASSERT_EQ(29, second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    return (1);
}

FT_TEST(test_data_buffer_read_allocation_failure_keeps_cursor_and_output)
{
    DataBuffer buffer;
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (buffer << 123).get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t arm_status = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_ALLOCATE);
    const ft_size_t prior_attempts = controller.allocation_attempts;
    int32_t output = -1;
    const int32_t status = (buffer >> output).get_error();
    const ft_size_t attempts = controller.allocation_attempts - prior_attempts;
    const ft_size_t rejected_position = buffer.tell();
    const int32_t rejected_output = output;
    const int32_t retry_status = (buffer >> output).get_error();
    const int32_t end_status = test_cma_failure_controller_end(controller);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, arm_status);
    FT_ASSERT_EQ(1U, attempts);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, rejected_position);
    FT_ASSERT_EQ(-1, rejected_output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_status);
    FT_ASSERT_EQ(123, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
    return (1);
}

FT_TEST(test_data_buffer_rejects_out_of_range_integer_without_consuming_record)
{
    DataBuffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (buffer << "2147483648").get_error());
    int32_t output = -1;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, (buffer >> output).get_error());
    FT_ASSERT_EQ(-1, output);
    FT_ASSERT_EQ(0U, buffer.tell());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (buffer >> text).get_error());
    FT_ASSERT(text == "2147483648");
    return (1);
}

FT_TEST(test_data_buffer_destroy_releases_heap_storage_before_returning)
{
    char payload[1024];
    std::memset(payload, 'a', sizeof(payload) - 1U);
    payload[sizeof(payload) - 1U] = '\0';
    DataBuffer buffer;
    test_cma_failure_controller controller = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t initialize_status = buffer.initialize();
    int32_t write_status = FT_ERR_INVALID_STATE;
    if (initialize_status == FT_ERR_SUCCESS)
        write_status = (buffer << payload).get_error();
    const ft_size_t live_before = controller.allocation_slots;
    const int32_t destroy_status = buffer.destroy();
    const ft_size_t live_after = controller.allocation_slots;
    if (live_after != 0U)
        (void)buffer._buffer.destroy();
    const int32_t end_status = test_cma_failure_controller_end(controller);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, write_status);
    FT_ASSERT(live_before > 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_status);
    FT_ASSERT_EQ(0U, live_after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, end_status);
    return (1);
}
