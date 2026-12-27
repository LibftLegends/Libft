#pragma once
#include "test_cma_failure_injection.hpp"
#include "test_readline_registry.hpp"
#include "../test_internal.hpp"
#include "../../Modules/ReadLine/readline_internal.hpp"
#include "../../Modules/ReadLine/readline.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <cerrno>
#include <cstdio>
#include <cstring>

namespace
{
struct input_script;
thread_local input_script *active_script;

struct input_script
{
    const char *input;
    ft_size_t offset = 0;
    ft_size_t limit = 1;
    ft_bool fail = FT_FALSE;
    int32_t calls = 0;
    ft_size_t requests[32]{};
    char output[2048]{};
    ft_size_t used = 0;
    int32_t columns = -1;
    int32_t cursor = -1;
    char before_backspace[16]{};
    ft_bool drawn_before_backspace = FT_FALSE;
    t_su_read_syscall_hook previous = g_su_read_for_test;
    decltype(g_rl_before_key) old_observer = g_rl_before_key;
    char *saved[MAX_HISTORY]{};
    int32_t saved_count = history_count;
    char *accepted = ft_nullptr;

    static int32_t read_bytes(int32_t fd, void *target, ft_size_t size,
        int64_t *bytes, int32_t *system_error)
    {
        auto &script = *active_script;
        *system_error = 0;
        *bytes = 0;
        if (fd != STDIN_FILENO || script.calls >= 32 || size == 0U)
            return (FT_ERR_INVALID_ARGUMENT);
        script.requests[script.calls++] = size;
        if (!script.input[script.offset] && script.fail)
        {
            *bytes = -1;
            *system_error = EBADF;
            return (FT_ERR_INVALID_HANDLE);
        }
        ft_size_t count = 0;
        while (count < size && count < script.limit && script.input[script.offset])
            static_cast<char *>(target)[count++] = script.input[script.offset++];
        *bytes = static_cast<int64_t>(count);
        return (FT_ERR_SUCCESS);
    }

    static int64_t capture(int32_t fd, const void *data, ft_size_t size)
    {
        auto &script = *active_script;
        if (fd != STDOUT_FILENO || size >= sizeof(script.output) - script.used)
            return (-1);
        std::memcpy(script.output + script.used, data, size);
        script.used += size;
        script.output[script.used] = 0;
        return (static_cast<int64_t>(size));
    }

    static void before_key(const readline_state_t &state, int32_t key)
    {
        auto &script = *active_script;
        if (key == '\n')
        {
            script.columns = state.prev_display_columns;
            script.cursor = state.display_pos;
        }
        if (key == '\b' && std::strlen(state.buffer) < sizeof(script.before_backspace))
        {
            std::strcpy(script.before_backspace, state.buffer);
            script.drawn_before_backspace = std::strstr(script.output, "> e\xCC\x81") != ft_nullptr;
        }
    }

    explicit input_script(const char *text) : input(text)
    {
        std::memcpy(saved, history, sizeof(saved));
        std::memset(history, 0, sizeof(saved));
        history_count = 0;
        active_script = this;
        g_su_read_for_test = read_bytes;
        g_rl_before_key = before_key;
        su_set_write_syscall_hook(capture);
    }

    ~input_script()
    {
        su_reset_write_syscall_hook();
        g_su_read_for_test = previous;
        g_rl_before_key = old_observer;
        active_script = ft_nullptr;
        cma_free(accepted);
        rl_clear_history();
        std::memcpy(history, saved, sizeof(saved));
        history_count = saved_count;
    }

    int32_t session()
    {
        if (rl_history_enable_auto_save(FT_FALSE) != FT_ERR_SUCCESS)
            return (0);
        FILE *redirect = std::tmpfile();
        if (redirect == ft_nullptr)
            return (0);
        const int32_t backup = dup(STDIN_FILENO);
        int32_t restored = 0;
        if (backup >= 0)
        {
            if (dup2(fileno(redirect), STDIN_FILENO) >= 0)
            {
                accepted = rl_readline("> ");
                restored = dup2(backup, STDIN_FILENO) >= 0;
            }
            close(backup);
        }
        std::fclose(redirect);
        return (restored);
    }
};

struct edit_state
{
    readline_state_t state;
    char line[64]{};

    int32_t prepare(const char *text, int32_t position, int32_t index)
    {
        if (rl_state_prepare_thread_safety(&state) != FT_ERR_SUCCESS)
            return (0);
        if (std::strlen(text) >= sizeof(line))
            return (0);
        std::strcpy(line, text);
        state.buffer = line;
        state.buffer_size = sizeof(line);
        state.position = position;
        state.history_index = index;
        return (rl_update_display_metrics(&state) == FT_ERR_SUCCESS);
    }

    ~edit_state()
    {
        state.buffer = ft_nullptr;
        rl_state_teardown_thread_safety(&state);
        rl_completion_reset_dynamic_matches();
    }
};

struct allocation_scope
{
    test_cma_failure_controller control{};
    int32_t begin()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }
    ~allocation_scope()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};

}
