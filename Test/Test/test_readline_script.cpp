#include "test_readline_fixture.hpp"

namespace
{
int32_t check_arrow(const char *keys, const char *text, int32_t position,
    int32_t index, const char *expected, int32_t next, int32_t column,
    int32_t next_index, ft_bool redraw, ft_bool completing)
{
    input_script script(keys);
    edit_state edit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_history_enable_auto_save(FT_FALSE));
    rl_update_history("old");
    rl_update_history("new");
    FT_ASSERT_EQ(2, history_count);
    FT_ASSERT_EQ(1, edit.prepare(text, position, index));
    auto &state = edit.state;
    if (completing)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_add_candidate("item"));
        state.in_completion_mode = 1;
        state.current_match_count = 1;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_handle_escape_sequence(&state, "> "));
    FT_ASSERT_EQ(2, script.calls);
    FT_ASSERT_EQ(2U, script.requests[0]);
    FT_ASSERT_EQ(1U, script.requests[1]);
    FT_ASSERT_EQ(0, std::strcmp(expected, state.buffer));
    FT_ASSERT_EQ(next, state.position);
    FT_ASSERT_EQ(column, state.display_pos);
    FT_ASSERT_EQ(next_index, state.history_index);
    FT_ASSERT_EQ(0, state.in_completion_mode);
    FT_ASSERT_EQ(0, state.current_match_count);
    FT_ASSERT_EQ(0U, state.mutex->_lock_depth.load());
    if (redraw)
    {
        FT_ASSERT(std::strstr(script.output, "> ") != ft_nullptr);
        FT_ASSERT(std::strstr(script.output, expected) != ft_nullptr);
    }
    else
        FT_ASSERT_EQ(0U, script.used);
    return (1);
}
}

// RDU-04
FT_TEST(test_readline_script_left_cluster)
{
    return (check_arrow("[D", "Ae\xCC\x81Z", 4, 2,
        "Ae\xCC\x81Z", 1, 1, 2, FT_TRUE, FT_FALSE));
}

// RDU-05
FT_TEST(test_readline_script_right_cluster)
{
    return (check_arrow("[C", "Ae\xCC\x81Z", 1, 2,
        "Ae\xCC\x81Z", 4, 2, 2, FT_TRUE, FT_FALSE));
}

// RDU-06
FT_TEST(test_readline_script_left_wide)
{
    return (check_arrow("[D", "A\xE4\xB8\xAD" "B", 4, 2,
        "A\xE4\xB8\xAD" "B", 1, 1, 2, FT_TRUE, FT_FALSE));
}

// RDU-07
FT_TEST(test_readline_script_down_to_draft)
{
    return (check_arrow("[B", "new", 3, 1,
        "", 0, 0, 2, FT_TRUE, FT_FALSE));
}

// RDU-08
FT_TEST(test_readline_script_up_at_oldest)
{
    return (check_arrow("[A", "old", 1, 0,
        "old", 1, 1, 0, FT_FALSE, FT_FALSE));
}

// RDU-09
FT_TEST(test_readline_script_down_at_draft)
{
    return (check_arrow("[B", "", 0, 2,
        "", 0, 0, 2, FT_FALSE, FT_FALSE));
}

// RDU-10
FT_TEST(test_readline_script_unknown_cancels)
{
    return (check_arrow("[?", "abc", 1, 2,
        "abc", 1, 1, 2, FT_FALSE, FT_TRUE));
}

// RDU-11
FT_TEST(test_readline_script_right_wide)
{
    return (check_arrow("[C", "A\xE4\xB8\xAD" "B", 1, 2,
        "A\xE4\xB8\xAD" "B", 4, 3, 2, FT_TRUE, FT_FALSE));
}

// RDU-21
FT_TEST(test_readline_script_left_at_zero)
{
    return (check_arrow("[D", "abc", 0, 2,
        "abc", 0, 0, 2, FT_FALSE, FT_FALSE));
}

// RDU-22
FT_TEST(test_readline_script_right_at_end)
{
    return (check_arrow("[C", "abc", 3, 2,
        "abc", 3, 3, 2, FT_FALSE, FT_FALSE));
}

