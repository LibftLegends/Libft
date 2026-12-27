#include "../test_internal.hpp"
#include "../../Modules/File/file_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cstring>
#include "test_filesystem_requests.hpp"
#include "../../Modules/File/file_watch.hpp"
#include "../../Modules/File/file_watch_test_hooks.hpp"
#include "../../Modules/PThread/pthread_create_test_hooks.hpp"
#include "../../Modules/Template/move.hpp"
#include <cerrno>
#include <memory>

namespace
{
struct worker_probe
{
    file_watch_test_hooks hooks{};
    inline static thread_local worker_probe *active = ft_nullptr;
    int32_t creates = 0;
    int32_t joins = 0;
    int32_t callbacks = 0;
    int32_t events = 0;
    int32_t contexts = 0;
    ft_size_t first = 0U;
    ft_size_t stage = 0U;
    ft_bool named = FT_TRUE;
    ft_bool matched = FT_FALSE;
    ft_file_watch *owner = ft_nullptr;
    void *payload = ft_nullptr;

    static void launch()
    {
        path_requests &trace = *path_requests::active;
        active->first = trace.count;
        if (active->stage < 4U)
            trace.deny = trace.count + active->stage + 1U;
        return ;
    }

    static void *allocate(ft_size_t size, void *data)
    {
        void *pointer = path_requests::allocate(size, data);
        if (size == sizeof(ft_thread::start_payload)
            && path_requests::active->count == active->first + 1U)
            active->payload = pointer;
        return (pointer);
    }

    static int fail_create()
    {
        ++active->creates;
        return (EAGAIN);
    }

    static void after_join()
    {
        ++active->joins;
        if (active->joins == 1)
            pt_recursive_mutex_fail_lock_for_test = active->owner->_mutex;
        return ;
    }

    static void context(ft_size_t)
    {
        ++active->contexts;
        return ;
    }

    static ft_bool next(cmp_file_watch_event *event)
    {
        if (active->events++ != 0)
            return (FT_FALSE);
        event->has_name = active->named;
        event->event_type = FILE_WATCH_EVENT_DELETE;
        std::strcpy(event->name, "removed.bin");
        return (FT_TRUE);
    }

    static void typed(const char *path, file_watch_event_type type, void *data)
    {
        ++active->callbacks;
        if (data != active || type != FILE_WATCH_EVENT_DELETE || !path)
            return ;
        if (active->named)
            active->matched = std::strcmp(path, "removed.bin") == 0;
        else
        {
            if (path == active->owner->_path.c_str())
                return ;
            active->owner->_path.clear();
            active->matched = std::strcmp(path, "watched-folder") == 0;
        }
        return ;
    }

    static void legacy(const char *path, int32_t type, void *data)
    {
        ++active->callbacks;
        active->matched = data == active && type == static_cast<int32_t>(FILE_WATCH_EVENT_DELETE)
            && path && std::strcmp(path, "removed.bin") == 0;
        return ;
    }

    static void unexpected(const char *, file_watch_event_type, void *data)
    {
        ++static_cast<worker_probe *>(data)->callbacks;
        return ;
    }

    void attach(ft_file_watch &watch)
    {
        owner = &watch;
        active = this;
        g_watch_test_hooks = &hooks;
        return ;
    }

    void detach()
    {
        pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
        pt_create_error_for_test = ft_nullptr;
        g_watch_test_hooks = ft_nullptr;
        active = ft_nullptr;
        return ;
    }

    ~worker_probe()
    {
        detach();
    }
};
}

