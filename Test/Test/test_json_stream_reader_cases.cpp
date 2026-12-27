#include "test_json_stream_fixture.hpp"

// JSR-01
FT_TEST(test_json_stream_replace_callback)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    stream_case other;
    auto *original = f.reader.buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.traverse());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_reader_init_callback(&f.reader, stream_case::replacement, &other, 127U));
    FT_ASSERT(f.reader.buffer && f.reader.buffer != original);
    FT_ASSERT_EQ(127U, f.reader.buffer_capacity);
    FT_ASSERT(f.reader.read_callback == stream_case::replacement);
    FT_ASSERT(f.reader.user_data == &other);
    FT_ASSERT(!f.reader.buffer_index && !f.reader.buffer_size && !f.reader.end_of_stream);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.reader.error_code);
    FT_ASSERT_EQ(0U, other.events);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.traverse());
    FT_ASSERT(other.reads > 0U);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSR-02
FT_TEST(test_json_stream_deny_replacement)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    stream_case other;
    auto *original = f.reader.buffer;
    f.reader.buffer[0] = ' ';
    f.reader.buffer[1] = '{';
    f.reader.buffer_size = 2U;
    f.reader.buffer_index = 1U;
    f.offset = 1U;
    const auto target = f.control.allocation_attempts + 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        f.control, TEST_CMA_FAILURE_ALLOCATE, target));
    const auto result = json_stream_reader_init_callback(&f.reader, stream_case::replacement, &other, 127U);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, result);
    FT_ASSERT_EQ(127U, f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.reader.error_code);
    FT_ASSERT(f.reader.buffer == original && f.reader.buffer_capacity == 17U);
    FT_ASSERT(f.reader.user_data == &f && f.reader.read_callback == stream_case::read);
    FT_ASSERT_EQ(1U, f.reader.buffer_index);
    FT_ASSERT_EQ(2U, f.reader.buffer_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.traverse());
    FT_ASSERT_EQ(1U, f.ends);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSR-03a
FT_TEST(test_json_stream_double_destroy_reader)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!f.reader.buffer && !f.reader._mutex && !f.reader.user_data && !f.reader.read_callback);
    FT_ASSERT(!f.reader.buffer_size && !f.reader.buffer_index && !f.reader.buffer_capacity);
    return (1);
}

// JSR-03b
FT_TEST(test_json_stream_reinitialize_reader)
{
    stream_case f;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    auto *groups = json_stream_reader_parse(&f.reader);
    FT_ASSERT(groups != ft_nullptr);
    const ft_bool intact = groups->items && groups->items->next
        && std::strcmp(groups->items->key, "a") == 0
        && std::strcmp(groups->items->next->key, "b") == 0;
    json_free_groups(groups);
    FT_ASSERT(intact);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(f.input.size(), f.offset);
    FT_ASSERT(f.input[0] == '{');
    return (1);
}

// JSR-05
FT_TEST(test_json_stream_short_reads)
{
    stream_case f;
    f.input = "[1,2]";
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.traverse());
    FT_ASSERT_EQ(4U, f.reads);
    FT_ASSERT_EQ(1U, f.eof);
    FT_ASSERT_EQ(1U, f.ends);
    FT_ASSERT_EQ(6U, f.events);
    FT_ASSERT_EQ(JSON_STREAM_EVENT_BEGIN_DOCUMENT, f.types[0]);
    FT_ASSERT_EQ(JSON_STREAM_EVENT_BEGIN_ARRAY, f.types[1]);
    FT_ASSERT_EQ(JSON_STREAM_EVENT_NUMBER, f.types[2]);
    FT_ASSERT_EQ(JSON_STREAM_EVENT_NUMBER, f.types[3]);
    FT_ASSERT_EQ(JSON_STREAM_EVENT_END_ARRAY, f.types[4]);
    FT_ASSERT_EQ(JSON_STREAM_EVENT_END_DOCUMENT, f.types[5]);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSR-06
FT_TEST(test_json_stream_read_error)
{
    stream_case f;
    f.input = "[1,2,3]";
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    f.fail_read = 2U;
    FT_ASSERT(f.traverse() != FT_ERR_SUCCESS);
    FT_ASSERT(!f.ends);
    FT_ASSERT_EQ(FT_ERR_IO, f.reader.error_code);
    FT_ASSERT_EQ(2U, f.reads);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSR-07
FT_TEST(test_json_stream_event_error)
{
    stream_case f;
    f.input = "[1,2,3]";
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    f.fail_scalar = 2U;
    FT_ASSERT(f.traverse() != FT_ERR_SUCCESS);
    FT_ASSERT(!f.ends);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, f.reader.error_code);
    FT_ASSERT_EQ(2U, f.scalars);
    FT_ASSERT_EQ(4U, f.events);
    FT_ASSERT(f.decoded == "2");
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSR-08
FT_TEST(test_json_stream_deny_string_scratch)
{
    stream_case f;
    f.input = "\"" + std::string(48U, 'a') + "\"";
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_REALLOCATE, 1U));
    FT_ASSERT(f.traverse() != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.reader.error_code);
    FT_ASSERT_EQ(1U, f.control.reallocation_attempts);
    FT_ASSERT_EQ(64U, f.control.denied_size);
    FT_ASSERT(!f.scalars && !f.ends && f.reads > 1U);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSR-10
