#include "test_json_stream_fixture.hpp"

// JSW-01
FT_TEST(test_json_stream_completed_reset)
{
    stream_case f;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_OBJECT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_KEY, "a"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_NULL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_OBJECT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_finish(&f.writer));
    FT_ASSERT(f.output == "{\"a\":[null]}");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_reset(&f.writer));
    f.output.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_NULL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_finish(&f.writer));
    FT_ASSERT(f.output == "null");
    return (1);
}

// JSW-02a
FT_TEST(test_json_stream_destroy_empty_writer)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    json_stream_writer_destroy(&f.writer);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!f.writer.context_stack && !f.writer.write_callback && !f.writer.user_data);
    FT_ASSERT_EQ(0U, f.control.allocation_attempts);
    return (1);
}

// JSW-02b
FT_TEST(test_json_stream_double_destroy_writer)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_finish(&f.writer));
    FT_ASSERT(f.writer.context_stack);
    json_stream_writer_destroy(&f.writer);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!f.writer.context_stack && !f.writer.write_callback && !f.writer.user_data);
    json_stream_writer_destroy(&f.writer);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!f.writer.context_stack && !f.writer.write_callback && !f.writer.user_data);
    return (1);
}

// JSW-02c
FT_TEST(test_json_stream_reuse_destroyed_writer)
{
    stream_case f;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    json_stream_writer_destroy(&f.writer);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_NULL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_finish(&f.writer));
    FT_ASSERT(f.output == "null");
    return (1);
}

// JSW-04
FT_TEST(test_json_stream_stall_after_prefix)
{
    stream_case f;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    f.budget = 3U;
    FT_ASSERT(f.send(JSON_STREAM_EVENT_STRING, "abcdef") != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_IO, f.writer.error_code);
    FT_ASSERT(f.output == "\"ab");
    const auto calls = f.writes;
    FT_ASSERT(f.send(JSON_STREAM_EVENT_NULL) != FT_ERR_SUCCESS);
    FT_ASSERT(json_stream_writer_finish(&f.writer) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(calls, f.writes);
    f.budget = 100U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_reset(&f.writer));
    f.output.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_NULL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_finish(&f.writer));
    FT_ASSERT(f.output == "null");
    return (1);
}

// JSW-06
FT_TEST(test_json_stream_escape_roundtrip)
{
    stream_case f;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    const std::string text = std::string("\0", 1) + "\b\f\n\r\t\"/\\\xc3\xa9";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_STRING, text));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_finish(&f.writer));
    FT_ASSERT(f.output == "\"\\u0000\\b\\f\\n\\r\\t\\\"/\\\\\xc3\xa9\"");
    f.input = f.output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.traverse());
    FT_ASSERT_EQ(1U, f.scalars);
    FT_ASSERT(f.decoded == text);
    return (1);
}

// JSW-07
FT_TEST(test_json_stream_deny_first_context)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT(f.send(JSON_STREAM_EVENT_BEGIN_ARRAY) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.writer.error_code);
    FT_ASSERT_EQ(4U * sizeof(json_stream_writer_context), f.control.denied_size);
    FT_ASSERT_EQ(0U, f.writer.context_size);
    FT_ASSERT(f.output == "[");
    json_stream_writer_destroy(&f.writer);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!f.writer.context_stack && !f.writer.write_callback && !f.writer.user_data);
    return (1);
}

// JSW-08
FT_TEST(test_json_stream_deny_fifth_context)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_ARRAY));
    auto *stack = f.writer.context_stack;
    FT_ASSERT_EQ(4U, f.writer.context_capacity);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_REALLOCATE, 1U));
    FT_ASSERT(f.send(JSON_STREAM_EVENT_BEGIN_ARRAY) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.writer.error_code);
    FT_ASSERT_EQ(8U * sizeof(json_stream_writer_context), f.control.denied_size);
    FT_ASSERT_EQ(4U, f.writer.context_size);
    FT_ASSERT(f.writer.context_stack == stack);
    FT_ASSERT_EQ(1U, f.control.allocation_slots);
    FT_ASSERT(f.send(JSON_STREAM_EVENT_NULL) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_reset(&f.writer));
    f.output.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_finish(&f.writer));
    FT_ASSERT(f.output == "[]");
    json_stream_writer_destroy(&f.writer);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!f.writer.context_stack && !f.writer.write_callback && !f.writer.user_data);
    return (1);
}

// JSW-09
FT_TEST(test_json_stream_nested_reuse)
{
    stream_case f;
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_init(&f.writer, stream_case::write, &f));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_ARRAY));
    auto *stack = f.writer.context_stack;
    const auto capacity = f.writer.context_capacity;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_REALLOCATE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_BEGIN_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_NULL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_ARRAY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.send(JSON_STREAM_EVENT_END_DOCUMENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_stream_writer_finish(&f.writer));
    FT_ASSERT(f.output == "[[null]]");
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.control.reallocation_attempts);
    FT_ASSERT(f.writer.context_stack == stack);
    FT_ASSERT_EQ(capacity, f.writer.context_capacity);
    json_stream_writer_destroy(&f.writer);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!f.writer.context_stack && !f.writer.write_callback && !f.writer.user_data);
    return (1);
}