// RDU-23
FT_TEST(test_readline_script_non_csi)
{
    return (check_arrow("OD", "abc", 2, 2,
        "abc", 2, 2, 2, FT_FALSE, FT_FALSE));
}

// RDU-24
FT_TEST(test_readline_script_down_to_newer)
{
    return (check_arrow("[B", "old", 1, 0,
        "new", 3, 3, 1, FT_TRUE, FT_FALSE));
}

// RDU-25
FT_TEST(test_readline_script_two_bytes)
{
    input_script script("\xC3\xA9\n");
    FT_ASSERT_EQ(1, script.session());
    FT_ASSERT_EQ(3, script.calls);
    int32_t index = 0;
    while (index < script.calls)
    {
        FT_ASSERT_EQ(1U, script.requests[index]);
        ++index;
    }
    FT_ASSERT(script.accepted != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("\xC3\xA9", script.accepted));
    FT_ASSERT_EQ(1, history_count);
    FT_ASSERT(history[0] != script.accepted);
    FT_ASSERT_EQ(0, std::strcmp(script.accepted, history[0]));
    FT_ASSERT_EQ(1, script.columns);
    FT_ASSERT_EQ(1, script.cursor);
    return (1);
}

// RDU-26
FT_TEST(test_readline_script_three_bytes)
{
    input_script script("\xE4\xB8\xAD\n");
    FT_ASSERT_EQ(1, script.session());
    FT_ASSERT_EQ(4, script.calls);
    int32_t index = 0;
    while (index < script.calls)
    {
        FT_ASSERT_EQ(1U, script.requests[index]);
        ++index;
    }
    FT_ASSERT(script.accepted != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("\xE4\xB8\xAD", script.accepted));
    FT_ASSERT_EQ(1, history_count);
    FT_ASSERT(history[0] != script.accepted);
    FT_ASSERT_EQ(0, std::strcmp(script.accepted, history[0]));
    FT_ASSERT_EQ(2, script.columns);
    FT_ASSERT_EQ(2, script.cursor);
    return (1);
}

// RDU-27
FT_TEST(test_readline_script_backspace_cluster)
{
    input_script script("e\xCC\x81\b\n");
    FT_ASSERT_EQ(1, script.session());
    FT_ASSERT_EQ(5, script.calls);
    int32_t index = 0;
    while (index < script.calls)
    {
        FT_ASSERT_EQ(1U, script.requests[index]);
        ++index;
    }
    FT_ASSERT(script.accepted != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("", script.accepted));
    FT_ASSERT_EQ(1, history_count);
    FT_ASSERT(history[0] != script.accepted);
    FT_ASSERT_EQ(0, std::strcmp(script.accepted, history[0]));
    FT_ASSERT_EQ(0, script.columns);
    FT_ASSERT_EQ(0, script.cursor);
    FT_ASSERT_EQ(0, std::strcmp("e\xCC\x81", script.before_backspace));
    FT_ASSERT_EQ(FT_TRUE, script.drawn_before_backspace);
    return (1);
}

// RDN-11
FT_TEST(test_readline_script_null_output)
{
    input_script script("");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_read_key(ft_nullptr));
    FT_ASSERT_EQ(0, script.calls);
    return (1);
}

// RDN-12
FT_TEST(test_readline_script_escape_key)
{
    input_script script("\x1B");
    char key = '!';
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_read_key(&key));
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(1U, script.requests[0]);
    FT_ASSERT_EQ(27, key);
    return (1);
}

// RDN-13
FT_TEST(test_readline_script_key_eof)
{
    input_script script("");
    char key = '!';
    FT_ASSERT_EQ(FT_ERR_TERMINATED, rl_read_key(&key));
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(1U, script.requests[0]);
    FT_ASSERT_EQ('!', key);
    return (1);
}

// RDN-14
FT_TEST(test_readline_script_key_error)
{
    input_script script("");
    script.fail = FT_TRUE;
    char key = '!';
    FT_ASSERT_EQ(FT_ERR_TERMINATED, rl_read_key(&key));
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(1U, script.requests[0]);
    FT_ASSERT_EQ('!', key);
    return (1);
}

