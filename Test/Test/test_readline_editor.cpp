#include "test_readline_fixture.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

namespace
{
thread_local uintptr_t released_address;
thread_local int32_t release_count;

void observe_release(uintptr_t address)
{
    released_address = address;
    ++release_count;
}

struct checked_editor
{
    edit_state edit;
    readline_state_t &state = edit.state;

    int32_t prepare()
    {
        if (!edit.prepare("abc", 2, 1))
            return (0);
        state.word_start = 1;
        return (1);
    }

    int32_t unchanged() const
    {
        return (state.buffer == edit.line && state.buffer_size == 64
            && std::strcmp(state.buffer, "abc") == 0 && state.position == 2
            && state.history_index == 1 && state.display_pos == 2
            && state.prev_buffer_length == 3 && state.prev_display_columns == 3
            && state.word_start == 1 && state.current_match_index == 0
            && state.current_match_count == 0 && state.in_completion_mode == 0
            && state.mutex != ft_nullptr && state.mutex->_lock_depth.load() == 0U);
    }
};

struct state_lock_failure
{
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;

    explicit state_lock_failure(const readline_state_t &state)
    {
        pt_recursive_mutex_fail_lock_for_test = state.mutex;
    }

    ~state_lock_failure()
    {
        pt_recursive_mutex_fail_lock_for_test = previous;
    }
};

int32_t provide_word(const char *, int32_t, const char *, void *data)
{
    ++*static_cast<int32_t *>(data);
    return (rl_completion_add_candidate("able"));
}

struct redirected_input
{
    FILE *stream = ft_nullptr;
    int32_t saved = -1;
    readline_state_t state;

    int32_t begin()
    {
        stream = std::tmpfile();
        if (stream == ft_nullptr)
            return (0);
        saved = dup(STDIN_FILENO);
        if (saved < 0)
            return (0);
        return (dup2(fileno(stream), STDIN_FILENO) >= 0);
    }

    ~redirected_input()
    {
        if (saved >= 0)
        {
            (void)rl_disable_raw_mode();
            (void)dup2(saved, STDIN_FILENO);
            close(saved);
        }
        if (stream)
            std::fclose(stream);
        cma_free(state.buffer);
        state.buffer = ft_nullptr;
        rl_state_teardown_thread_safety(&state);
    }
};

ft_bool owns_slot(const test_cma_failure_controller &control, const void *address)
{
    ft_size_t index = 0;
    while (index < control.allocation_slots)
    {
        if (control.allocations[index].memory_pointer == address)
            return (FT_TRUE);
        ++index;
    }
    return (FT_FALSE);
}
}

// RLSF-01
FT_TEST(test_readline_state_insert_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_state_insert_text(&state, "Z");
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_insert_text(&state, "Z"));
    FT_ASSERT_EQ(0, std::strcmp("abZc", state.buffer));
    return (1);
}

// RLSF-02
FT_TEST(test_readline_state_delete_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_state_delete_previous_grapheme(&state);
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_delete_previous_grapheme(&state));
    FT_ASSERT_EQ(0, std::strcmp("ac", state.buffer));
    return (1);
}

// RLSF-03
FT_TEST(test_readline_state_set_cursor_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_state_set_cursor(&state, 1);
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_set_cursor(&state, 1));
    FT_ASSERT_EQ(1, state.position);
    return (1);
}

// RLSF-04
FT_TEST(test_readline_state_get_buffer_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    const char *sentinel = "unchanged";
    const char *out = sentinel;
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_state_get_buffer(&state, &out);
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT(out == sentinel);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_get_buffer(&state, &out));
    FT_ASSERT(out == state.buffer);
    return (1);
}

// RLSF-05
FT_TEST(test_readline_state_refresh_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_state_refresh_display(&state, "> ");
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_refresh_display(&state, "> "));
    FT_ASSERT(std::strstr(script.output, "> abc") != ft_nullptr);
    return (1);
}

// RLSF-06
FT_TEST(test_readline_state_printable_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_handle_printable_char(&state, 'Z', "> ");
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_handle_printable_char(&state, 'Z', "> "));
    FT_ASSERT_EQ(0, std::strcmp("abZc", state.buffer));
    return (1);
}

// RLSF-07
FT_TEST(test_readline_state_backspace_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_handle_backspace(&state, "> ");
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_handle_backspace(&state, "> "));
    FT_ASSERT_EQ(0, std::strcmp("ac", state.buffer));
    return (1);
}

// RLSF-08
FT_TEST(test_readline_state_escape_lock_failure)
{
    input_script script("[D");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_handle_escape_sequence(&state, "> ");
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_handle_escape_sequence(&state, "> "));
    FT_ASSERT_EQ(2, script.calls);
    FT_ASSERT_EQ(1, state.position);
    return (1);
}

