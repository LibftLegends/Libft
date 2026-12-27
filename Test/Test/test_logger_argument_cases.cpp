#include "test_lifecycle_guard_fixture.hpp"
#include "test_isolated_case.hpp"
#include "../../Modules/Logger/logger_internal.hpp"
#include <atomic>
#include <cstdlib>

namespace
{
std::atomic<int32_t> sink_entries{};

int32_t count_entry(const char *, void *)
{
    ++sink_entries;
    return (FT_ERR_SUCCESS);
}
}

// A late abort in delivery may hold the global registry lock. Each probe
// has a private runtime and exits without calling logger cleanup.
int32_t logger_argument_child(int32_t id)
{
    if (id < 23 || id > 36)
        return (2);
    ft_string invalid;
    if (id % 2 == 0 && !test_guard_destroy(invalid))
        return (3);
    ft_log_close();
    ft_log_set_level(LOG_LEVEL_INFO);
    ft_log_enable_async(FT_FALSE);
    const int32_t operation = (id + 1) / 2;
    if (operation != 14 && operation != 16
        && ft_log_add_sink(count_entry, ft_nullptr) != FT_ERR_SUCCESS)
        return (4);
    ft_bool has_sinks = FT_FALSE;
    const auto aborted = test_guard_abort([&]()
    {
        if (operation == 12)
            (void)logger_write_text(LOG_LEVEL_INFO, invalid);
        if (operation == 13)
            (void)logger_write_prepared(LOG_LEVEL_INFO, invalid, FT_FALSE);
        if (operation == 14)
            (void)logger_deliver_sync(LOG_LEVEL_INFO, invalid, FT_FALSE);
        if (operation == 15)
            (void)logger_deliver_to_sinks(invalid, FT_TRUE, has_sinks, FT_FALSE);
        if (operation == 16)
            ft_log_process_message(invalid);
        if (operation == 17)
            (void)logger_enqueue_text(LOG_LEVEL_INFO, invalid, FT_FALSE);
        if (operation == 18)
            (void)logger_enqueue_prepared(LOG_LEVEL_INFO, invalid, FT_FALSE, FT_FALSE);
        return ;
    });
    if (aborted != 1 || sink_entries.load() || has_sinks)
        std::_Exit(5);
    std::_Exit(0);
}

// LOG-ARG-01U
FT_TEST(test_logger_argument_quoted_fresh)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_append_quoted_value(invalid, "plain", FT_TRUE);
        return ;
    }));
    return (1);
}

// LOG-ARG-01D
FT_TEST(test_logger_argument_quoted_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_append_quoted_value(invalid, "plain", FT_TRUE);
        return ;
    }));
    return (1);
}

// LOG-ARG-02U
FT_TEST(test_logger_argument_standard_message_fresh)
{
    ft_string invalid;
    ft_string valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("probe"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_build_standard_message(LOG_LEVEL_INFO, invalid, valid, output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp(output.c_str(), "old"));
    return (1);
}

// LOG-ARG-02D
FT_TEST(test_logger_argument_standard_message_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("probe"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_build_standard_message(LOG_LEVEL_INFO, invalid, valid, output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp(output.c_str(), "old"));
    return (1);
}

// LOG-ARG-03U
FT_TEST(test_logger_argument_standard_context_fresh)
{
    ft_string invalid;
    ft_string valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("probe"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_build_standard_message(LOG_LEVEL_INFO, valid, invalid, output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp(output.c_str(), "old"));
    return (1);
}

// LOG-ARG-03D
FT_TEST(test_logger_argument_standard_context_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("probe"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_build_standard_message(LOG_LEVEL_INFO, valid, invalid, output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp(output.c_str(), "old"));
    return (1);
}

// LOG-ARG-04U
FT_TEST(test_logger_argument_standard_output_fresh)
{
    ft_string invalid;
    ft_string valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("probe"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_build_standard_message(LOG_LEVEL_INFO, valid, valid, invalid);
        return ;
    }));
    return (1);
}

// LOG-ARG-04D
FT_TEST(test_logger_argument_standard_output_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("probe"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_build_standard_message(LOG_LEVEL_INFO, valid, valid, invalid);
        return ;
    }));
    return (1);
}

// LOG-ARG-05U
FT_TEST(test_logger_argument_json_field_fresh)
{
    ft_string invalid;
    ft_bool first = FT_TRUE;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_append_json_field(invalid, "key", "value", first, ft_nullptr);
        return ;
    }));
    FT_ASSERT(first);
    return (1);
}

// LOG-ARG-05D
FT_TEST(test_logger_argument_json_field_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_bool first = FT_TRUE;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_append_json_field(invalid, "key", "value", first, ft_nullptr);
        return ;
    }));
    FT_ASSERT(first);
    return (1);
}