// RLEF-01
FT_TEST(test_readline_script_suffix_full)
{
    input_script script("[A");
    script.limit = 2;
    char suffix[2] = {'x', 'y'};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_read_escape_sequence(suffix));
    FT_ASSERT_EQ('[', suffix[0]);
    FT_ASSERT_EQ('A', suffix[1]);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(2U, script.requests[0]);
    return (1);
}

// RLEF-02
FT_TEST(test_readline_script_suffix_split)
{
    input_script script("[A");
    char suffix[2] = {'x', 'y'};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_read_escape_sequence(suffix));
    FT_ASSERT_EQ('[', suffix[0]);
    FT_ASSERT_EQ('A', suffix[1]);
    FT_ASSERT_EQ(2, script.calls);
    FT_ASSERT_EQ(2U, script.requests[0]);
    FT_ASSERT_EQ(1U, script.requests[1]);
    return (1);
}

// RLEF-03
FT_TEST(test_readline_script_suffix_empty)
{
    input_script script("");
    char suffix[2] = {'x', 'y'};
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_read_escape_sequence(suffix));
    FT_ASSERT_EQ('x', suffix[0]);
    FT_ASSERT_EQ('y', suffix[1]);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(2U, script.requests[0]);
    return (1);
}

// RLEF-04
FT_TEST(test_readline_script_suffix_partial)
{
    input_script script("[");
    char suffix[2] = {'x', 'y'};
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_read_escape_sequence(suffix));
    FT_ASSERT_EQ('[', suffix[0]);
    FT_ASSERT_EQ('y', suffix[1]);
    FT_ASSERT_EQ(2, script.calls);
    FT_ASSERT_EQ(2U, script.requests[0]);
    FT_ASSERT_EQ(1U, script.requests[1]);
    return (1);
}

// RLEF-05
FT_TEST(test_readline_script_suffix_error)
{
    input_script script("");
    script.fail = FT_TRUE;
    char suffix[2] = {'x', 'y'};
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_read_escape_sequence(suffix));
    FT_ASSERT_EQ('x', suffix[0]);
    FT_ASSERT_EQ('y', suffix[1]);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(2U, script.requests[0]);
    return (1);
}

// RLEF-06
FT_TEST(test_readline_script_suffix_partial_error)
{
    input_script script("[");
    script.fail = FT_TRUE;
    char suffix[2] = {'x', 'y'};
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_read_escape_sequence(suffix));
    FT_ASSERT_EQ('[', suffix[0]);
    FT_ASSERT_EQ('y', suffix[1]);
    FT_ASSERT_EQ(2, script.calls);
    FT_ASSERT_EQ(2U, script.requests[0]);
    FT_ASSERT_EQ(1U, script.requests[1]);
    return (1);
}

// RLEF-07
FT_TEST(test_readline_script_handler_eof)
{
    input_script script("[");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("abc", 1, 0));
    auto &state = edit.state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_add_candidate("item"));
    state.in_completion_mode = 1;
    state.current_match_count = 1;
    state.current_match_index = 1;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_handle_escape_sequence(&state, "> "));
    FT_ASSERT_EQ(0, std::strcmp("abc", state.buffer));
    FT_ASSERT_EQ(1, state.position);
    FT_ASSERT_EQ(0, state.history_index);
    FT_ASSERT_EQ(0, state.in_completion_mode);
    FT_ASSERT_EQ(0, state.current_match_count);
    FT_ASSERT_EQ(0, state.current_match_index);
    int32_t count = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_get_dynamic_count(&count));
    FT_ASSERT_EQ(0, count);
    FT_ASSERT_EQ(0U, state.mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(2U, script.requests[0]);
    FT_ASSERT_EQ(1U, script.requests[1]);
    FT_ASSERT_EQ(2, script.calls);
    return (1);
}