static int32_t check_worker_start(ft_size_t stage, int32_t expected)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch._path.assign(f.root, std::strlen(f.root)));
    worker_probe probe;
    path_requests trace;
    probe.stage = stage;
    probe.hooks.before_launch = worker_probe::launch;
    probe.attach(watch);
    FT_ASSERT(trace.begin());
    cma_backend_hooks hooks = trace.memory.hooks;
    hooks.allocate = worker_probe::allocate;
    hooks.reallocate = path_requests::resize;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&hooks));
    pt_create_error_for_test = worker_probe::fail_create;
    int32_t status = FT_ERR_INTERNAL;
    ft_bool escaped = FT_FALSE;
    try
    {
        status = watch.watch_directory(f.root, worker_probe::unexpected, &probe);
    }
    catch (const std::bad_alloc &)
    {
        escaped = FT_TRUE;
    }
    probe.detach();
    const ft_size_t outstanding = trace.memory.allocation_slots;
    const int32_t ended = test_cma_failure_controller_end(trace.memory);
    if (escaped)
    {
        cmp_file_watch_stop(watch._state);
        watch._running = FT_FALSE;
        watch._stopped = FT_TRUE;
        (void)pt_recursive_mutex_unlock_if_not_null(watch._mutex);
    }
    FT_ASSERT(!escaped);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(0U, outstanding);
    FT_ASSERT_EQ(expected, status);
    FT_ASSERT_EQ(1, probe.hooks.starts);
    FT_ASSERT_EQ(1, probe.hooks.stops);
    FT_ASSERT_EQ(0, probe.callbacks);
    FT_ASSERT_EQ(0U, watch._mutex->_lock_depth.load());
    FT_ASSERT(!watch._callback && !watch._typed_callback && !watch._user_data);
    FT_ASSERT(watch._path.empty());
    FT_ASSERT(!watch._running.load() && watch._stopped.load() && !watch._thread.joinable());
    FT_ASSERT(probe.payload && probe.first + 4U <= 16U);
    FT_ASSERT_EQ(sizeof(ft_thread::start_payload), trace.sizes[probe.first]);
    if (stage < 4U)
    {
        FT_ASSERT_EQ(0, probe.creates);
        FT_ASSERT_EQ(stage, trace.live_at_failure);
        FT_ASSERT_EQ(probe.first + stage + 1U, trace.count);
    }
    else
    {
        FT_ASSERT_EQ(1, probe.creates);
        FT_ASSERT_EQ(probe.first + 4U, trace.count);
    }
    if (stage >= 3U)
        FT_ASSERT_EQ(sizeof(std::shared_ptr<ft_thread::start_payload>), trace.sizes[probe.first + 3U]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.watch_directory(f.root, worker_probe::unexpected, &probe));
    watch.stop();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.destroy());
    return (1);
}

// FWW-01
FT_TEST(test_file_watch_worker_control_block)
{
    FT_ASSERT(check_worker_start(1U, FT_ERR_NO_MEMORY));
    return (1);
}

// FWW-02
FT_TEST(test_file_watch_worker_callable)
{
    FT_ASSERT(check_worker_start(2U, FT_ERR_INVALID_STATE));
    return (1);
}

// FWW-03
FT_TEST(test_file_watch_worker_capsule)
{
    FT_ASSERT(check_worker_start(3U, FT_ERR_INVALID_STATE));
    return (1);
}

// FWW-04
FT_TEST(test_file_watch_worker_native_create)
{
    FT_ASSERT(check_worker_start(4U, FT_ERR_INVALID_STATE));
    return (1);
}

// FWW-L01
FT_TEST(test_file_watch_worker_copy_cleanup)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    ft_file_watch source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_debounce_milliseconds(91U));
    worker_probe probe;
    source._typed_callback = worker_probe::typed;
    source._user_data = &probe;
    const auto *context = source._state;
    probe.hooks.before_context = worker_probe::context;
    probe.hooks.destroy_error = FT_ERR_SYS_MUTEX_UNLOCK_FAILED;
    probe.attach(watch);
    const int32_t result = watch.initialize(source);
    probe.detach();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, result);
    FT_ASSERT_EQ(1, probe.hooks.destroys);
    FT_ASSERT_EQ(0, probe.contexts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, watch._initialised_state);
    FT_ASSERT(!watch._state && !watch._mutex);
    FT_ASSERT_EQ(91U, source.get_debounce_milliseconds());
    FT_ASSERT(source._state == context && source._typed_callback == worker_probe::typed);
    FT_ASSERT(source._user_data == &probe);
    return (1);
}