// RLSF-09
FT_TEST(test_readline_state_tab_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    isolated_suggestions suggestions_scope;
    int32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(provide_word, &calls));
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_handle_tab_completion(&state, "> ");
    }
    const auto reset = rl_set_completion_callback(ft_nullptr, ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(provide_word, &calls));
    const auto retry = rl_handle_tab_completion(&state, "> ");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_set_completion_callback(ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(0, std::strcmp("ablec", state.buffer));
    return (1);
}

// RLSF-10
FT_TEST(test_readline_state_search_lock_failure)
{
    input_script script("\n");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_handle_reverse_history_search_key(&state, "> ", ft_nullptr);
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(0U, allocator.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_handle_reverse_history_search_key(&state, "> ", ft_nullptr));
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(0, std::strcmp("abc", state.buffer));
    return (1);
}

// RDL-M11
FT_TEST(test_readline_state_get_cursor_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    int32_t out = -9;
    int32_t failed;
    {
        state_lock_failure blocked(state);
        failed = rl_state_get_cursor(&state, &out);
    }
    FT_ASSERT_EQ(FT_ERR_INTERNAL, failed);
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    FT_ASSERT_EQ(-9, out);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_get_cursor(&state, &out));
    FT_ASSERT_EQ(2, out);
    return (1);
}

// RLSF-11
FT_TEST(test_readline_state_reset_lock_failure)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_add_candidate("first"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_add_candidate("second"));
    state.in_completion_mode = 1;
    state.current_match_count = 2;
    state.current_match_index = 1;
    state.current_matches[0] = rl_completion_get_dynamic_match(0);
    state.current_matches[1] = rl_completion_get_dynamic_match(1);
    {
        state_lock_failure blocked(state);
        rl_reset_completion_mode(&state);
    }
    FT_ASSERT_EQ(1, state.in_completion_mode);
    FT_ASSERT_EQ(2, state.current_match_count);
    FT_ASSERT_EQ(1, state.current_match_index);
    FT_ASSERT(state.current_matches[0] == rl_completion_get_dynamic_match(0));
    FT_ASSERT(state.current_matches[1] == rl_completion_get_dynamic_match(1));
    FT_ASSERT_EQ(0, std::strcmp("first", state.current_matches[0]));
    FT_ASSERT_EQ(0, std::strcmp("second", state.current_matches[1]));
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0U, script.used);
    rl_reset_completion_mode(&state);
    int32_t count = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_completion_get_dynamic_count(&count));
    FT_ASSERT_EQ(0, count);
    FT_ASSERT_EQ(1, editor.unchanged());
    return (1);
}

// RLSF-12
FT_TEST(test_readline_state_prepare_null)
{
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_state_prepare_thread_safety(ft_nullptr));
    FT_ASSERT_EQ(0U, control.allocation_attempts);
    FT_ASSERT_EQ(0U, control.reallocation_attempts);
    return (1);
}

// RLSF-13
FT_TEST(test_readline_state_prepare_again)
{
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    auto *wrapper = state.mutex;
    auto *native = wrapper->_native_mutex;
    FT_ASSERT(native != ft_nullptr);
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    const auto armed = test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
    const auto status = rl_state_prepare_thread_safety(&state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, control.allocation_attempts);
    FT_ASSERT(state.mutex == wrapper);
    FT_ASSERT(native == state.mutex->_native_mutex);
    FT_ASSERT_EQ(1, editor.unchanged());
    return (1);
}

