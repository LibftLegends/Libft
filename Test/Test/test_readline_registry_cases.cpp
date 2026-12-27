#include "test_readline_fixture.hpp"
#include "test_isolated_case.hpp"

static intptr_t run_registry_case(int32_t id)
{
    return (run_isolated_case(id, isolated_registry));
}

// RLSF-25
FT_TEST(test_readline_registry_first_lock_setup)
{
    FT_ASSERT_EQ(0, run_registry_case(25));
    return (1);
}

// RLSF-26
FT_TEST(test_readline_registry_bind_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(26));
    return (1);
}

// RLSF-27
FT_TEST(test_readline_registry_unbind_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(27));
    return (1);
}

// RLSF-28
FT_TEST(test_readline_registry_dispatch_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(28));
    return (1);
}

// RLSF-29
FT_TEST(test_readline_registry_provider_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(29));
    return (1);
}

// RLSF-30
FT_TEST(test_readline_registry_candidate_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(30));
    return (1);
}

// RLSF-31
FT_TEST(test_readline_registry_clear_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(31));
    return (1);
}

// RLSF-32
FT_TEST(test_readline_registry_prepare_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(32));
    return (1);
}

// RLSF-33
FT_TEST(test_readline_registry_count_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(33));
    return (1);
}

// RLSF-34
FT_TEST(test_readline_registry_lookup_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(34));
    return (1);
}

// RDL-K09
FT_TEST(test_readline_registry_replace_full)
{
    FT_ASSERT_EQ(0, run_registry_case(9));
    return (1);
}

// RDL-M14
FT_TEST(test_readline_registry_null_binding)
{
    FT_ASSERT_EQ(0, run_registry_case(14));
    return (1);
}

// RDL-M15
FT_TEST(test_readline_registry_new_full)
{
    FT_ASSERT_EQ(0, run_registry_case(15));
    return (1);
}

// RDL-M16
FT_TEST(test_readline_registry_null_handled)
{
    FT_ASSERT_EQ(0, run_registry_case(16));
    return (1);
}

// RDL-M17
FT_TEST(test_readline_registry_callback_error)
{
    FT_ASSERT_EQ(0, run_registry_case(17));
    return (1);
}

// RDL-M18
FT_TEST(test_readline_registry_null_candidate)
{
    FT_ASSERT_EQ(0, run_registry_case(18));
    return (1);
}

// RDL-M19
FT_TEST(test_readline_registry_duplicate_denied)
{
    FT_ASSERT_EQ(0, run_registry_case(19));
    return (1);
}

// RDL-M20
FT_TEST(test_readline_registry_null_count)
{
    FT_ASSERT_EQ(0, run_registry_case(20));
    return (1);
}

// RDL-M21a
FT_TEST(test_readline_registry_negative_index)
{
    FT_ASSERT_EQ(0, run_registry_case(211));
    return (1);
}

// RDL-M21b
FT_TEST(test_readline_registry_past_end)
{
    FT_ASSERT_EQ(0, run_registry_case(212));
    return (1);
}

// RDL-M22a
FT_TEST(test_readline_registry_null_buffer)
{
    FT_ASSERT_EQ(0, run_registry_case(221));
    return (1);
}

// RDL-M22b
FT_TEST(test_readline_registry_null_prefix)
{
    FT_ASSERT_EQ(0, run_registry_case(222));
    return (1);
}

// RDL-M23
FT_TEST(test_readline_registry_failed_provider_rollback)
{
    FT_ASSERT_EQ(0, run_registry_case(23));
    return (1);
}

// RDL-K01
FT_TEST(test_readline_registry_printable_null_state)
{
    input_script script("[C");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_handle_printable_char(ft_nullptr, 'x', "> "));
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    return (1);
}

// RDL-K02
FT_TEST(test_readline_registry_printable_null_prompt)
{
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("abc", 1, 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_handle_printable_char(&edit.state, 'x', ft_nullptr));
    FT_ASSERT_EQ(0, std::strcmp("abc", edit.state.buffer));
    FT_ASSERT_EQ(1, edit.state.position);
    return (1);
}

// RDL-K03
FT_TEST(test_readline_registry_backspace_null_state)
{
    input_script script("[C");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_handle_backspace(ft_nullptr, "> "));
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    return (1);
}

