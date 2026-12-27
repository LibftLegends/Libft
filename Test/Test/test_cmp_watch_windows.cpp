#if defined(_WIN32)
#include "test_cmp_watch_fixture.hpp"

namespace
{
enum win_step
{
    fail_stop, fail_read_event, fail_issue, pending, stop_ready,
    wait_error, completion_error, empty_read, rearm_error
};

struct windows_watch : native_watch
{
    inline static thread_local windows_watch *active = ft_nullptr;
    win_step step;
    HANDLE directory = INVALID_HANDLE_VALUE;
    HANDLE stop = ft_nullptr;
    HANDLE ready = ft_nullptr;
    OVERLAPPED *operation = ft_nullptr;
    void *buffer = ft_nullptr;
    int32_t attempts = 0;
    int32_t waits = 0;

    static HANDLE WINAPI open_directory(LPCSTR path, DWORD access, DWORD share,
        LPSECURITY_ATTRIBUTES attributes, DWORD disposition, DWORD flags, HANDLE prototype)
    {
        windows_watch &p = *active;
        p.record("open");
        p.directory = CreateFileA(path, access, share, attributes, disposition, flags, prototype);
        p.valid = p.valid && p.directory != INVALID_HANDLE_VALUE && !std::strcmp(path, p.root);
        return (p.directory);
    }

    static HANDLE WINAPI create_event(LPSECURITY_ATTRIBUTES attributes, BOOL manual,
        BOOL initial, LPCWSTR name)
    {
        windows_watch &p = *active;
        const ft_bool first = !p.stop;
        if (first)
            p.record("stop");
        else
            p.record("ready");
        if ((first && p.step == fail_stop) || (!first && p.step == fail_read_event))
        {
            SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return (ft_nullptr);
        }
        HANDLE handle = CreateEventW(attributes, manual, initial, name);
        p.valid = p.valid && handle && manual && !initial;
        if (first)
            p.stop = handle;
        else
            p.ready = handle;
        return (handle);
    }

    static BOOL WINAPI issue(HANDLE directory_handle, LPVOID storage, DWORD capacity,
        BOOL, DWORD, LPDWORD, LPOVERLAPPED request, LPOVERLAPPED_COMPLETION_ROUTINE)
    {
        windows_watch &p = *active;
        p.record("issue");
        ++p.attempts;
        p.valid = p.valid && directory_handle == p.directory && request
            && request->hEvent == p.ready && storage && capacity >= 64U;
        p.operation = request;
        p.buffer = storage;
        if (p.step == fail_issue || (p.step == rearm_error && p.attempts == 2))
            SetLastError(ERROR_ACCESS_DENIED);
        else
            SetLastError(ERROR_IO_PENDING);
        return (FALSE);
    }

    static DWORD WINAPI wait(DWORD count, const HANDLE *events, BOOL all, DWORD timeout)
    {
        windows_watch &p = *active;
        p.record("wait");
        p.valid = p.valid && count == 2 && !all && timeout == INFINITE
            && events[0] == p.stop && events[1] == p.ready;
        if (++p.waits > 2 || p.step == wait_error)
        {
            SetLastError(ERROR_INVALID_HANDLE);
            return (WAIT_FAILED);
        }
        if (p.step == stop_ready)
        {
            cmp_file_watch_request_stop(p.context);
            p.valid = p.valid && WaitForSingleObject(p.stop, 0) == WAIT_OBJECT_0;
            return (WAIT_OBJECT_0);
        }
        return (WAIT_OBJECT_0 + 1);
    }

    static BOOL WINAPI cancel(HANDLE handle, LPOVERLAPPED request)
    {
        windows_watch &p = *active;
        p.record("cancel");
        p.valid = p.valid && handle == p.directory && request == p.operation;
        return (TRUE);
    }

    static BOOL WINAPI complete(HANDLE handle, LPOVERLAPPED request, LPDWORD bytes, BOOL block)
    {
        windows_watch &p = *active;
        p.valid = p.valid && handle == p.directory && request == p.operation && bytes;
        if (block)
        {
            p.record("drain");
            SetLastError(ERROR_OPERATION_ABORTED);
            return (FALSE);
        }
        p.record("complete");
        if (p.step == completion_error)
        {
            SetLastError(ERROR_INVALID_HANDLE);
            return (FALSE);
        }
        if (p.step == empty_read && p.attempts == 1)
        {
            *bytes = 0;
            return (TRUE);
        }
        const WCHAR name[] = L"leaf.bin";
        auto *entry = static_cast<FILE_NOTIFY_INFORMATION *>(p.buffer);
        entry->NextEntryOffset = 0;
        entry->Action = FILE_ACTION_ADDED;
        entry->FileNameLength = sizeof(name) - sizeof(WCHAR);
        std::memcpy(static_cast<char *>(p.buffer) + offsetof(FILE_NOTIFY_INFORMATION, FileName),
            name, entry->FileNameLength);
        *bytes = offsetof(FILE_NOTIFY_INFORMATION, FileName) + entry->FileNameLength;
        return (TRUE);
    }