// RLSF-14
FT_TEST(test_readline_state_lock_null)
{
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_state_lock(ft_nullptr, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    return (1);
}

// RLSF-15
FT_TEST(test_readline_state_lock_disabled)
{
    readline_state_t state;
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_lock(&state, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT(state.mutex == ft_nullptr);
    return (1);
}

// RLSF-16
FT_TEST(test_readline_state_direct_lock_failure)
{
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    ft_bool acquired = FT_TRUE;
    int32_t result;
    {
        state_lock_failure blocked(state);
        result = rl_state_lock(&state, &acquired);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT_EQ(1, editor.unchanged());
    return (1);
}

// RLSF-17
FT_TEST(test_readline_state_unlock_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_state_unlock(ft_nullptr, FT_FALSE));
    return (1);
}

// RLSF-18
FT_TEST(test_readline_state_unlock_without_token)
{
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    ft_bool held = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_lock(&state, &held));
    const auto ignored = rl_state_unlock(&state, FT_FALSE);
    const auto depth = state.mutex->_lock_depth.load();
    const auto released = rl_state_unlock(&state, held);
    FT_ASSERT_EQ(FT_TRUE, held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ignored);
    FT_ASSERT_EQ(1U, depth);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT_EQ(1, editor.unchanged());
    return (1);
}

// RLSF-19
FT_TEST(test_readline_state_teardown_preserves_editor)
{
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    edit_state edit;
    FT_ASSERT_EQ(1, edit.prepare("abc", 2, 1));
    auto &state = edit.state;
    char *buffer = static_cast<char *>(cma_malloc(4));
    FT_ASSERT(buffer != ft_nullptr);
    std::memcpy(buffer, "abc", 4);
    state.buffer = buffer;
    state.buffer_size = 4;
    FT_ASSERT(owns_slot(control, state.mutex));
    FT_ASSERT(state.mutex->_native_mutex != ft_nullptr);
    const auto address = reinterpret_cast<uintptr_t>(state.mutex->_native_mutex);
    const auto previous = pt_recursive_mutex_released_for_test;
    release_count = 0;
    pt_recursive_mutex_released_for_test = observe_release;
    rl_state_teardown_thread_safety(&state);
    pt_recursive_mutex_released_for_test = previous;
    FT_ASSERT_EQ(1, release_count);
    FT_ASSERT_EQ(address, released_address);
    FT_ASSERT(state.mutex == ft_nullptr);
    FT_ASSERT_EQ(1U, control.allocation_slots);
    FT_ASSERT(owns_slot(control, buffer));
    FT_ASSERT(state.buffer == buffer);
    FT_ASSERT_EQ(0, std::strcmp("abc", state.buffer));
    FT_ASSERT_EQ(2, state.position);
    FT_ASSERT_EQ(2, state.display_pos);
    FT_ASSERT_EQ(1, state.history_index);
    cma_free(buffer);
    state.buffer = ft_nullptr;
    FT_ASSERT_EQ(0U, control.allocation_slots);
    return (1);
}

// RLSF-20
FT_TEST(test_readline_state_resize_missing_owner)
{
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    int32_t capacity = 7;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_resize_buffer(ft_nullptr, &capacity, 8));
    FT_ASSERT_EQ(7, capacity);
    FT_ASSERT_EQ(0U, control.allocation_attempts);
    FT_ASSERT_EQ(0U, control.reallocation_attempts);
    return (1);
}

// RLSF-21
FT_TEST(test_readline_state_resize_missing_capacity)
{
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    char *buffer = static_cast<char *>(cma_malloc(4));
    FT_ASSERT(buffer != ft_nullptr);
    std::memcpy(buffer, "abc", 4);
    char *original = buffer;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_resize_buffer(&buffer, ft_nullptr, 8));
    FT_ASSERT(original == buffer);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "abc", 4));
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(0U, control.reallocation_attempts);
    FT_ASSERT_EQ(1U, control.allocation_slots);
    cma_free(buffer);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    return (1);
}

// RLSF-22
FT_TEST(test_readline_state_resize_zero)
{
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    char *buffer = static_cast<char *>(cma_malloc(4));
    FT_ASSERT(buffer != ft_nullptr);
    std::memcpy(buffer, "abc", 4);
    int32_t capacity = 4;
    char *original = buffer;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_resize_buffer(&buffer, &capacity, 0));
    FT_ASSERT(original == buffer);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "abc", 4));
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(0U, control.reallocation_attempts);
    FT_ASSERT_EQ(1U, control.allocation_slots);
    FT_ASSERT_EQ(4, capacity);
    cma_free(buffer);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    return (1);
}

// RLSF-23
FT_TEST(test_readline_state_resize_from_null)
{
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    char *buffer = ft_nullptr;
    int32_t capacity = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_resize_buffer(&buffer, &capacity, 8));
    FT_ASSERT_EQ(8, capacity);
    FT_ASSERT_EQ(1U, control.allocation_slots);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(0U, control.reallocation_attempts);
    FT_ASSERT_EQ(8U, control.allocations[0].size);
    FT_ASSERT(owns_slot(control, buffer));
    int32_t index = 0;
    while (index < 8)
    {
        FT_ASSERT_EQ(0, buffer[index]);
        ++index;
    }
    cma_free(buffer);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    return (1);
}

// RLSF-24
FT_TEST(test_readline_state_resize_grow)
{
    allocation_scope allocator;
    FT_ASSERT_EQ(1, allocator.begin());
    auto &control = allocator.control;
    char *buffer = static_cast<char *>(cma_malloc(4));
    FT_ASSERT(buffer != ft_nullptr);
    std::memcpy(buffer, "abc", 4);
    int32_t capacity = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_resize_buffer(&buffer, &capacity, 8));
    FT_ASSERT_EQ(8, capacity);
    FT_ASSERT_EQ(1U, control.allocation_slots);
    FT_ASSERT_EQ(1U, control.reallocation_attempts);
    FT_ASSERT_EQ(8U, control.allocations[0].size);
    FT_ASSERT(owns_slot(control, buffer));
    FT_ASSERT_EQ(0, std::memcmp(buffer, "abc", 4));
    int32_t index = 4;
    while (index < 8)
    {
        FT_ASSERT_EQ(0, buffer[index]);
        ++index;
    }
    cma_free(buffer);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    return (1);
}

