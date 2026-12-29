#if defined(_WIN32)

#include "../../../Modules/DUMB/render_window.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <cstring>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

struct window_search
{
    const char *title;
    HWND handle;
};

static BOOL CALLBACK find_window_by_title(HWND handle, LPARAM parameter)
{
    window_search *search = reinterpret_cast<window_search *>(parameter);
    char title[64];
    if (GetWindowTextA(handle, title, sizeof(title)) != 0
        && lstrcmpA(title, search->title) == 0)
    {
        search->handle = handle;
        return (FALSE);
    }
    return (TRUE);
}

static ft_bool post_click(HWND handle, int32_t x, int32_t y)
{
    return (PostMessageA(handle, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(x, y)) != 0
        && PostMessageA(handle, WM_LBUTTONUP, 0, MAKELPARAM(x, y)) != 0);
}

static ft_bool check_clicks(ft_render_window &window, HWND handle, ft_bool events_only)
{
    RECT client = {};
    ft_render_click click = {};

    if (!GetClientRect(handle, &client) || client.right < 2 || client.bottom < 2
        || !post_click(handle, -1, 0) || !post_click(handle, 0, -1)
        || !post_click(handle, client.right, 0) || !post_click(handle, 0, client.bottom)
        || window.poll_events(click) != FT_ERR_SUCCESS || click.pressed)
        return (FT_FALSE);
    const int32_t x = client.right - 1;
    const int32_t y = client.bottom - 1;

    if (!post_click(handle, x, y) || !post_click(handle, 0, 0)
        || window.poll_events(click) != FT_ERR_SUCCESS || !click.pressed
        || click.x != x * window.framebuffer().width / client.right
        || click.y != y * window.framebuffer().height / client.bottom
        || window.poll_events(click) != FT_ERR_SUCCESS || click.pressed)
        return (FT_FALSE);
    return (events_only || window.present() == FT_ERR_SUCCESS);
}

static ft_bool check_independent_polls(ft_render_window &first, HWND first_handle,
    ft_render_window &second, HWND second_handle)
{
    ft_render_click click = {};

    return (post_click(second_handle, 0, 0) && post_click(first_handle, 32, 32)
        && first.poll_events(click) == FT_ERR_SUCCESS && click.pressed
        && click.x > 0 && click.y > 0
        && second.poll_events(click) == FT_ERR_SUCCESS && click.pressed
        && click.x == 0 && click.y == 0
        && first.poll_events(click) == FT_ERR_SUCCESS && !click.pressed
        && second.poll_events(click) == FT_ERR_SUCCESS && !click.pressed);
}

static ft_bool check_modes(ft_render_window &window, HWND handle, ft_bool events_only)
{
    RECT before = {};
    RECT fullscreen = {};
    RECT after = {};
    MONITORINFO monitor = {};

    monitor.cbSize = sizeof(monitor);
    if (!SetWindowPos(handle, NULL, 0, 0, 523, 389, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE)
        || !GetWindowRect(handle, &before) || !check_clicks(window, handle, events_only)
        || !GetMonitorInfoA(MonitorFromWindow(handle, MONITOR_DEFAULTTONEAREST), &monitor)
        || window.set_fullscreen(FT_TRUE) != FT_ERR_SUCCESS
        || window.set_fullscreen(FT_TRUE) != FT_ERR_SUCCESS
        || !GetWindowRect(handle, &fullscreen) || !EqualRect(&fullscreen, &monitor.rcMonitor)
        || !check_clicks(window, handle, events_only) || window.set_fullscreen(FT_FALSE) != FT_ERR_SUCCESS
        || window.set_fullscreen(FT_FALSE) != FT_ERR_SUCCESS
        || !GetWindowRect(handle, &after) || !EqualRect(&after, &before))
        return (FT_FALSE);
    return (check_clicks(window, handle, events_only));
}