// RLEF-08
FT_TEST(test_readline_script_handler_error)
{
    input_script script("");
    script.fail = FT_TRUE;
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("abc", 1, 0));
    auto &state = edit.state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_add_candidate("item"));
    state.in_completion_mode = 1;
    state.current_match_count = 1;
    state.current_match_index = 1;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_handle_escape_sequence(&state, "> "));
    FT_ASSERT_EQ(0, std::strcmp("abc", state.buffer));
    FT_ASSERT_EQ(1, state.position);
    FT_ASSERT_EQ(0, state.history_index);
    FT_ASSERT_EQ(0, state.in_completion_mode);
    FT_ASSERT_EQ(0, state.current_match_count);
    FT_ASSERT_EQ(0, state.current_match_index);
    int32_t count = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_get_dynamic_count(&count));
    FT_ASSERT_EQ(0, count);
    FT_ASSERT_EQ(0U, state.mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(2U, script.requests[0]);
    FT_ASSERT_EQ(1, script.calls);
    return (1);
}

namespace
{
thread_local void *recall_target;
thread_local int32_t resize_attempts;

void *deny_recall_resize(void *pointer, ft_size_t size, void *data)
{
    auto *control = static_cast<test_cma_failure_controller *>(data);
    if (pointer == recall_target)
    {
        ++resize_attempts;
        (void)test_cma_failure_controller_fail_next(*control, TEST_CMA_FAILURE_REALLOCATE);
    }
    return (control->hooks.reallocate(pointer, size, data));
}

int32_t recall_growth(const char *keys, int32_t index, ft_bool reverse)
{
    input_script script(keys);
    edit_state edit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_history_enable_auto_save(FT_FALSE));
    rl_update_history("old");
    rl_update_history("alpha longer");
    FT_ASSERT_EQ(2, history_count);
    FT_ASSERT_EQ(1, edit.prepare("abc", 1, index));
    auto &state = edit.state;
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    char *original = static_cast<char *>(cma_malloc(4));
    FT_ASSERT(original != ft_nullptr);
    std::memcpy(original, "abc", 4);
    state.buffer = original;
    state.buffer_size = 4;
    auto hooks = control.hooks;
    hooks.reallocate = deny_recall_resize;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&hooks));
    recall_target = original;
    resize_attempts = 0;
    int32_t result;
    if (reverse)
        result = rl_handle_reverse_history_search_key(&state, "> ", ft_nullptr);
    else
        result = rl_handle_escape_sequence(&state, "> ");
    recall_target = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&control.hooks));
    FT_ASSERT_EQ(1, resize_attempts);
    FT_ASSERT_EQ(16U, control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(1U, control.allocation_slots);
    FT_ASSERT(state.buffer == original);
    FT_ASSERT_EQ(4, state.buffer_size);
    FT_ASSERT_EQ(0, std::strcmp("abc", state.buffer));
    FT_ASSERT_EQ(1, state.position);
    FT_ASSERT_EQ(index, state.history_index);
    FT_ASSERT_EQ(0U, state.mutex->_lock_depth.load());
    cma_free(original);
    state.buffer = ft_nullptr;
    FT_ASSERT_EQ(0U, control.allocation_slots);
    return (1);
}

int32_t search_draft(const char *keys, ft_bool fail, int32_t expected, ft_bool earlier)
{
    input_script script(keys);
    script.fail = fail;
    edit_state edit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_history_enable_auto_save(FT_FALSE));
    rl_update_history("alpha first");
    rl_update_history("other");
    rl_update_history("alpha last");
    FT_ASSERT_EQ(3, history_count);
    FT_ASSERT_EQ(1, edit.prepare("draft", 2, 3));
    auto &state = edit.state;
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    const auto status = rl_handle_reverse_history_search_key(&state, "> ", ft_nullptr);
    FT_ASSERT_EQ(expected, status);
    FT_ASSERT_EQ(0U, allocator.control.allocation_slots);
    FT_ASSERT_EQ(0U, state.mutex->_lock_depth.load());
    FT_ASSERT_EQ(std::strlen(keys), script.offset);
    if (*keys)
        FT_ASSERT(std::strstr(script.output, "> alpha last") != ft_nullptr);
    if (earlier)
    {
        FT_ASSERT_EQ(0, std::strcmp("alpha first", state.buffer));
        FT_ASSERT_EQ(11, state.position);
        FT_ASSERT_EQ(0, state.history_index);
    }
    else
    {
        FT_ASSERT_EQ(0, std::strcmp("draft", state.buffer));
        FT_ASSERT_EQ(2, state.position);
        FT_ASSERT_EQ(3, state.history_index);
    }
    return (1);
}

