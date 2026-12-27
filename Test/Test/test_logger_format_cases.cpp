#include "test_logger_format_fixture.hpp"
#include <unistd.h>

// LOG-FMT-01
FT_TEST(test_logger_format_null_format)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    f.owner.info(ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.owner.get_error());
    FT_ASSERT_EQ(0, f.capture.calls);
    FT_ASSERT(f.records(0U));
    return (1);
}

// LOG-FMT-02
FT_TEST(test_logger_format_filtered)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    f.owner.debug("filtered %s", "text");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    FT_ASSERT_EQ(0U, tracker.control.allocation_attempts);
    FT_ASSERT_EQ(0U, tracker.control.reallocation_attempts);
    FT_ASSERT_EQ(0, f.capture.calls);
    FT_ASSERT(f.records(0U));
    return (1);
}

// LOG-FMT-03
FT_TEST(test_logger_format_limit_1023)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    const std::string payload(1023U, 'x');
    f.owner.info("%s", payload.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    FT_ASSERT(f.framed(std::string(1023U, 'x')));
    FT_ASSERT(f.records(1U));
    return (1);
}

// LOG-FMT-04
FT_TEST(test_logger_format_limit_1024)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    const std::string payload(1024U, 'x');
    f.owner.info("%s", payload.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    FT_ASSERT(f.framed(std::string(1023U, 'x')));
    FT_ASSERT(f.records(1U));
    return (1);
}

// LOG-FMT-05
FT_TEST(test_logger_format_text_allocation)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny());
    f.owner.info("payload");
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.owner.get_error());
    FT_ASSERT_EQ(1U, tracker.control.allocation_attempts);
    FT_ASSERT_EQ(15U, tracker.control.denied_size);
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(0, f.capture.calls);
    FT_ASSERT(f.records(0U));
    return (1);
}

// LOG-FMT-13
FT_TEST(test_logger_format_payload_allocation)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny());
    f.owner.structured_info("payload", &f.field, 1U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.owner.get_error());
    FT_ASSERT_EQ(1U, tracker.control.allocation_attempts);
    FT_ASSERT_EQ(17U, tracker.control.denied_size);
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(0, f.capture.calls);
    FT_ASSERT(f.records(0U));
    return (1);
}

// LOG-FMT-06
FT_TEST(test_logger_format_stdout)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start(FT_FALSE));
    f.intercept();
    f.owner.info("standalone");
    f.restore();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    FT_ASSERT(f.framed("standalone"));
    FT_ASSERT(f.records(1U));
    sink_record entry{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(0U, &entry));
    FT_ASSERT_EQ(0, ft_strcmp(f.capture.bytes, entry.message));
    return (1);
}

// LOG-FMT-07
FT_TEST(test_logger_format_stdout_failure)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start(FT_FALSE));
    f.capture.fail = FT_TRUE;
    f.owner.set_error(FT_ERR_INVALID_ARGUMENT);
    f.intercept();
    f.owner.info("standalone");
    f.restore();
    FT_ASSERT_EQ(FT_ERR_IO, f.owner.get_error());
    FT_ASSERT(f.framed("standalone"));
    FT_ASSERT(f.records(1U));
    sink_record entry{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(0U, &entry));
    FT_ASSERT_EQ(0, ft_strcmp(f.capture.bytes, entry.message));
    return (1);
}

// LOG-FMT-08
FT_TEST(test_logger_format_missing_message)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    f.owner.structured_info(ft_nullptr, &f.field, 1U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.owner.get_error());
    FT_ASSERT_EQ(0, f.capture.calls);
    FT_ASSERT(f.records(0U));
    return (1);
}

// LOG-FMT-09
FT_TEST(test_logger_format_missing_fields)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    f.owner.structured_info("probe", ft_nullptr, 1U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.owner.get_error());
    FT_ASSERT_EQ(0, f.capture.calls);
    FT_ASSERT(f.records(0U));
    return (1);
}

// LOG-FMT-10
FT_TEST(test_logger_format_missing_key)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    f.field.key = ft_nullptr;
    f.owner.structured_info("probe", &f.field, 1U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.owner.get_error());
    FT_ASSERT_EQ(0, f.capture.calls);
    FT_ASSERT(f.records(0U));
    return (1);
}

// LOG-FMT-11
FT_TEST(test_logger_format_json_null)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start(FT_FALSE));
    f.field.value = ft_nullptr;
    char path[256]{};
    const int32_t fd = test_create_temp_file_from_template(path, sizeof(path), ft_nullptr);
    FT_ASSERT(fd >= 0);
    f.capture.descriptor = fd;
    const auto added = f.owner.add_sink(ft_json_sink, &f.capture.descriptor);
    if (added != FT_ERR_SUCCESS)
    {
        (void)close(fd);
        (void)unlink(path);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, added);
    f.intercept();
    f.owner.structured_info("probe", &f.field, 1U);
    f.restore();
    (void)close(fd);
    (void)unlink(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    FT_ASSERT_EQ(1, f.capture.calls);
    FT_ASSERT(std::strstr(f.capture.bytes, "\"label\":null"));
    return (1);
}

// LOG-FMT-12
FT_TEST(test_logger_format_field_lock)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, log_field_prepare_thread_safety(&f.field));
    const auto prior = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = f.field.mutex;
    f.owner.structured_info("probe", &f.field, 1U);
    const ft_bool consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, f.owner.get_error());
    FT_ASSERT_EQ(0, f.capture.calls);
    FT_ASSERT(f.records(0U));
    f.owner.structured_info("probe", &f.field, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    FT_ASSERT_EQ(1, f.capture.calls);
    FT_ASSERT(f.records(1U));
    return (1);
}