// RDL-K04
FT_TEST(test_readline_registry_backspace_null_prompt)
{
    input_script script("[C");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("abc", 1, 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_handle_backspace(&edit.state, ft_nullptr));
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(0, std::strcmp("abc", edit.state.buffer));
    FT_ASSERT_EQ(1, edit.state.position);
    return (1);
}

// RDL-K05
FT_TEST(test_readline_registry_escape_sequence_null_state)
{
    input_script script("[C");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_handle_escape_sequence(ft_nullptr, "> "));
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    return (1);
}

// RDL-K06
FT_TEST(test_readline_registry_escape_sequence_null_prompt)
{
    input_script script("[C");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("abc", 1, 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_handle_escape_sequence(&edit.state, ft_nullptr));
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(0, std::strcmp("abc", edit.state.buffer));
    FT_ASSERT_EQ(1, edit.state.position);
    return (1);
}

// RDL-K08
FT_TEST(test_readline_registry_insert_missing_buffer)
{
    readline_state_t state;
    state.position = 2;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_insert_text(&state, "x"));
    FT_ASSERT_EQ(2, state.position);
    FT_ASSERT(state.buffer == ft_nullptr);
    FT_ASSERT(state.mutex == ft_nullptr);
    return (1);
}

// RDL-B01a
FT_TEST(test_readline_registry_history_load_unconfigured)
{
    FT_ASSERT_EQ(0, run_registry_case(101));
    return (1);
}

// RDL-B01b
FT_TEST(test_readline_registry_history_save_unconfigured)
{
    FT_ASSERT_EQ(0, run_registry_case(102));
    return (1);
}

// RDL-B01c
FT_TEST(test_readline_registry_history_get_unconfigured)
{
    FT_ASSERT_EQ(0, run_registry_case(103));
    return (1);
}

// RDL-B02
FT_TEST(test_readline_registry_history_first_mutex)
{
    FT_ASSERT_EQ(0, run_registry_case(104));
    return (1);
}

// RDL-B03
FT_TEST(test_readline_registry_history_first_context)
{
    FT_ASSERT_EQ(0, run_registry_case(105));
    return (1);
}

// RDL-B04
FT_TEST(test_readline_registry_history_first_path)
{
    FT_ASSERT_EQ(0, run_registry_case(106));
    return (1);
}

// RDL-B08
FT_TEST(test_readline_registry_history_select_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(108));
    return (1);
}

// RDL-B09
FT_TEST(test_readline_registry_history_get_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(109));
    return (1);
}

// RDL-B10
FT_TEST(test_readline_registry_history_storage_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(110));
    return (1);
}

// RDL-B11
FT_TEST(test_readline_registry_history_enable_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(111));
    return (1);
}

// RDL-B12
FT_TEST(test_readline_registry_history_load_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(112));
    return (1);
}

// RDL-B13
FT_TEST(test_readline_registry_history_save_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(113));
    return (1);
}

// RDL-B14
FT_TEST(test_readline_registry_history_notify_lock)
{
    FT_ASSERT_EQ(0, run_registry_case(114));
    return (1);
}

// RDL-M24
FT_TEST(test_readline_registry_history_name)
{
    FT_ASSERT_EQ(0, run_registry_case(124));
    return (1);
}

// RDL-M25
FT_TEST(test_readline_registry_history_null_name)
{
    FT_ASSERT_EQ(0, run_registry_case(125));
    return (1);
}

// RDL-M26
FT_TEST(test_readline_registry_history_unknown)
{
    FT_ASSERT_EQ(0, run_registry_case(126));
    return (1);
}

// RDL-M27
FT_TEST(test_readline_registry_history_null_location)
{
    FT_ASSERT_EQ(0, run_registry_case(127));
    return (1);
}

// RDL-M28
FT_TEST(test_readline_registry_history_path_allocation)
{
    FT_ASSERT_EQ(0, run_registry_case(128));
    return (1);
}

// RDL-M29
FT_TEST(test_readline_registry_history_null_storage)
{
    FT_ASSERT_EQ(0, run_registry_case(129));
    return (1);
}

