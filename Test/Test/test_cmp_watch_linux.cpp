#if defined(__linux__)
#include "test_cmp_watch_fixture.hpp"
#include <cerrno>

namespace
{
enum linux_step
{
    fail_wake, fail_registration, interrupt_poll, retry_read,
    terminal_read, simultaneous, interrupt_wake
};

struct linux_watch : native_watch
{
    inline static thread_local linux_watch *active = ft_nullptr;
    linux_step step;
    int32_t notifications = -1;
    int32_t wake = -1;
    int32_t polls = 0;
    int32_t reads = 0;
    int32_t writes = 0;

    static int open_notifications(int flags) noexcept
    {
        linux_watch &p = *active;
        p.record("open");
        p.notifications = inotify_init1(flags);
        p.valid = p.valid && p.notifications >= 0;
        return (p.notifications);
    }

    static int open_wake(unsigned int initial, int flags) noexcept
    {
        linux_watch &p = *active;
        p.record("wake");
        if (p.step == fail_wake)
        {
            errno = EMFILE;
            return (-1);
        }
        p.wake = eventfd(initial, flags);
        p.valid = p.valid && p.wake >= 0 && p.wake != p.notifications;
        return (p.wake);
    }

    static int subscribe(int fd, const char *path, uint32_t mask) noexcept
    {
        linux_watch &p = *active;
        p.record("register");
        p.valid = p.valid && fd == p.notifications && !std::strcmp(path, p.root);
        if (p.step == fail_registration)
        {
            errno = EACCES;
            return (-1);
        }
        return (inotify_add_watch(fd, path, mask));
    }

    static int wait(struct pollfd *fds, nfds_t count, int timeout)
    {
        linux_watch &p = *active;
        p.record("poll");
        if (++p.polls > 2 || count != 2 || fds[0].fd != p.wake
            || fds[1].fd != p.notifications || timeout != -1)
        {
            p.valid = FT_FALSE;
            return (0);
        }
        if (p.step == interrupt_poll && p.polls == 1)
        {
            errno = EINTR;
            return (-1);
        }
        const int ready = poll(fds, count, 1500);
        if (p.step == simultaneous)
            p.valid = p.valid && ready == 2 && (fds[0].revents & POLLIN)
                && (fds[1].revents & POLLIN);
        else
            p.valid = p.valid && ready == 1 && (fds[1].revents & POLLIN);
        return (ready);
    }

    static ssize_t read_event(int fd, void *data, ft_size_t size)
    {
        linux_watch &p = *active;
        p.record("read");
        ++p.reads;
        p.valid = p.valid && fd == p.notifications;
        if (p.step == retry_read && p.reads == 1)
        {
            errno = EAGAIN;
            return (-1);
        }
        if (p.step == terminal_read)
        {
            errno = EIO;
            return (-1);
        }
        return (::read(fd, data, size));
    }

    static ssize_t signal_stop(int fd, const void *data, ft_size_t size)
    {
        linux_watch &p = *active;
        p.record("write");
        if (++p.writes > 2 || fd != p.wake || size != sizeof(uint64_t)
            || *static_cast<const uint64_t *>(data) != 1U)
        {
            p.valid = FT_FALSE;
            errno = EIO;
            return (-1);
        }
        if (p.writes == 1)
        {
            errno = EINTR;
            return (-1);
        }
        return (::write(fd, data, size));
    }

    static int release(int fd)
    {
        linux_watch &p = *active;
        if (p.waiting)
            p.valid = FT_FALSE;
        if (fd == p.notifications && fd >= 0)
        {
            p.record("close-inotify");
            p.notifications = -1;
        }
        else if (fd == p.wake && fd >= 0)
        {
            p.record("close-wake");
            p.wake = -1;
        }
        else
        {
            p.valid = FT_FALSE;
            return (-1);
        }
        const int result = close(fd);
        p.valid = p.valid && result == 0;
        errno = EBADF;
        return (result);
    }

    explicit linux_watch(linux_step mode) : step(mode)
    {
        active = this;
        g_cmp_watch_native.call_inotify_init1 = open_notifications;
        g_cmp_watch_native.call_eventfd = open_wake;
        g_cmp_watch_native.call_inotify_add_watch = subscribe;
        g_cmp_watch_native.call_poll = wait;
        g_cmp_watch_native.call_read = read_event;
        g_cmp_watch_native.call_write = signal_stop;
        g_cmp_watch_native.call_close = release;
    }

    ft_bool closed(const char *expected)
    {
        finish();
        return (sequence(expected) && notifications == -1 && wake == -1);
    }

    ~linux_watch()
    {
        finish();
        if (notifications >= 0)
            close(notifications);
        if (wake >= 0)
            close(wake);
        active = ft_nullptr;
    }
};
}

// CFW-10
FT_TEST(test_cmp_watch_linux_fail_wake)
{
    linux_watch p(fail_wake);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_FULL, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.sequence("open wake close-inotify"));
    FT_ASSERT(p.closed("open wake close-inotify"));
    return (1);
}

// CFW-11
FT_TEST(test_cmp_watch_linux_fail_registration)
{
    linux_watch p(fail_registration);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.sequence("open wake register close-inotify close-wake"));
    FT_ASSERT(p.closed("open wake register close-inotify close-wake"));
    return (1);
}

// CFW-12
FT_TEST(test_cmp_watch_linux_interrupt_poll)
{
    linux_watch p(interrupt_poll);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT(p.receive());
    FT_ASSERT_EQ(FILE_WATCH_EVENT_CREATE, p.event.event_type);
    FT_ASSERT(p.event.has_name && std::strcmp(p.event.name, "first") == 0);
    FT_ASSERT(p.closed("open wake register poll poll read close-inotify close-wake"));
    return (1);
}

// CFW-13
FT_TEST(test_cmp_watch_linux_retry_read)
{
    linux_watch p(retry_read);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT(p.receive());
    FT_ASSERT_EQ(FILE_WATCH_EVENT_CREATE, p.event.event_type);
    FT_ASSERT(p.event.has_name && std::strcmp(p.event.name, "first") == 0);
    FT_ASSERT(p.closed("open wake register poll read poll read close-inotify close-wake"));
    return (1);
}

// CFW-14
FT_TEST(test_cmp_watch_linux_terminal_read)
{
    linux_watch p(terminal_read);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT(!p.receive());
    FT_ASSERT(p.untouched());
    FT_ASSERT(p.closed("open wake register poll read close-inotify close-wake"));
    return (1);
}

// CFW-15
FT_TEST(test_cmp_watch_linux_simultaneous)
{
    linux_watch p(simultaneous);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.seed(p.leaf));
    FT_ASSERT_EQ(0, eventfd_write(p.wake, 1U));
    FT_ASSERT(!p.receive());
    FT_ASSERT(p.untouched());
    FT_ASSERT(p.closed("open wake register poll close-inotify close-wake"));
    return (1);
}

// CFW-16
FT_TEST(test_cmp_watch_linux_interrupt_wake)
{
    linux_watch p(interrupt_wake);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    cmp_file_watch_request_stop(p.context);
    eventfd_t value = 0;
    FT_ASSERT_EQ(0, eventfd_read(p.wake, &value));
    FT_ASSERT_EQ(1U, value);
    FT_ASSERT(p.closed("open wake register write write close-inotify close-wake"));
    return (1);
}
#endif