    static BOOL WINAPI close_handle(HANDLE handle)
    {
        windows_watch &p = *active;
        if (p.waiting)
            p.valid = FT_FALSE;
        if (handle == p.directory)
        {
            p.record("close-dir");
            p.directory = INVALID_HANDLE_VALUE;
        }
        else if (handle == p.stop)
        {
            p.record("close-stop");
            p.stop = ft_nullptr;
        }
        else if (handle == p.ready)
        {
            p.record("close-ready");
            p.ready = ft_nullptr;
        }
        else
        {
            p.valid = FT_FALSE;
            return (FALSE);
        }
        const BOOL closed = CloseHandle(handle);
        p.valid = p.valid && closed;
        SetLastError(ERROR_INVALID_HANDLE);
        return (closed);
    }

    explicit windows_watch(win_step mode) : step(mode)
    {
        active = this;
        g_cmp_watch_native.call_CreateFileA = open_directory;
        g_cmp_watch_native.call_CreateEventW = create_event;
        g_cmp_watch_native.call_ReadDirectoryChangesW = issue;
        g_cmp_watch_native.call_WaitForMultipleObjects = wait;
        g_cmp_watch_native.call_CancelIoEx = cancel;
        g_cmp_watch_native.call_GetOverlappedResult = complete;
        g_cmp_watch_native.call_CloseHandle = close_handle;
    }

    ft_bool closed(const char *expected)
    {
        finish();
        return (sequence(expected) && directory == INVALID_HANDLE_VALUE && !stop && !ready);
    }

    ~windows_watch()
    {
        finish();
        if (directory != INVALID_HANDLE_VALUE)
            CloseHandle(directory);
        if (stop)
            CloseHandle(stop);
        if (ready)
            CloseHandle(ready);
        active = ft_nullptr;
    }
};
}

// CFW-01
FT_TEST(test_cmp_watch_win_fail_stop)
{
    windows_watch p(fail_stop);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.sequence("open stop close-dir"));
    FT_ASSERT(p.closed("open stop close-dir"));
    return (1);
}

// CFW-02
FT_TEST(test_cmp_watch_win_fail_read_event)
{
    windows_watch p(fail_read_event);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.sequence("open stop ready close-dir close-stop"));
    FT_ASSERT(p.closed("open stop ready close-dir close-stop"));
    return (1);
}

// CFW-03
FT_TEST(test_cmp_watch_win_fail_issue)
{
    windows_watch p(fail_issue);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.sequence("open stop ready issue close-dir close-stop close-ready"));
    FT_ASSERT(p.closed("open stop ready issue close-dir close-stop close-ready"));
    return (1);
}

// CFW-04
FT_TEST(test_cmp_watch_win_pending)
{
    windows_watch p(pending);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.receive());
    FT_ASSERT_EQ(FILE_WATCH_EVENT_CREATE, p.event.event_type);
    FT_ASSERT(p.event.has_name && std::strcmp(p.event.name, "leaf.bin") == 0);
    FT_ASSERT(p.closed("open stop ready issue wait complete close-dir close-stop close-ready"));
    return (1);
}

// CFW-05
FT_TEST(test_cmp_watch_win_stop_ready)
{
    windows_watch p(stop_ready);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(!p.receive());
    FT_ASSERT(p.untouched());
    FT_ASSERT(p.closed("open stop ready issue wait cancel drain close-dir close-stop close-ready"));
    return (1);
}

// CFW-06
FT_TEST(test_cmp_watch_win_wait_error)
{
    windows_watch p(wait_error);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(!p.receive());
    FT_ASSERT(p.untouched());
    FT_ASSERT(p.closed("open stop ready issue wait cancel drain close-dir close-stop close-ready"));
    return (1);
}

// CFW-07
FT_TEST(test_cmp_watch_win_completion_error)
{
    windows_watch p(completion_error);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(!p.receive());
    FT_ASSERT(p.untouched());
    FT_ASSERT(p.closed("open stop ready issue wait complete close-dir close-stop close-ready"));
    return (1);
}

// CFW-08
FT_TEST(test_cmp_watch_win_empty_read)
{
    windows_watch p(empty_read);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.receive());
    FT_ASSERT_EQ(FILE_WATCH_EVENT_CREATE, p.event.event_type);
    FT_ASSERT(p.event.has_name && std::strcmp(p.event.name, "leaf.bin") == 0);
    FT_ASSERT(p.closed("open stop ready issue wait complete issue wait complete close-dir close-stop close-ready"));
    return (1);
}

// CFW-09
FT_TEST(test_cmp_watch_win_rearm_error)
{
    windows_watch p(rearm_error);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.receive());
    FT_ASSERT_EQ(FILE_WATCH_EVENT_CREATE, p.event.event_type);
    FT_ASSERT(p.event.has_name && std::strcmp(p.event.name, "leaf.bin") == 0);
    FT_ASSERT(!p.receive());
    FT_ASSERT(p.untouched());
    FT_ASSERT(p.closed("open stop ready issue wait complete issue close-dir close-stop close-ready"));
    return (1);
}
#endif