// RDL-M30
FT_TEST(test_readline_registry_history_missing_file)
{
    FT_ASSERT_EQ(0, run_registry_case(130));
    return (1);
}

namespace
{
struct provider_marker
{
    const char *candidate;
    const char *buffer;
    int32_t calls = 0;
    int32_t replacements = 0;
    void *seen = ft_nullptr;
    int32_t cursor = -1;
    ft_bool exact = FT_FALSE;
};

int32_t record_arguments(const char *buffer, int32_t cursor, const char *prefix, void *data)
{
    auto &marker = *static_cast<provider_marker *>(data);
    ++marker.calls;
    marker.seen = data;
    marker.cursor = cursor;
    marker.exact = buffer == marker.buffer && std::strcmp(buffer, "say hel tail") == 0
        && std::strcmp(prefix, "hel") == 0;
    return (rl_completion_add_candidate(marker.candidate));
}

int32_t second_provider(const char *buffer, int32_t cursor, const char *prefix, void *data)
{
    auto &marker = *static_cast<provider_marker *>(data);
    ++marker.replacements;
    return (record_arguments(buffer, cursor, prefix, &marker));
}

struct provider_cleanup
{
    ~provider_cleanup()
    {
        (void)rl_set_completion_callback(ft_nullptr, ft_nullptr);
    }
};
}

// RDL-M31
FT_TEST(test_readline_registry_null_query)
{
    int32_t index = 77;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_history_search(ft_nullptr, 0, FT_TRUE, &index));
    FT_ASSERT_EQ(77, index);
    return (1);
}

// RDL-M32
FT_TEST(test_readline_registry_missing_index)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_history_search("query", 0, FT_FALSE, ft_nullptr));
    return (1);
}

// RDL-M33
FT_TEST(test_readline_registry_empty_query)
{
    int32_t index = 77;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_history_search("", 0, FT_TRUE, &index));
    FT_ASSERT_EQ(-1, index);
    return (1);
}

// RDL-M34
FT_TEST(test_readline_registry_full_dynamic_list)
{
    provider_cleanup cleanup;
    rl_completion_reset_dynamic_matches();
    char *original[MAX_SUGGESTIONS]{};
    int32_t index = 0;
    while (index < MAX_SUGGESTIONS)
    {
        char name[32];
        std::snprintf(name, sizeof(name), "entry_%04d", index);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_add_candidate(name));
        original[index] = rl_completion_get_dynamic_match(index);
        FT_ASSERT(original[index] != ft_nullptr);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_completion_add_candidate("overflow"));
    int32_t count = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_get_dynamic_count(&count));
    FT_ASSERT_EQ(MAX_SUGGESTIONS, count);
    index = 0;
    while (index < count)
    {
        char name[32];
        std::snprintf(name, sizeof(name), "entry_%04d", index);
        FT_ASSERT(original[index] == rl_completion_get_dynamic_match(index));
        FT_ASSERT_EQ(0, std::strcmp(name, original[index]));
        ++index;
    }
    rl_completion_reset_dynamic_matches();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_add_candidate("overflow"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_get_dynamic_count(&count));
    FT_ASSERT_EQ(1, count);
    FT_ASSERT_EQ(0, std::strcmp("overflow", rl_completion_get_dynamic_match(0)));
    return (1);
}

// RDL-M35
FT_TEST(test_readline_registry_full_static_list)
{
    isolated_suggestions registry;
    int32_t index = 0;
    while (index < MAX_SUGGESTIONS)
    {
        char name[32];
        std::snprintf(name, sizeof(name), "entry_%04d", index);
        rl_add_suggestion(name);
        ++index;
    }
    FT_ASSERT_EQ(MAX_SUGGESTIONS, suggestion_count);
    char *original[MAX_SUGGESTIONS];
    std::memcpy(original, suggestions, sizeof(original));
    rl_add_suggestion("aaa");
    FT_ASSERT_EQ(MAX_SUGGESTIONS, suggestion_count);
    index = 0;
    while (index < MAX_SUGGESTIONS)
    {
        char name[32];
        std::snprintf(name, sizeof(name), "entry_%04d", index);
        FT_ASSERT(original[index] == suggestions[index]);
        FT_ASSERT_EQ(0, std::strcmp(name, suggestions[index]));
        ++index;
    }
    return (1);
}