int32_t count_provider(const char *, int32_t, const char *, void *data)
{
    ++*static_cast<int32_t *>(data);
    return (FT_ERR_SUCCESS);
}
}

// RLEF-09
FT_TEST(test_readline_script_up_resize)
{
    return (recall_growth("[A", 2, FT_FALSE));
}

// RLEF-10
FT_TEST(test_readline_script_down_resize)
{
    return (recall_growth("[B", 0, FT_FALSE));
}

// RLEF-11
FT_TEST(test_readline_script_search_resize)
{
    return (recall_growth("a", 2, FT_TRUE));
}

// RLEF-12
FT_TEST(test_readline_script_search_null_state)
{
    input_script script("");
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        rl_handle_reverse_history_search_key(ft_nullptr, "> ", ft_nullptr));
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, allocator.control.allocation_attempts);
    FT_ASSERT_EQ(0U, allocator.control.reallocation_attempts);
    return (1);
}

// RLEF-13
FT_TEST(test_readline_script_search_null_prompt)
{
    input_script script("");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("draft", 3, 0));
    auto &state = edit.state;
    auto *mutex = state.mutex;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        rl_handle_reverse_history_search_key(&state, ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT(state.mutex == mutex);
    FT_ASSERT(state.buffer == edit.line);
    FT_ASSERT_EQ(0, std::strcmp("draft", state.buffer));
    FT_ASSERT_EQ(3, state.position);
    FT_ASSERT_EQ(0, state.history_index);
    return (1);
}

// RLEF-14
FT_TEST(test_readline_script_search_snapshot_denied)
{
    input_script script("");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("draft", 3, 0));
    auto &state = edit.state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_add_candidate("item"));
    state.in_completion_mode = 1;
    state.current_match_count = 1;
    char *candidate = rl_completion_get_dynamic_match(0);
    FT_ASSERT(candidate != ft_nullptr);
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        allocator.control, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY,
        rl_handle_reverse_history_search_key(&state, "> ", ft_nullptr));
    FT_ASSERT_EQ(6U, allocator.control.denied_size);
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0, std::strcmp("draft", state.buffer));
    FT_ASSERT_EQ(3, state.position);
    FT_ASSERT_EQ(1, state.in_completion_mode);
    FT_ASSERT_EQ(1, state.current_match_count);
    FT_ASSERT(candidate == rl_completion_get_dynamic_match(0));
    FT_ASSERT_EQ(0U, allocator.control.allocation_slots);
    return (1);
}

// RLEF-15
FT_TEST(test_readline_script_search_eof)
{
    return (search_draft("", FT_FALSE, FT_ERR_INTERNAL, FT_FALSE));
}

// RLEF-16
FT_TEST(test_readline_script_search_read_error)
{
    return (search_draft("a", FT_TRUE, FT_ERR_INTERNAL, FT_FALSE));
}

// RLEF-17
FT_TEST(test_readline_script_search_escape)
{
    return (search_draft("a\x1B", FT_FALSE, FT_ERR_SUCCESS, FT_FALSE));
}

// RLEF-18
FT_TEST(test_readline_script_search_ctrl_g)
{
    return (search_draft("a\x07", FT_FALSE, FT_ERR_SUCCESS, FT_FALSE));
}

// RLEF-19
FT_TEST(test_readline_script_search_erase_query)
{
    return (search_draft("a\b\n", FT_FALSE, FT_ERR_SUCCESS, FT_FALSE));
}

// RLEF-20
FT_TEST(test_readline_script_search_earlier)
{
    return (search_draft("a\x12\n", FT_FALSE, FT_ERR_SUCCESS, FT_TRUE));
}

// RLEF-21
FT_TEST(test_readline_script_tab_null_state)
{
    input_script script("");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("abc", 3, 0));
    int32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(count_provider, &calls));
    const auto result = rl_handle_tab_completion(ft_nullptr, "> ");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(0, std::strcmp("abc", edit.state.buffer));
    FT_ASSERT_EQ(3, edit.state.position);
    FT_ASSERT_EQ(0, edit.state.in_completion_mode);
    return (1);
}