static int32_t check_windows(ft_bool events_only)
{
    constexpr int32_t FRAME_COUNT = 1000;
    constexpr uint32_t CLEAR_COLOR = 0x00336699;
    const ft_render_window_desc first_description = {
        640, 480, "Libft Win32 lifecycle first", FT_RENDER_WINDOW_FLAG_RESIZABLE
    };
    const ft_render_window_desc second_description = {
        320, 240, "Libft Win32 lifecycle second", FT_RENDER_WINDOW_FLAG_NONE
    };
    ft_render_window first;
    ft_render_window second;
    ft_render_window moved;
    if (first.initialize() != FT_ERR_SUCCESS
        || second.initialize() != FT_ERR_SUCCESS
        || first.initialize(first_description) != FT_ERR_SUCCESS
        || second.initialize(second_description) != FT_ERR_SUCCESS
        || moved.initialize() != FT_ERR_SUCCESS
        || first.clear(CLEAR_COLOR) != FT_ERR_SUCCESS)
        return (1);
    uint32_t *pixels = first.framebuffer().pixels;
    uint8_t *depth_values = first.depth_buffer().values;
    if (moved.move(first) != FT_ERR_SUCCESS
        || moved.framebuffer().pixels != pixels
        || moved.depth_buffer().values != depth_values
        || moved.framebuffer().pixels[0] != CLEAR_COLOR)
        return (2);

    window_search first_search = { first_description.title, NULL };
    window_search second_search = { second_description.title, NULL };
    EnumThreadWindows(GetCurrentThreadId(), find_window_by_title,
        reinterpret_cast<LPARAM>(&first_search));
    EnumThreadWindows(GetCurrentThreadId(), find_window_by_title,
        reinterpret_cast<LPARAM>(&second_search));
    HWND first_handle = first_search.handle;
    HWND second_handle = second_search.handle;
    if (first_handle == NULL || second_handle == NULL)
        return (3);

    if (!events_only)
    {
        const auto start = std::chrono::steady_clock::now();
        int32_t frame_index = 0;
        while (frame_index < FRAME_COUNT)
        {
            const int32_t result = moved.present();

            if (result != FT_ERR_SUCCESS)
            {
                std::fprintf(stderr, "Frame %d failed with %d, Win32 %" PRIu32 "\n",
                    frame_index, result, static_cast<uint32_t>(GetLastError()));
                return (4);
            }
            ++frame_index;
        }
        const std::chrono::duration<double, std::micro> elapsed =
            std::chrono::steady_clock::now() - start;
        std::printf("%.3f us/present\n", elapsed.count() / FRAME_COUNT);
    }
    if (!check_modes(moved, first_handle, events_only))
        return (11);
    if (!check_independent_polls(moved, first_handle, second, second_handle))
        return (12);
    if (!check_independent_polls(second, second_handle, moved, first_handle))
        return (13);
    if (!post_click(second_handle, 0, 0) || moved.poll_events() != FT_ERR_SUCCESS)
        return (19);
    ft_render_click queued = {};

    if (second.poll_events(queued) != FT_ERR_SUCCESS || !queued.pressed)
        return (20);
    if (PostMessageA(first_handle, WM_CLOSE, 0, 0) == 0
        || second.poll_events() != FT_ERR_SUCCESS || second.should_close() != FT_FALSE
        || moved.poll_events() != FT_ERR_SUCCESS || moved.should_close() != FT_TRUE
        || moved.poll_events() != FT_ERR_SUCCESS || moved.should_close() != FT_TRUE
        || IsWindowVisible(first_handle) != 0)
        return (5);
    moved.shutdown();
    if (IsWindow(first_handle) != 0
        || second.poll_events() != FT_ERR_SUCCESS || second.should_close() != FT_FALSE
        || (!events_only && second.present() != FT_ERR_SUCCESS))
        return (6);
    second.shutdown();
    if (IsWindow(second_handle) != 0)
        return (7);

    if (moved.initialize(first_description) != FT_ERR_SUCCESS
        || moved.poll_events() != FT_ERR_SUCCESS || moved.should_close() != FT_FALSE
        || (!events_only && moved.present() != FT_ERR_SUCCESS))
        return (8);
    moved.shutdown();
    return (0);
}

static int32_t run_isolated(char *desktop_name, ft_bool events_only)
{
    char executable[MAX_PATH] = {};
    char command[160] = {};
    STARTUPINFOA startup = {};
    PROCESS_INFORMATION process = {};
    DWORD result = 0;
    const DWORD length = GetModuleFileNameA(NULL, executable, MAX_PATH);

    if (length == 0 || length >= MAX_PATH)
        return (14);
    startup.cb = sizeof(startup);
    startup.lpDesktop = desktop_name;
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    startup.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    startup.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    const char *mode = "";

    if (events_only)
        mode = " --events-only";
    std::snprintf(command, sizeof(command), "check_windows --worker %s%s", desktop_name, mode);
    if (!CreateProcessA(executable, command, NULL, NULL, TRUE, 0,
        NULL, NULL, &startup, &process))
        return (15);
    CloseHandle(process.hThread);
    if (WaitForSingleObject(process.hProcess, INFINITE) != WAIT_OBJECT_0
        || !GetExitCodeProcess(process.hProcess, &result))
        result = 16;
    CloseHandle(process.hProcess);
    return (static_cast<int32_t>(result));
}

int main(int count, char **arguments)
{
    char desktop_name[64] = {};
    const ft_bool events_only = count > 1 && std::strcmp(arguments[count - 1], "--events-only") == 0;

    if (count >= 3 && std::strcmp(arguments[1], "--worker") == 0)
    {
        DWORD needed = 0;

        if (!GetUserObjectInformationA(GetThreadDesktop(GetCurrentThreadId()), UOI_NAME,
            desktop_name, sizeof(desktop_name), &needed)
            || std::strncmp(desktop_name, "LibftDumb-", 10) != 0
            || std::strcmp(desktop_name, arguments[2]) != 0)
            return (17);
        return (check_windows(events_only));
    }
    if (count != 1 && (count != 2 || !events_only))
        return (18);
    std::snprintf(desktop_name, sizeof(desktop_name), "LibftDumb-%" PRIu32,
        static_cast<uint32_t>(GetCurrentProcessId()));
    HDESK private_desktop = CreateDesktopA(desktop_name, NULL, NULL, 0, GENERIC_ALL, NULL);

    if (private_desktop == NULL)
    {
        std::fprintf(stderr, "CreateDesktopA failed: %" PRIu32 "\n",
            static_cast<uint32_t>(GetLastError()));
        return (9);
    }
    // A window can initialize helper threads that keep the desktop busy.
    const int32_t status = run_isolated(desktop_name, events_only);

    if (!CloseDesktop(private_desktop))
    {
        std::fprintf(stderr, "CloseDesktop failed: %" PRIu32 "\n",
            static_cast<uint32_t>(GetLastError()));
        if (status == 0)
            return (10);
    }
    if (status != 0)
        std::fprintf(stderr, "Win32 window lifecycle check failed at step %d\n", status);
    return (status);
}

#else

int main()
{
    return (0);
}

#endif