// RDL-M36
FT_TEST(test_readline_registry_clear_history)
{
    input_script script("");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_history_enable_auto_save(FT_FALSE));
    rl_update_history("old");
    rl_update_history("new");
    FT_ASSERT_EQ(2, history_count);
    rl_clear_history();
    FT_ASSERT_EQ(0, history_count);
    FT_ASSERT(history[0] == ft_nullptr);
    FT_ASSERT(history[1] == ft_nullptr);
    return (1);
}

// RDL-H02
FT_TEST(test_readline_registry_update_denied)
{
    input_script script("");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_history_enable_auto_save(FT_FALSE));
    rl_update_history("old");
    rl_update_history("new");
    FT_ASSERT_EQ(2, history_count);
    char *first = history[0];
    char *second = history[1];
    cma_set_alloc_limit(3);
    rl_update_history("new");
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(2, history_count);
    FT_ASSERT(first == history[0]);
    FT_ASSERT(second == history[1]);
    FT_ASSERT_EQ(0, std::strcmp(first, "old"));
    FT_ASSERT_EQ(0, std::strcmp(second, "new"));
    return (1);
}

// RDL-H01
FT_TEST(test_readline_registry_history_eviction)
{
    allocation_scope allocator;
    input_script script("");
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    char *entries[MAX_HISTORY + 1]{};
    int32_t index = 0;
    while (index <= MAX_HISTORY)
    {
        entries[index] = static_cast<char *>(cma_malloc(32));
        FT_ASSERT(entries[index] != ft_nullptr);
        std::snprintf(entries[index], 32, "entry_%04d", index);
        if (index < MAX_HISTORY)
            rl_history_adopt_entry(entries[index]);
        ++index;
    }
    FT_ASSERT_EQ(MAX_HISTORY, history_count);
    FT_ASSERT_EQ(MAX_HISTORY + 1U, control.allocation_slots);
    rl_history_adopt_entry(entries[MAX_HISTORY]);
    FT_ASSERT_EQ(MAX_HISTORY, history_count);
    FT_ASSERT_EQ(MAX_HISTORY, control.allocation_slots);
    index = 0;
    while (index < MAX_HISTORY)
    {
        FT_ASSERT(history[index] == entries[index + 1]);
        char expected[32];
        std::snprintf(expected, sizeof(expected), "entry_%04d", index + 1);
        FT_ASSERT_EQ(0, std::strcmp(expected, history[index]));
        ++index;
    }
    rl_clear_history();
    FT_ASSERT_EQ(0U, control.allocation_slots);
    return (1);
}

// RDL-C01
FT_TEST(test_readline_registry_cycle_wrap)
{
    input_script script("");
    isolated_suggestions registry;
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("he", 2, 0));
    auto &state = edit.state;
    rl_add_suggestion("heap");
    rl_add_suggestion("help");
    rl_add_suggestion("helm");
    int32_t index = 0;
    while (index < 3)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_handle_tab_completion(&state, "> "));
        ++index;
    }
    FT_ASSERT_EQ(0, state.current_match_index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_handle_tab_completion(&state, "> "));
    FT_ASSERT_EQ(0, std::strcmp("heap", state.buffer));
    FT_ASSERT_EQ(1, state.current_match_index);
    FT_ASSERT_EQ(3, state.current_match_count);
    FT_ASSERT_EQ(1, state.in_completion_mode);
    return (1);
}

// RDL-C02
FT_TEST(test_readline_registry_cycle_suffix)
{
    input_script script("");
    isolated_suggestions registry;
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("say hel tail", 7, 0));
    auto &state = edit.state;
    rl_add_suggestion("hello");
    rl_add_suggestion("help");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_handle_tab_completion(&state, "> "));
    FT_ASSERT_EQ(0, std::strcmp("say help tail", state.buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_handle_tab_completion(&state, "> "));
    FT_ASSERT_EQ(0, std::strcmp("say hello tail", state.buffer));
    FT_ASSERT_EQ(9, state.position);
    return (1);
}

