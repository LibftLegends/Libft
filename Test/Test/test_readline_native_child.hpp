#pragma once
#ifdef _WIN32
#include "test_readline_fixture.hpp"
#include "test_cmp_terminal_width_fixture.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

namespace readline_native
{
struct console
{
    static constexpr DWORD initial = ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT | ENABLE_PROCESSED_INPUT;
    inline static thread_local console *active = ft_nullptr;
    cmp_terminal_native_calls saved = g_cmp_terminal_native;
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    decltype(pt_recursive_mutex_released_for_test) old_release = pt_recursive_mutex_released_for_test;
    readline_state_t *owner = ft_nullptr;
    int32_t id = 0;
    int32_t step = 0;
    int32_t buffers = 0;
    int32_t releases = 0;
    uintptr_t native = 0;
    ft_bool valid = FT_TRUE;
    DWORD mode = initial;

    static HANDLE WINAPI handle(DWORD channel)
    {
        if (channel == STD_OUTPUT_HANDLE)
            return (active);
        active->valid = active->valid && channel == STD_INPUT_HANDLE
            && (active->step == 0 || active->step == 3);
        ++active->step;
        return (active);
    }

    static BOOL WINAPI width(HANDLE output, PCONSOLE_SCREEN_BUFFER_INFO info)
    {
        active->valid = active->valid && output == active;
        *info = {};
        info->srWindow.Right = 79;
        return (TRUE);
    }

    static BOOL WINAPI get(HANDLE input, DWORD *mode_out)
    {
        active->valid = active->valid && input == active && active->step == 1;
        active->step = 2;
        *mode_out = active->mode;
        return (TRUE);
    }

    static BOOL WINAPI set(HANDLE input, DWORD value)
    {
        auto &probe = *active;
        probe.valid = probe.valid && input == active;
        if (probe.step == 2)
        {
            probe.valid = probe.valid && value == ENABLE_PROCESSED_INPUT;
            probe.step = 3;
            if (probe.id <= 7)
            {
                if (!probe.owner->mutex)
                {
                    probe.valid = FT_FALSE;
                    return (FALSE);
                }
                probe.native = reinterpret_cast<uintptr_t>(probe.owner->mutex->_native_mutex);
            }
            if (probe.id <= 2)
            {
                SetLastError(ERROR_ACCESS_DENIED);
                return (FALSE);
            }
            if (probe.id == 3 || probe.id == 4)
                pt_recursive_mutex_fail_lock_for_test = probe.owner->mutex;
        }
        else
        {
            probe.valid = probe.valid && probe.step == 4 && value == initial;
            probe.step = 5;
        }
        probe.mode = value;
        return (TRUE);
    }

    static void *allocate(ft_size_t size, void *data)
    {
        auto *controller = static_cast<test_cma_failure_controller *>(data);
        if (size == INITIAL_BUFFER_SIZE && active->id <= 7)
        {
            ++active->buffers;
            active->valid = active->valid && active->step == 3;
            if (active->id == 5)
                (void)test_cma_failure_controller_fail_next(*controller, TEST_CMA_FAILURE_ALLOCATE);
        }
        return (controller->hooks.allocate(size, data));
    }

    static void released(uintptr_t address)
    {
        if (active->native == address)
            ++active->releases;
    }

    console(int32_t number, readline_state_t *state) : owner(state), id(number)
    {
        active = this;
        g_cmp_terminal_native.call_GetStdHandle = handle;
        g_cmp_terminal_native.call_GetConsoleMode = get;
        g_cmp_terminal_native.call_SetConsoleMode = set;
        g_cmp_terminal_native.call_GetConsoleScreenBufferInfo = width;
        pt_recursive_mutex_released_for_test = released;
    }

    void reset()
    {
        pt_recursive_mutex_fail_lock_for_test = previous;
        pt_recursive_mutex_released_for_test = old_release;
        g_cmp_terminal_native = saved;
        active = ft_nullptr;
    }