FT_TEST(test_json_stream_deny_number_scratch)
{
    stream_case f;
    f.input.assign(48U, '7');
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_REALLOCATE, 1U));
    FT_ASSERT(f.traverse() != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.reader.error_code);
    FT_ASSERT_EQ(1U, f.control.reallocation_attempts);
    FT_ASSERT_EQ(64U, f.control.denied_size);
    FT_ASSERT(!f.scalars && !f.ends && f.reads > 1U);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSR-09
FT_TEST(test_json_stream_deny_second_item)
{
    stream_case f;
    f.input = "{\"g\":{\"a\":\"one\",\"b\":\"two\"}}";
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    const auto live = f.control.allocation_slots;
    // Group key, first key/value, first item and mutex, second key/value, second item.
    const auto target = f.control.allocation_attempts + 8U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        f.control, TEST_CMA_FAILURE_ALLOCATE, target));
    auto *groups = json_stream_reader_parse(&f.reader);
    if (groups)
        json_free_groups(groups);
    FT_ASSERT(!groups);
    FT_ASSERT_EQ(target, f.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(json_item), f.control.denied_size);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSR-11
FT_TEST(test_json_stream_file_eof_ownership)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.open_file());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_reader_init_file(&f.reader, f.file, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.traverse());
    FT_ASSERT(f.ends == 1U && std::feof(f.file));
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0, std::fseek(f.file, 0, SEEK_SET));
    FT_ASSERT_EQ(123, std::fgetc(f.file));
    return (1);
}

// JSI-01
FT_TEST(test_json_stream_deny_buffer_direct)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 2U));
    const auto result = json_stream_reader_init_callback(&f.reader, stream_case::read, &f, 313U);
    FT_ASSERT(result != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(313U, f.control.denied_size);
    FT_ASSERT(!f.events && !f.reads);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.reader.error_code);
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSI-02
FT_TEST(test_json_stream_deny_buffer_callback_tree)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 2U));
    const auto result = json_read_from_stream(stream_case::read, &f, 313U);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(313U, f.control.denied_size);
    FT_ASSERT(!f.events && !f.reads);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSI-03
FT_TEST(test_json_stream_deny_buffer_file_tree)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.open_file());
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 2U));
    const auto result = json_read_from_file_stream(f.file, 313U);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(313U, f.control.denied_size);
    FT_ASSERT(!f.events && !f.reads);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT_EQ(0, std::fseek(f.file, 0, SEEK_SET));
    FT_ASSERT_EQ(123, std::fgetc(f.file));
    return (1);
}

// JSI-04
FT_TEST(test_json_stream_deny_buffer_callback_events)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 2U));
    const auto result = json_stream_read_from_stream_events(stream_case::read, &f, 313U, stream_case::capture, &f);
    FT_ASSERT(result != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(313U, f.control.denied_size);
    FT_ASSERT(!f.events && !f.reads);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSI-05
FT_TEST(test_json_stream_deny_buffer_file_events)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.open_file());
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 2U));
    const auto result = json_stream_read_from_file_events(f.file, 313U, stream_case::capture, &f);
    FT_ASSERT(result != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(313U, f.control.denied_size);
    FT_ASSERT(!f.events && !f.reads);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT_EQ(0, std::fseek(f.file, 0, SEEK_SET));
    FT_ASSERT_EQ(123, std::fgetc(f.file));
    return (1);
}

// JSI-06
FT_TEST(test_json_stream_native_mutex_retry)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = f.start();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed && result != FT_ERR_SUCCESS);
    FT_ASSERT(!f.reader._mutex && !f.reader.buffer);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.traverse());
    json_stream_reader_destroy(&f.reader);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JSI-07
FT_TEST(test_json_stream_lock_retry_events)
{
    stream_case f;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = f.traverse();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT(result != FT_ERR_SUCCESS);
    FT_ASSERT(!f.reads && !f.events);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.traverse());
    FT_ASSERT(f.ends == 1U);
    return (1);
}

// JSI-08
FT_TEST(test_json_stream_lock_retry_tree)
{
    stream_case f;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = json_stream_reader_parse(&f.reader);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT(!result);
    FT_ASSERT(!f.reads && !f.events);
    auto *groups = json_stream_reader_parse(&f.reader);
    FT_ASSERT(groups != ft_nullptr);
    const ft_bool intact = groups->items && groups->items->next
        && std::strcmp(groups->items->key, "a") == 0
        && std::strcmp(groups->items->next->key, "b") == 0;
    json_free_groups(groups);
    FT_ASSERT(intact);
    return (1);
}
