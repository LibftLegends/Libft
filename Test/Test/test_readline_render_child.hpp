#pragma once
#include "test_cmp_terminal_width_fixture.hpp"
#include "test_readline_fixture.hpp"

namespace readline_redraw
{
struct trace
{
    inline static thread_local trace *active = ft_nullptr;
    char attempts[512]{};
    ft_size_t used = 0;
    int32_t calls = 0;
    int32_t reject = 0;
    int32_t denied = 0;
    ft_bool valid = FT_TRUE;

    static int64_t write_bytes(int32_t fd, const void *data, ft_size_t size)
    {
        auto &events = *active;
        if (fd != STDOUT_FILENO || size >= sizeof(events.attempts) - events.used)
        {
            events.valid = FT_FALSE;
            errno = EBADF;
            return (-1);
        }
        std::memcpy(events.attempts + events.used, data, size);
        events.used += size;
        ++events.calls;
        if (events.calls == events.reject)
        {
            ++events.denied;
            errno = EBADF;
            return (-1);
        }
        return (static_cast<int64_t>(size));
    }
};

static int32_t invoke(int32_t id, readline_state_t &state)
{
    if (id == 1)
        return (rl_clear_line_columns(ft_nullptr, 0));
    if (id == 3 || id == 5 || id == 6)
        return (rl_clear_line_columns("> ", 7));
    if (id <= 7)
        return (rl_clear_line_columns("> ", 3));
    if (id == 8)
        return (rl_clear_line("> ", "abc"));
    if (id <= 11 || id == 27)
        return (rl_state_refresh_display(&state, "> "));
    if (id <= 14)
        return (rl_handle_printable_char(&state, 'X', "> "));
    if (id <= 17 || id == 28)
        return (rl_handle_backspace(&state, "> "));
    if (id <= 20 || id == 29)
        return (rl_handle_tab_completion(&state, "> "));
    if (id <= 25)
        return (rl_handle_escape_sequence(&state, "> "));
    return (rl_handle_reverse_history_search_key(&state, "> ", ft_nullptr));
}

static int32_t run(int32_t id)
{
    const char *keys = "";
    if (id == 21)
        keys = "[D";
    else if (id == 22)
        keys = "[C";
    else if (id == 23)
        keys = "[A";
    else if (id == 24 || id == 25)
        keys = "[B";
    else if (id == 26)
        keys = "a\n";
    input_script input(keys);
    edit_state edit;
    auto &state = edit.state;
    const char *initial = "abc";
    int32_t cursor = 2;
    int32_t index = 1;
    if (id >= 15 && id <= 17)
    {
        initial = "ae\xCC\x81" "c";
        cursor = 4;
    }
    if (id == 25)
        index = 0;
    if (id >= 23 && id <= 25)
    {
        rl_update_history("old");
        rl_update_history("new");
        if (history_count != 2)
            return (10);
    }
    if (id == 27)
    {
        initial = "abcde";
        cursor = 5;
    }
    if (id == 28)
    {
        initial = "abcde\xE4\xB8\xAD";
        cursor = 8;
    }
    if (id == 29)
    {
        initial = "abcdefg";
        cursor = 7;
    }
    if (!edit.prepare(initial, cursor, index))
        return (11);
    if (id == 27)
        state.prev_display_columns = 7;
    char shorter[] = "abc";
    char longer[] = "abcdefg";
    if ((id >= 18 && id <= 20) || id == 29)
    {
        state.in_completion_mode = 1;
        state.current_match_count = 2;
        state.current_matches[0] = shorter;
        state.current_matches[1] = longer;
        state.word_start = 0;
    }
    allocation_scope allocator;
    if (id == 26 && !allocator.begin())
        return (12);
    trace events;
    if (id >= 4 && id <= 6)
        events.reject = id - 3;
    if (id == 7)
        events.reject = 3;
    if (id == 8)
        events.reject = 2;
    if (id >= 9 && id <= 20)
    {
        const int32_t checkpoints[] = {2, 4, 5};
        events.reject = checkpoints[(id - 9) % 3];
    }
    if (id >= 21 && id <= 26)
        events.reject = 2;
    int32_t status;
    {
        width_probe terminal;
        terminal.width = 80;
        if (id == 3 || id == 5 || id == 6 || id >= 27)
            terminal.width = 4;
        trace::active = &events;
        su_set_write_syscall_hook(trace::write_bytes);
        status = invoke(id, state);
        su_reset_write_syscall_hook();
        trace::active = ft_nullptr;
        if (!terminal.valid)
            return (13);
    }
    g_su_read_for_test = input.previous;
    if (!events.valid || state.mutex->_lock_depth.load())
        return (14);
    if (id == 1)
    {
        if (status != FT_ERR_INVALID_ARGUMENT || events.calls)
            return (15);
        return (0);
    }
    const char *single = "\r\033[2K\r";
    const char *wrapped = "\r\033[2K\033[A\033[2K\033[A\033[2K\r";
    if (id == 2 || id == 3)
    {
        const char *expected = single;
        if (id == 3)
            expected = wrapped;
        if (status != FT_ERR_SUCCESS || std::strcmp(events.attempts, expected))
            return (16);
        return (0);
    }
    if (id >= 27)
    {
        const char *text = "abcde";
        int32_t expected = 5;
        if (id == 29)
        {
            text = "abc";
            expected = 3;
            if (state.current_match_index != 1 || state.current_match_count != 2
                || !state.in_completion_mode)
                return (17);
        }
        char payload[128];
        std::snprintf(payload, sizeof(payload), "%s> %s", wrapped, text);
        if (status != FT_ERR_SUCCESS || std::strcmp(events.attempts, payload))
            return (18);
        if (std::strcmp(state.buffer, text) || state.position != expected
            || state.display_pos != expected || state.prev_display_columns != expected
            || state.prev_buffer_length != expected)
            return (19);
        return (0);
    }
    if (events.denied != 1)
        return (20);
    if (status != FT_ERR_INTERNAL)
        return (21);
    if (events.calls != events.reject)
        return (22);
    const char *text = "abc";
    if (id >= 12 && id <= 14)
    {
        text = "abXc";
        cursor = 3;
    }
    if (id >= 15 && id <= 17)
    {
        text = "ac";
        cursor = 1;
    }
    if (id >= 18 && id <= 20)
    {
        text = "abcc";
        cursor = 3;
        if (!state.in_completion_mode || state.current_match_index != 0)
            return (23);
    }
    if (id == 21)
        cursor = 1;
    if (id == 22)
        cursor = 3;
    if (id >= 9 && (std::strcmp(state.buffer, text)
        || state.position != cursor || state.history_index != index))
        return (24);
    if (id >= 21 && id <= 25 && input.offset != 2U)
        return (25);
    if (id == 26 && (input.calls || allocator.control.allocation_slots))
        return (26);
    const char *expected = "\r\033[2K";
    char payload[128];
    if (id == 4)
        expected = "\r";
    else if (id == 6)
        expected = "\r\033[2K\033[A";
    else if (id == 7)
        expected = single;
    else if (events.reject >= 4)
    {
        const char *move = "";
        if (events.reject == 5)
            move = "\033[1D";
        std::snprintf(payload, sizeof(payload), "%s> %s%s", single, text, move);
        expected = payload;
    }
    if (std::strcmp(expected, events.attempts))
        return (27);
    return (0);
}
}
