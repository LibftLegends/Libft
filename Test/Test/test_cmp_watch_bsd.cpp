#if defined(__APPLE__) || defined(__FreeBSD__)
#include "test_cmp_watch_fixture.hpp"
#include <cerrno>

namespace
{
enum bsd_step
{
    fail_queue, fail_subscription, retry_wait, stop_event
};

struct bsd_watch : native_watch
{
    inline static thread_local bsd_watch *active = ft_nullptr;
    bsd_step step;
    int32_t watched = -1;
    int32_t queue = -1;
    int32_t waits = 0;

    static int open_path(const char *path, int flags, ...)
    {
        bsd_watch &p = *active;
        p.record("open");
        p.watched = ::open(path, flags);
        p.valid = p.valid && p.watched >= 0 && !std::strcmp(path, p.root);
        return (p.watched);
    }

    static int open_queue()
    {
        bsd_watch &p = *active;
        p.record("queue");
        if (p.step == fail_queue)
        {
            errno = EMFILE;
            return (-1);
        }
        p.queue = kqueue();
        p.valid = p.valid && p.queue >= 0 && p.queue != p.watched;
        return (p.queue);
    }

    static int exchange(int fd, const struct kevent *changes, int count,
        struct kevent *events, int capacity, const struct timespec *timeout)
    {
        bsd_watch &p = *active;
        p.valid = p.valid && fd == p.queue && !timeout;
        if (count == 2 && changes)
        {
            p.record("register");
            p.valid = p.valid && changes[0].filter == EVFILT_VNODE
                && changes[0].ident == static_cast<uintptr_t>(p.watched)
                && changes[1].filter == EVFILT_USER && changes[1].ident == 1;
            if (p.step == fail_subscription)
            {
                errno = EACCES;
                return (-1);
            }
            return (kevent(fd, changes, count, events, capacity, timeout));
        }
        if (count != 0 || !events || capacity != 1 || ++p.waits > 2)
        {
            p.valid = FT_FALSE;
            errno = EIO;
            return (-1);
        }
        p.record("wait");
        if (p.step == retry_wait && p.waits == 1)
        {
            errno = EINTR;
            return (-1);
        }
        if (p.step == stop_event)
            EV_SET(events, 1, EVFILT_USER, 0, NOTE_TRIGGER, 0, ft_nullptr);
        else
            EV_SET(events, p.watched, EVFILT_VNODE, 0, NOTE_WRITE, 0, ft_nullptr);
        return (1);
    }

    static int release(int fd)
    {
        bsd_watch &p = *active;
        p.valid = p.valid && !p.waiting;
        if (fd == p.watched && fd >= 0)
        {
            p.record("close-path");
            p.watched = -1;
        }
        else if (fd == p.queue && fd >= 0)
        {
            p.record("close-queue");
            p.queue = -1;
        }
        else
        {
            p.valid = FT_FALSE;
            return (-1);
        }
        const int result = ::close(fd);
        p.valid = p.valid && result == 0;
        errno = EBADF;
        return (result);
    }

    explicit bsd_watch(bsd_step mode) : step(mode)
    {
        active = this;
        g_cmp_watch_native.call_open = open_path;
        g_cmp_watch_native.call_kqueue = open_queue;
        g_cmp_watch_native.call_kevent = exchange;
        g_cmp_watch_native.call_close = release;
    }

    ft_bool closed(const char *expected)
    {
        finish();
        return (sequence(expected) && watched == -1 && queue == -1);
    }

    ~bsd_watch()
    {
        finish();
        if (watched >= 0)
            ::close(watched);
        if (queue >= 0)
            ::close(queue);
        active = ft_nullptr;
    }
};
}

// CFW-17
FT_TEST(test_cmp_watch_bsd_fail_queue)
{
    bsd_watch p(fail_queue);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_FULL, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.sequence("open queue close-path"));
    FT_ASSERT(p.closed("open queue close-path"));
    return (1);
}

// CFW-18
FT_TEST(test_cmp_watch_bsd_fail_subscription)
{
    bsd_watch p(fail_subscription);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.sequence("open queue register close-path close-queue"));
    FT_ASSERT(p.closed("open queue register close-path close-queue"));
    return (1);
}

// CFW-19
FT_TEST(test_cmp_watch_bsd_retry_wait)
{
    bsd_watch p(retry_wait);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(p.receive());
    FT_ASSERT_EQ(FILE_WATCH_EVENT_MODIFY, p.event.event_type);
    FT_ASSERT(!p.event.has_name && p.event.name[0] == 0);
    FT_ASSERT(p.closed("open queue register wait wait close-path close-queue"));
    return (1);
}

// CFW-20
FT_TEST(test_cmp_watch_bsd_stop_event)
{
    bsd_watch p(stop_event);
    FT_ASSERT(p.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_watch_start(p.context, p.root));
    FT_ASSERT(!p.receive());
    FT_ASSERT(p.untouched());
    FT_ASSERT(p.closed("open queue register wait close-path close-queue"));
    return (1);
}
#endif