// RDL-C03
FT_TEST(test_readline_registry_callback_arguments)
{
    const char input[] = "say hel tail";
    provider_marker first{"hello", input};
    provider_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(record_arguments, &first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_prepare_candidates(input, 7, "hel", 3));
    FT_ASSERT_EQ(1, first.calls);
    FT_ASSERT(first.seen == &first);
    FT_ASSERT_EQ(7, first.cursor);
    FT_ASSERT_EQ(FT_TRUE, first.exact);
    FT_ASSERT_EQ(0, std::strcmp("hello", rl_completion_get_dynamic_match(0)));
    return (1);
}

// RDL-C04
FT_TEST(test_readline_registry_replace_provider)
{
    const char input[] = "say hel tail";
    provider_marker first{"hello", input};
    provider_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(record_arguments, &first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_prepare_candidates(input, 7, "hel", 3));
    FT_ASSERT_EQ(1, first.calls);
    int32_t count = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_get_dynamic_count(&count));
    FT_ASSERT_EQ(1, count);
    provider_marker second{"help", input};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(second_provider, &second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_get_dynamic_count(&count));
    FT_ASSERT_EQ(0, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_prepare_candidates(input, 7, "hel", 3));
    FT_ASSERT_EQ(1, first.calls);
    FT_ASSERT_EQ(1, second.calls);
    FT_ASSERT_EQ(1, second.replacements);
    FT_ASSERT(second.seen == &second);
    FT_ASSERT_EQ(FT_TRUE, second.exact);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_get_dynamic_count(&count));
    FT_ASSERT_EQ(1, count);
    FT_ASSERT_EQ(0, std::strcmp("help", rl_completion_get_dynamic_match(0)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_get_dynamic_count(&count));
    FT_ASSERT_EQ(0, count);
    return (1);
}

// RLR-01
FT_TEST(test_readline_render_null_prompt)
{
    FT_ASSERT_EQ(0, run_registry_case(301));
    return (1);
}

// RLR-02
FT_TEST(test_readline_render_one_row)
{
    FT_ASSERT_EQ(0, run_registry_case(302));
    return (1);
}

// RLR-03
FT_TEST(test_readline_render_wrapped_rows)
{
    FT_ASSERT_EQ(0, run_registry_case(303));
    return (1);
}

// RLR-04
FT_TEST(test_readline_render_first_return)
{
    FT_ASSERT_EQ(0, run_registry_case(304));
    return (1);
}

// RLR-05
FT_TEST(test_readline_render_first_erase)
{
    FT_ASSERT_EQ(0, run_registry_case(305));
    return (1);
}

// RLR-06
FT_TEST(test_readline_render_cursor_up)
{
    FT_ASSERT_EQ(0, run_registry_case(306));
    return (1);
}

// RLR-07
FT_TEST(test_readline_render_last_return)
{
    FT_ASSERT_EQ(0, run_registry_case(307));
    return (1);
}

// RLR-08
FT_TEST(test_readline_render_delegated_erase)
{
    FT_ASSERT_EQ(0, run_registry_case(308));
    return (1);
}

// RLR-09
FT_TEST(test_readline_render_refresh_clear)
{
    FT_ASSERT_EQ(0, run_registry_case(309));
    return (1);
}

// RLR-10
FT_TEST(test_readline_render_refresh_text)
{
    FT_ASSERT_EQ(0, run_registry_case(310));
    return (1);
}

// RLR-11
FT_TEST(test_readline_render_refresh_move)
{
    FT_ASSERT_EQ(0, run_registry_case(311));
    return (1);
}

// RLR-12
FT_TEST(test_readline_render_printable_clear)
{
    FT_ASSERT_EQ(0, run_registry_case(312));
    return (1);
}

// RLR-13
FT_TEST(test_readline_render_printable_text)
{
    FT_ASSERT_EQ(0, run_registry_case(313));
    return (1);
}

// RLR-14
FT_TEST(test_readline_render_printable_move)
{
    FT_ASSERT_EQ(0, run_registry_case(314));
    return (1);
}

// RLR-15
FT_TEST(test_readline_render_backspace_clear)
{
    FT_ASSERT_EQ(0, run_registry_case(315));
    return (1);
}

// RLR-16
FT_TEST(test_readline_render_backspace_text)
{
    FT_ASSERT_EQ(0, run_registry_case(316));
    return (1);
}