// LOG-FMT-14
FT_TEST(test_logger_format_empty_context_push)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_context_push_field("kept", "value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_context_push(ft_nullptr, 0U));
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT_EQ(0, ft_strcmp(text.c_str(), "kept=value"));
    return (1);
}

// LOG-FMT-15
FT_TEST(test_logger_format_context_overpop)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_context_push_field("kept", "value"));
    ft_log_context_pop(2U);
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT_EQ(0U, text.size());
    return (1);
}

// LOG-FMT-16
FT_TEST(test_logger_format_context_field_rollback)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_context_push_field("kept", "value"));
    s_log_field fields[2];
    fields[0].key = "discard";
    fields[0].value = "first";
    fields[1].key = "failed";
    fields[1].value = "second";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, log_field_prepare_thread_safety(&fields[1]));
    const auto prior = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = fields[1].mutex;
    const auto result = logger_context_push(fields, 2U, ft_nullptr);
    const ft_bool consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = prior;
    log_field_teardown_thread_safety(&fields[1]);
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT_EQ(0, ft_strcmp(text.c_str(), "kept=value"));
    return (1);
}

// LOG-FMT-17
FT_TEST(test_logger_format_flag_context)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    f.field.value = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_context_push(&f.field, 1U));
    f.owner.info("flag");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    FT_ASSERT_EQ(1, f.capture.calls);
    FT_ASSERT(std::strstr(f.capture.bytes, " message=\"flag\" label\n"));
    return (1);
}

// LOG-FMT-18
FT_TEST(test_logger_format_null_pattern)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_redaction_with_replacement("private", "retained"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_log_add_redaction_with_replacement(ft_nullptr, "other"));
    f.owner.info("private candidate");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    FT_ASSERT(f.framed("retained candidate"));
    return (1);
}

// LOG-FMT-19
FT_TEST(test_logger_format_empty_pattern)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_redaction_with_replacement("private", "retained"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_log_add_redaction_with_replacement("", "other"));
    f.owner.info("private candidate");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    FT_ASSERT(f.framed("retained candidate"));
    return (1);
}

// LOG-FMT-20
FT_TEST(test_logger_format_default_mask)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_redaction_with_replacement("private", ft_nullptr));
    f.owner.info("private");
    FT_ASSERT(f.framed("[REDACTED]"));
    return (1);
}

// LOG-FMT-21
FT_TEST(test_logger_format_ordered_masks)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_redaction_with_replacement("private", "retained"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_redaction_with_replacement("retained", "final"));
    f.owner.info("private retained");
    FT_ASSERT(f.framed("final final"));
    return (1);
}

// LOG-FMT-22
FT_TEST(test_logger_format_pattern_denied)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    struct reset_rules
    {
        ~reset_rules()
        {
            ft_log_clear_redactions();
        }
    } cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_redaction_with_replacement("private", "retained"));
    const auto live = tracker.control.allocation_slots;
    const auto attempts = tracker.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny(1U));
    const auto error = ft_log_add_redaction_with_replacement("candidate", "next");
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(attempts + 1U, tracker.control.allocation_attempts);
    FT_ASSERT_EQ(19U, tracker.control.denied_size);
    FT_ASSERT_EQ(live, tracker.control.allocation_slots);
    ft_string text;
    ft_string context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("private candidate"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_prepare_redacted_context(text, context));
    FT_ASSERT_EQ(0, ft_strcmp("retained candidate", text.c_str()));
    return (1);
}

// LOG-FMT-23
FT_TEST(test_logger_format_replacement_denied)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    struct reset_rules
    {
        ~reset_rules()
        {
            ft_log_clear_redactions();
        }
    } cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_redaction_with_replacement("private", "retained"));
    const auto live = tracker.control.allocation_slots;
    const auto attempts = tracker.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny(2U));
    const auto error = ft_log_add_redaction_with_replacement("candidate", "next");
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(attempts + 2U, tracker.control.allocation_attempts);
    FT_ASSERT_EQ(9U, tracker.control.denied_size);
    FT_ASSERT_EQ(live, tracker.control.allocation_slots);
    ft_string text;
    ft_string context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("private candidate"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_prepare_redacted_context(text, context));
    FT_ASSERT_EQ(0, ft_strcmp("retained candidate", text.c_str()));
    return (1);
}

// LOG-FMT-24
FT_TEST(test_logger_format_snapshot_denied)
{
    format_fixture f;
    FT_ASSERT_EQ(1, f.start());
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    struct reset_rules
    {
        ~reset_rules()
        {
            ft_log_clear_redactions();
        }
    } cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_redaction_with_replacement("private", "retained"));
    s_log_redaction_snapshot *snapshot = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_acquire_redaction_snapshot(snapshot));
    ft_size_t index = 0U;
    while (index < tracker.control.allocation_slots
        && tracker.control.allocations[index].memory_pointer != snapshot)
        ++index;
    logger_release_redaction_snapshot(snapshot);
    FT_ASSERT(index < tracker.control.allocation_slots);
    const auto snapshot_size = tracker.control.allocations[index].size;
    const auto live = tracker.control.allocation_slots;
    const auto attempts = tracker.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny(3U));
    const auto error = ft_log_add_redaction_with_replacement("candidate", "next");
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(attempts + 3U, tracker.control.allocation_attempts);
    FT_ASSERT_EQ(snapshot_size, tracker.control.denied_size);
    FT_ASSERT_EQ(live, tracker.control.allocation_slots);
    ft_string text;
    ft_string context;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("private candidate"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_prepare_redacted_context(text, context));
    FT_ASSERT_EQ(0, ft_strcmp("retained candidate", text.c_str()));
    return (1);
}