// RDL-M01
FT_TEST(test_readline_state_native_mutex_failure)
{
    redirected_input input;
    FT_ASSERT_EQ(1, input.begin());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto failed = rl_initialize_state(&input.state);
    const auto pending = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failed);
    FT_ASSERT_EQ(FT_FALSE, pending);
    FT_ASSERT(input.state.mutex == ft_nullptr);
    FT_ASSERT(input.state.buffer == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_initialize_state(&input.state));
    FT_ASSERT(input.state.mutex != ft_nullptr);
    FT_ASSERT(input.state.buffer != ft_nullptr);
    return (1);
}

// RDL-M02
FT_TEST(test_readline_state_initial_buffer_denied)
{
    redirected_input input;
    FT_ASSERT_EQ(1, input.begin());
    auto &state = input.state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_prepare_thread_safety(&state));
    auto *wrapper = state.mutex;
    auto *native = wrapper->_native_mutex;
    cma_set_alloc_limit(INITIAL_BUFFER_SIZE - 1U);
    const auto failed = rl_initialize_state(&state);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failed);
    FT_ASSERT(state.mutex == wrapper);
    FT_ASSERT(state.mutex->_native_mutex == native);
    FT_ASSERT(state.buffer == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_initialize_state(&state));
    FT_ASSERT(state.mutex == wrapper);
    FT_ASSERT(state.buffer != ft_nullptr);
    FT_ASSERT_EQ(INITIAL_BUFFER_SIZE, state.buffer_size);
    return (1);
}

// RDL-M03
FT_TEST(test_readline_state_insert_null_state)
{
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_insert_text(ft_nullptr, "x"));
    return (1);
}

// RDL-M04
FT_TEST(test_readline_state_insert_null_text)
{
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_insert_text(&state, ft_nullptr));
    FT_ASSERT_EQ(1, editor.unchanged());
    return (1);
}

// RDL-M05
FT_TEST(test_readline_state_empty_insert)
{
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_insert_text(&state, ""));
    FT_ASSERT_EQ(1, editor.unchanged());
    return (1);
}

// RDL-M06
FT_TEST(test_readline_state_delete_null_state)
{
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_delete_previous_grapheme(ft_nullptr));
    return (1);
}

// RDL-M07
FT_TEST(test_readline_state_set_cursor_null_state)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_state_set_cursor(ft_nullptr, 0));
    return (1);
}

// RDL-M08
FT_TEST(test_readline_state_negative_cursor)
{
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, rl_state_set_cursor(&state, -1));
    FT_ASSERT_EQ(1, editor.unchanged());
    return (1);
}

// RDL-M09a
FT_TEST(test_readline_state_cursor_null_state)
{
    int32_t out = 72;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_get_cursor(ft_nullptr, &out));
    FT_ASSERT_EQ(72, out);
    return (1);
}

// RDL-M09b
FT_TEST(test_readline_state_cursor_null_output)
{
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_get_cursor(&state, ft_nullptr));
    FT_ASSERT_EQ(1, editor.unchanged());
    return (1);
}

// RDL-M10a
FT_TEST(test_readline_state_buffer_null_state)
{
    const char *sentinel = "unchanged";
    const char *out = sentinel;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_get_buffer(ft_nullptr, &out));
    FT_ASSERT(out == sentinel);
    return (1);
}

// RDL-M10b
FT_TEST(test_readline_state_buffer_null_output)
{
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_get_buffer(&state, ft_nullptr));
    FT_ASSERT_EQ(1, editor.unchanged());
    return (1);
}

// RDL-M12
FT_TEST(test_readline_state_refresh_success)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_state_refresh_display(&state, "> "));
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT(std::strstr(script.output, "> abc\033[1D") != ft_nullptr);
    return (1);
}

// RDL-M13a
FT_TEST(test_readline_state_refresh_null_state)
{
    input_script script("");
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_refresh_display(ft_nullptr, "> "));
    FT_ASSERT_EQ(0U, script.used);
    return (1);
}

// RDL-M13b
FT_TEST(test_readline_state_refresh_null_prompt)
{
    input_script script("");
    checked_editor editor;
    FT_ASSERT_EQ(1, editor.prepare());
    auto &state = editor.state;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_state_refresh_display(&state, ft_nullptr));
    FT_ASSERT_EQ(1, editor.unchanged());
    FT_ASSERT_EQ(0U, script.used);
    return (1);
}