// FWW-L02
FT_TEST(test_file_watch_worker_move_cleanup)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    ft_file_watch source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_debounce_milliseconds(91U));
    worker_probe probe;
    source._typed_callback = worker_probe::typed;
    source._user_data = &probe;
    const auto *context = source._state;
    probe.hooks.before_context = worker_probe::context;
    probe.hooks.destroy_error = FT_ERR_SYS_MUTEX_UNLOCK_FAILED;
    probe.attach(watch);
    const int32_t result = watch.initialize(ft_move(source));
    probe.detach();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, result);
    FT_ASSERT_EQ(1, probe.hooks.destroys);
    FT_ASSERT_EQ(0, probe.contexts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, watch._initialised_state);
    FT_ASSERT(!watch._state && !watch._mutex);
    FT_ASSERT_EQ(91U, source.get_debounce_milliseconds());
    FT_ASSERT(source._state == context && source._typed_callback == worker_probe::typed);
    FT_ASSERT(source._user_data == &probe);
    return (1);
}

// FWW-05
FT_TEST(test_file_watch_worker_named)
{
    worker_probe probe;
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch._path.assign("watched-folder", 14U));
    probe.hooks.next_event = worker_probe::next;
    watch._typed_callback = worker_probe::typed;
    watch._user_data = &probe;
    watch._running = FT_TRUE;
    probe.attach(watch);
    watch.event_loop();
    probe.detach();
    FT_ASSERT_EQ(2, probe.events);
    FT_ASSERT_EQ(1, probe.callbacks);
    FT_ASSERT(probe.matched);
    FT_ASSERT(!watch._running.load());
    return (1);
}

// FWW-06
FT_TEST(test_file_watch_worker_snapshot)
{
    worker_probe probe;
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch._path.assign("watched-folder", 14U));
    probe.hooks.next_event = worker_probe::next;
    probe.named = FT_FALSE;
    watch._typed_callback = worker_probe::typed;
    watch._user_data = &probe;
    watch._running = FT_TRUE;
    probe.attach(watch);
    watch.event_loop();
    probe.detach();
    FT_ASSERT_EQ(2, probe.events);
    FT_ASSERT_EQ(1, probe.callbacks);
    FT_ASSERT(probe.matched);
    FT_ASSERT(!watch._running.load());
    return (1);
}

// FWW-07
FT_TEST(test_file_watch_worker_legacy)
{
    worker_probe probe;
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch._path.assign("watched-folder", 14U));
    probe.hooks.next_event = worker_probe::next;
    watch._callback = worker_probe::legacy;
    watch._user_data = &probe;
    watch._running = FT_TRUE;
    probe.attach(watch);
    watch.event_loop();
    probe.detach();
    FT_ASSERT_EQ(2, probe.events);
    FT_ASSERT_EQ(1, probe.callbacks);
    FT_ASSERT(probe.matched);
    FT_ASSERT(!watch._running.load());
    return (1);
}

// FWW-08
FT_TEST(test_file_watch_worker_initial_lock)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    worker_probe probe;
    probe.attach(watch);
    pt_recursive_mutex_fail_lock_for_test = watch._mutex;
    watch.stop();
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT_EQ(0, probe.hooks.requests);
    watch.stop();
    FT_ASSERT_EQ(1, probe.hooks.requests);
    probe.detach();
    return (1);
}

// FWW-09
FT_TEST(test_file_watch_worker_joined_cleanup)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    worker_probe probe;
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.watch_directory(f.root, worker_probe::unexpected, &probe));
    FT_ASSERT(watch._thread.joinable());
    probe.hooks.after_join = worker_probe::after_join;
    probe.attach(watch);
    watch.stop();
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT_EQ(1, probe.joins);
    FT_ASSERT_EQ(1, probe.hooks.requests);
    FT_ASSERT(watch._cleanup_pending.load() && !watch._stopped.load());
    FT_ASSERT(!watch._thread.joinable() && !watch._running.load());
    watch.stop();
    probe.detach();
    const ft_bool cleaned = watch._stopped.load() && watch._path.empty()
        && !watch._typed_callback && !watch._user_data;
    if (!cleaned)
    {
        cmp_file_watch_stop(watch._state);
        watch._stopped = FT_TRUE;
    }
    FT_ASSERT(cleaned && !watch._cleanup_pending.load());
    FT_ASSERT_EQ(1, probe.joins);
    FT_ASSERT_EQ(1, probe.hooks.cleanups);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.destroy());
    return (1);
}