// LOG-ARG-06U
FT_TEST(test_logger_argument_flat_output_fresh)
{
    ft_string invalid;
    logger_context_clear();
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_context_format_flat(invalid);
        return ;
    }));
    return (1);
}

// LOG-ARG-06D
FT_TEST(test_logger_argument_flat_output_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    logger_context_clear();
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_context_format_flat(invalid);
        return ;
    }));
    return (1);
}

// LOG-ARG-07U
FT_TEST(test_logger_argument_json_output_fresh)
{
    ft_string invalid;
    ft_bool first = FT_TRUE;
    logger_context_clear();
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_context_append_json(invalid, first);
        return ;
    }));
    FT_ASSERT(first);
    return (1);
}

// LOG-ARG-07D
FT_TEST(test_logger_argument_json_output_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_bool first = FT_TRUE;
    logger_context_clear();
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_context_append_json(invalid, first);
        return ;
    }));
    FT_ASSERT(first);
    return (1);
}

// LOG-ARG-08U
FT_TEST(test_logger_argument_redact_source_fresh)
{
    ft_string invalid;
    ft_string output;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_prepare_redacted_context(invalid, output);
        return ;
    }));
    FT_ASSERT(!output.is_initialised());
    return (1);
}

// LOG-ARG-08D
FT_TEST(test_logger_argument_redact_source_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string output;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_prepare_redacted_context(invalid, output);
        return ;
    }));
    FT_ASSERT(!output.is_initialised());
    return (1);
}

// LOG-ARG-09U
FT_TEST(test_logger_argument_redact_text_fresh)
{
    ft_string invalid;
    ft_vector<s_redaction_rule> rules;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rules.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_apply_redactions(invalid, rules);
        return ;
    }));
    return (1);
}

// LOG-ARG-09D
FT_TEST(test_logger_argument_redact_text_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_vector<s_redaction_rule> rules;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rules.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_apply_redactions(invalid, rules);
        return ;
    }));
    return (1);
}

// LOG-ARG-10U
FT_TEST(test_logger_argument_rules_fresh)
{
    ft_vector<s_redaction_rule> invalid;
    ft_string valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("probe"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_apply_redactions(valid, invalid);
        return ;
    }));
    return (1);
}

// LOG-ARG-10D
FT_TEST(test_logger_argument_rules_destroyed)
{
    ft_vector<s_redaction_rule> invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("probe"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_apply_redactions(valid, invalid);
        return ;
    }));
    return (1);
}

// LOG-ARG-11U
FT_TEST(test_logger_argument_prepare_source_fresh)
{
    ft_string invalid;
    ft_string output;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_prepare_message(LOG_LEVEL_INFO, invalid, output);
        return ;
    }));
    FT_ASSERT(!output.is_initialised());
    return (1);
}

// LOG-ARG-11D
FT_TEST(test_logger_argument_prepare_source_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string output;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)logger_prepare_message(LOG_LEVEL_INFO, invalid, output);
        return ;
    }));
    FT_ASSERT(!output.is_initialised());
    return (1);
}

// LOG-ARG-12U
FT_TEST(test_logger_argument_write_text_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(23, isolated_logger));
    return (1);
}

// LOG-ARG-12D
FT_TEST(test_logger_argument_write_text_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(24, isolated_logger));
    return (1);
}

// LOG-ARG-13U
FT_TEST(test_logger_argument_prepared_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(25, isolated_logger));
    return (1);
}

// LOG-ARG-13D
FT_TEST(test_logger_argument_prepared_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(26, isolated_logger));
    return (1);
}

// LOG-ARG-14U
FT_TEST(test_logger_argument_sync_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(27, isolated_logger));
    return (1);
}

// LOG-ARG-14D
FT_TEST(test_logger_argument_sync_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(28, isolated_logger));
    return (1);
}

// LOG-ARG-15U
FT_TEST(test_logger_argument_sinks_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(29, isolated_logger));
    return (1);
}

// LOG-ARG-15D
FT_TEST(test_logger_argument_sinks_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(30, isolated_logger));
    return (1);
}

// LOG-ARG-16U
FT_TEST(test_logger_argument_process_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(31, isolated_logger));
    return (1);
}

// LOG-ARG-16D
FT_TEST(test_logger_argument_process_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(32, isolated_logger));
    return (1);
}

// LOG-ARG-17U
FT_TEST(test_logger_argument_enqueue_text_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(33, isolated_logger));
    return (1);
}

// LOG-ARG-17D
FT_TEST(test_logger_argument_enqueue_text_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(34, isolated_logger));
    return (1);
}

// LOG-ARG-18U
FT_TEST(test_logger_argument_enqueue_prepared_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(35, isolated_logger));
    return (1);
}

// LOG-ARG-18D
FT_TEST(test_logger_argument_enqueue_prepared_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(36, isolated_logger));
    return (1);
}