// RLR-17
FT_TEST(test_readline_render_backspace_move)
{
    FT_ASSERT_EQ(0, run_registry_case(317));
    return (1);
}

// RLR-18
FT_TEST(test_readline_render_tab_clear)
{
    FT_ASSERT_EQ(0, run_registry_case(318));
    return (1);
}

// RLR-19
FT_TEST(test_readline_render_tab_text)
{
    FT_ASSERT_EQ(0, run_registry_case(319));
    return (1);
}

// RLR-20
FT_TEST(test_readline_render_tab_move)
{
    FT_ASSERT_EQ(0, run_registry_case(320));
    return (1);
}

// RLR-21
FT_TEST(test_readline_render_left)
{
    FT_ASSERT_EQ(0, run_registry_case(321));
    return (1);
}

// RLR-22
FT_TEST(test_readline_render_right)
{
    FT_ASSERT_EQ(0, run_registry_case(322));
    return (1);
}

// RLR-23
FT_TEST(test_readline_render_up)
{
    FT_ASSERT_EQ(0, run_registry_case(323));
    return (1);
}

// RLR-24
FT_TEST(test_readline_render_down_draft)
{
    FT_ASSERT_EQ(0, run_registry_case(324));
    return (1);
}

// RLR-25
FT_TEST(test_readline_render_down_entry)
{
    FT_ASSERT_EQ(0, run_registry_case(325));
    return (1);
}

// RLR-26
FT_TEST(test_readline_render_search)
{
    FT_ASSERT_EQ(0, run_registry_case(326));
    return (1);
}

// RLR-27
FT_TEST(test_readline_render_shrink_refresh)
{
    FT_ASSERT_EQ(0, run_registry_case(327));
    return (1);
}

// RLR-28
FT_TEST(test_readline_render_shrink_delete)
{
    FT_ASSERT_EQ(0, run_registry_case(328));
    return (1);
}

// RLR-29
FT_TEST(test_readline_render_shrink_completion)
{
    FT_ASSERT_EQ(0, run_registry_case(329));
    return (1);
}

#ifdef _WIN32

// RDN-01
FT_TEST(test_readline_native_mode_fresh)
{
    FT_ASSERT_EQ(0, run_registry_case(401));
    return (1);
}

// RDN-02
FT_TEST(test_readline_native_mode_prebuilt)
{
    FT_ASSERT_EQ(0, run_registry_case(402));
    return (1);
}

// RDN-03
FT_TEST(test_readline_native_lock_fresh)
{
    FT_ASSERT_EQ(0, run_registry_case(403));
    return (1);
}

// RDN-04
FT_TEST(test_readline_native_lock_prebuilt)
{
    FT_ASSERT_EQ(0, run_registry_case(404));
    return (1);
}

// RDN-05
FT_TEST(test_readline_native_buffer_denied)
{
    FT_ASSERT_EQ(0, run_registry_case(405));
    return (1);
}

// RDN-06
FT_TEST(test_readline_native_registry_fresh)
{
    FT_ASSERT_EQ(0, run_registry_case(406));
    return (1);
}

// RDN-07
FT_TEST(test_readline_native_registry_prebuilt)
{
    FT_ASSERT_EQ(0, run_registry_case(407));
    return (1);
}

// RDN-08
FT_TEST(test_readline_native_session_eof)
{
    FT_ASSERT_EQ(0, run_registry_case(408));
    return (1);
}

// RDN-09
FT_TEST(test_readline_native_session_read_error)
{
    FT_ASSERT_EQ(0, run_registry_case(409));
    return (1);
}

// RDN-10
FT_TEST(test_readline_native_session_accept)
{
    FT_ASSERT_EQ(0, run_registry_case(410));
    return (1);
}
#endif

#include "../../Modules/Compatebility/sqlite_support.hpp"
#if SQLITE3_AVAILABLE
// RDL-B06
FT_TEST(test_readline_registry_sqlite_schema_failure)
{
    FT_ASSERT_EQ(0, run_registry_case(506));
    return (1);
}

// RDL-B07
FT_TEST(test_readline_registry_sqlite_context_failure)
{
    FT_ASSERT_EQ(0, run_registry_case(507));
    return (1);
}
#endif