    ~console()
    {
        reset();
    }
};

static int32_t unused_key(readline_state_t *, const char *, void *)
{
    return (FT_ERR_SUCCESS);
}

static int32_t run(int32_t id)
{
    if (rl_history_enable_auto_save(FT_FALSE) != FT_ERR_SUCCESS)
        return (10);
    if (id == 6 || id == 7)
    {
        int32_t key = 100;
        while (key < 164)
        {
            if (rl_bind_key(key, unused_key, ft_nullptr) != FT_ERR_SUCCESS)
                return (11);
            ++key;
        }
    }
    allocation_scope allocator;
    input_script input("a\n");
    if (id == 8 || id == 9)
        input.input = "";
    input.fail = id == 9;
    if (!allocator.begin())
        return (12);
    auto &control = allocator.control;
    edit_state edit;
    auto &state = edit.state;
    const ft_bool prebuilt = id == 2 || id == 4 || id == 7;
    if (prebuilt)
    {
        if (rl_state_prepare_thread_safety(&state) != FT_ERR_SUCCESS)
            return (13);
        state.buffer_size = INITIAL_BUFFER_SIZE + 32;
        state.buffer = static_cast<char *>(cma_malloc(static_cast<ft_size_t>(state.buffer_size)));
        if (!state.buffer)
            return (14);
        std::strcpy(state.buffer, "keep");
        state.position = 2;
    }
    char *original = state.buffer;
    auto *wrapper = state.mutex;
    const auto live = control.allocation_slots;
    console probe(id, &state);
    auto hooks = control.hooks;
    hooks.allocate = console::allocate;
    if (cma_set_backend(&hooks) != FT_ERR_SUCCESS)
        return (15);
    int32_t status = FT_ERR_SUCCESS;
    if (id <= 7)
        status = rl_initialize_state(&state);
    else
        input.accepted = rl_readline("> ");
    probe.reset();
    if (cma_set_backend(&control.hooks) != FT_ERR_SUCCESS)
        return (16);
    if (!probe.valid || probe.mode != console::initial
        || (id <= 2 && probe.step != 3) || (id > 2 && probe.step != 5))
        return (17);
    if (id <= 7)
    {
        int32_t expected = FT_ERR_INTERNAL;
        if (id <= 2)
            expected = FT_ERR_TERMINATED;
        else if (id <= 4)
            expected = FT_ERR_SYS_MUTEX_LOCK_FAILED;
        else if (id == 5)
            expected = FT_ERR_NO_MEMORY;
        if (status != expected || input.calls)
            return (18);
        if ((id <= 4 && probe.buffers) || (id >= 5 && probe.buffers != 1)
            || (id == 5 && control.denied_size != INITIAL_BUFFER_SIZE))
            return (19);
        if (state.mutex != wrapper || state.buffer != original || !probe.native
            || control.allocation_slots != live)
            return (20);
        if (prebuilt)
        {
            if (probe.releases || std::strcmp(state.buffer, "keep") || state.position != 2
                || reinterpret_cast<uintptr_t>(state.mutex->_native_mutex) != probe.native)
                return (21);
            cma_free(state.buffer);
            state.buffer = ft_nullptr;
            rl_state_teardown_thread_safety(&state);
        }
        else if (probe.releases != 1)
            return (22);
    }
    else if (id == 10)
    {
        if (input.calls != 2 || input.requests[0] != 1U || input.requests[1] != 1U
            || !input.accepted || std::strcmp(input.accepted, "a") || history_count != 1
            || input.accepted == history[0] || std::strcmp(history[0], "a"))
            return (23);
        cma_free(input.accepted);
        input.accepted = ft_nullptr;
        rl_clear_history();
    }
    else if (input.accepted || input.calls != 1 || input.requests[0] != 1U || history_count)
        return (24);
    if (control.allocation_slots)
        return (25);
    return (0);
}
}
#endif