// RLEF-22
FT_TEST(test_readline_script_tab_null_prompt)
{
    input_script script("");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("abc", 3, 0));
    int32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(count_provider, &calls));
    const auto result = rl_handle_tab_completion(&edit.state, ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(0, std::strcmp("abc", edit.state.buffer));
    FT_ASSERT_EQ(3, edit.state.position);
    FT_ASSERT_EQ(0, edit.state.in_completion_mode);
    return (1);
}

// RLEF-23
FT_TEST(test_readline_script_tab_empty_word)
{
    input_script script("");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("abc ", 4, 0));
    int32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(count_provider, &calls));
    const auto result = rl_handle_tab_completion(&edit.state, "> ");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(0, std::strcmp("abc ", edit.state.buffer));
    FT_ASSERT_EQ(4, edit.state.position);
    FT_ASSERT_EQ(0, edit.state.in_completion_mode);
    return (1);
}

// RLEF-24
FT_TEST(test_readline_script_tab_no_match)
{
    input_script script("");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("z", 1, 0));
    isolated_suggestions registry;
    rl_add_suggestion("abc");
    const int32_t registered = suggestion_count;
    const auto result = rl_handle_tab_completion(&edit.state, "> ");
    rl_clear_suggestions();
    FT_ASSERT_EQ(1, registered);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(1U, script.used);
    FT_ASSERT_EQ('\a', script.output[0]);
    FT_ASSERT_EQ(0, std::strcmp("z", edit.state.buffer));
    FT_ASSERT_EQ(1, edit.state.position);
    FT_ASSERT_EQ(0, edit.state.in_completion_mode);
    FT_ASSERT_EQ(0, edit.state.current_match_count);
    return (1);
}

static int32_t supply_extra_candidate(const char *, int32_t, const char *, void *data)
{
    auto *calls = static_cast<int32_t *>(data);
    ++*calls;
    const auto status = rl_completion_add_candidate("item_extra");
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (suggestion_count == 0)
        pt_recursive_mutex_fail_lock_for_test = rl_customization_mutex_for_test();
    return (FT_ERR_SUCCESS);
}

static int32_t tab_collection_failure(ft_bool fill)
{
    input_script script("");
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("it", 2, 0));
    auto &state = edit.state;
    int32_t calls = 0;
    isolated_suggestions registry;
    if (fill)
    {
        int32_t index = 0;
        while (index < MAX_SUGGESTIONS)
        {
            char name[32];
            std::snprintf(name, sizeof(name), "item_%04d", index);
            rl_add_suggestion(name);
            ++index;
        }
    }
    const auto registered = suggestion_count;
    const auto installed = rl_set_completion_callback(supply_extra_candidate, &calls);
    const auto *old = pt_recursive_mutex_fail_lock_for_test;
    const auto status = rl_handle_tab_completion(&state, "> ");
    const auto *fault = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = old;
    int32_t dynamic = -1;
    const auto counted = rl_completion_get_dynamic_count(&dynamic);
    const auto reset = rl_set_completion_callback(ft_nullptr, ft_nullptr);
    rl_completion_reset_dynamic_matches();
    rl_clear_suggestions();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, installed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, counted);
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(1, dynamic);
    if (fill)
    {
        FT_ASSERT_EQ(MAX_SUGGESTIONS, registered);
        FT_ASSERT(fault == old);
    }
    else
    {
        FT_ASSERT_EQ(0, registered);
        FT_ASSERT(fault == rl_customization_mutex_for_test());
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, state.current_match_count);
    FT_ASSERT_EQ(0, state.current_match_index);
    FT_ASSERT_EQ(0, state.in_completion_mode);
    FT_ASSERT_EQ(0, std::strcmp("it", state.buffer));
    FT_ASSERT_EQ(2, state.position);
    FT_ASSERT_EQ(0U, state.mutex->_lock_depth.load());
    FT_ASSERT_EQ(0U, script.used);
    return (1);
}

// RLEF-25
FT_TEST(test_readline_script_tab_dynamic_count_lock)
{
    return (tab_collection_failure(FT_FALSE));
}

// RLEF-26
FT_TEST(test_readline_script_tab_merged_limit)
{
    return (tab_collection_failure(FT_TRUE));
}
