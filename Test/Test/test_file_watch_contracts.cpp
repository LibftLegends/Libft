#include "../test_internal.hpp"
#include "../../Modules/File/file_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cstring>
#include "test_lifecycle_guard_fixture.hpp"
#include "test_filesystem_requests.hpp"
#include "../../Modules/File/file_watch.hpp"
#include "../../Modules/File/file_watch_test_hooks.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/Template/move.hpp"
#include <chrono>
#include <thread>

namespace
{
static void legacy_ignore(const char *, int32_t, void *)
{
    return ;
}

static void typed_ignore(const char *, file_watch_event_type, void *)
{
    return ;
}

static ft_bool inactive(const ft_file_watch &watch)
{
    return (!watch._running.load() && watch._stopped.load()
        && !watch._thread._joinable && !watch._thread._start_payload);
}

static ft_bool released(const ft_file_watch &watch)
{
    return (inactive(watch) && !watch._state && !watch._mutex
        && watch._initialised_state == FT_CLASS_STATE_DESTROYED);
}

static ft_bool blank(const ft_file_watch &watch)
{
    return (inactive(watch) && watch._path.empty() && !watch._callback
        && !watch._typed_callback && !watch._user_data);
}

struct worker_call
{
    ft_file_watch *watch = ft_nullptr;
    const char *path = ft_nullptr;
    std::atomic<ft_bool> entered{FT_FALSE};
    std::atomic<int32_t> result{-1};
    int32_t (*action)(ft_file_watch &, const char *) = ft_nullptr;

    static void event(const char *, file_watch_event_type, void *data)
    {
        worker_call &call = *static_cast<worker_call *>(data);
        if (!call.entered.exchange(FT_TRUE))
            call.result.store(call.action(*call.watch, call.path));
        return ;
    }

    ft_bool run()
    {
        filesystem_fixture fixture;
        ft_file_watch owner;
        watch = &owner;
        path = fixture.root;
        if (!fixture.create() || owner.initialize() != FT_ERR_SUCCESS
            || owner.watch_directory(path, event, this) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        const ft_bool seeded = fixture.seed(fixture.leaf);
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
        while (result.load() == -1 && std::chrono::steady_clock::now() < deadline)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        owner.stop();
        const int32_t destroyed = owner.destroy();
        return (seeded && result.load() == FT_ERR_INVALID_OPERATION
            && destroyed == FT_ERR_SUCCESS && released(owner));
    }
};

static void deny_next_watch_request()
{
    path_requests &trace = *path_requests::active;
    trace.deny = trace.count + 1U;
    return ;
}
}

// WATCH-OWN-M01
FT_TEST(test_file_watch_owner_double_init)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT(test_guard_abort([&]() { (void)watch.initialize(); }));
    return (1);
}

// WATCH-OWN-M02
FT_TEST(test_file_watch_owner_copy)
{
    ft_file_watch source;
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_debounce_milliseconds(87U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize(source));
    FT_ASSERT_EQ(87U, watch.get_debounce_milliseconds());
    FT_ASSERT(inactive(watch));
    FT_ASSERT(source._state != watch._state && watch._state != ft_nullptr);
    FT_ASSERT_EQ(87U, source.get_debounce_milliseconds());
    return (1);
}

// WATCH-OWN-M03
FT_TEST(test_file_watch_owner_self_copy)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    const auto *context = watch._state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.set_debounce_milliseconds(87U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize(watch));
    FT_ASSERT_EQ(87U, watch.get_debounce_milliseconds());
    FT_ASSERT(inactive(watch));
    FT_ASSERT(context == watch._state);
    return (1);
}

// WATCH-OWN-M04
FT_TEST(test_file_watch_owner_copy_destroyed)
{
    ft_file_watch source;
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize(source));
    FT_ASSERT(released(watch));
    FT_ASSERT(released(source));
    return (1);
}

// WATCH-OWN-M05
FT_TEST(test_file_watch_owner_copy_fresh)
{
    ft_file_watch source;
    ft_file_watch watch;
    FT_ASSERT(test_guard_abort([&]() { (void)watch.initialize(source); }));
    return (1);
}

// WATCH-OWN-M06
FT_TEST(test_file_watch_owner_rvalue)
{
    ft_file_watch source;
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_debounce_milliseconds(87U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize(ft_move(source)));
    FT_ASSERT_EQ(87U, watch.get_debounce_milliseconds());
    FT_ASSERT(inactive(watch));
    FT_ASSERT(source._state != watch._state && watch._state != ft_nullptr);
    FT_ASSERT_EQ(0U, source.get_debounce_milliseconds());
    return (1);
}

// WATCH-OWN-M07
FT_TEST(test_file_watch_owner_self_rvalue)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    const auto *context = watch._state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.set_debounce_milliseconds(87U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize(ft_move(watch)));
    FT_ASSERT_EQ(87U, watch.get_debounce_milliseconds());
    FT_ASSERT(inactive(watch));
    FT_ASSERT(context == watch._state);
    return (1);
}

// WATCH-OWN-M08
FT_TEST(test_file_watch_owner_rvalue_fresh)
{
    ft_file_watch source;
    ft_file_watch watch;
    FT_ASSERT(test_guard_abort([&]() { (void)watch.initialize(ft_move(source)); }));
    return (1);
}

// WATCH-OWN-M09
FT_TEST(test_file_watch_owner_move)
{
    ft_file_watch source;
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_debounce_milliseconds(87U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.move(source));
    FT_ASSERT_EQ(87U, watch.get_debounce_milliseconds());
    FT_ASSERT(inactive(watch));
    FT_ASSERT(source._state != watch._state && watch._state != ft_nullptr);
    FT_ASSERT_EQ(0U, source.get_debounce_milliseconds());
    return (1);
}

// WATCH-OWN-M10
FT_TEST(test_file_watch_owner_self_move)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    const auto *context = watch._state;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.set_debounce_milliseconds(87U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.move(watch));
    FT_ASSERT_EQ(87U, watch.get_debounce_milliseconds());
    FT_ASSERT(inactive(watch));
    FT_ASSERT(context == watch._state);
    return (1);
}

// WATCH-OWN-M42
FT_TEST(test_file_watch_owner_move_fresh)
{
    ft_file_watch source;
    ft_file_watch watch;
    FT_ASSERT(test_guard_abort([&]() { (void)watch.move(source); }));
    return (1);
}

// WATCH-OWN-M43
FT_TEST(test_file_watch_owner_rvalue_destroyed)
{
    ft_file_watch source;
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize(ft_move(source)));
    FT_ASSERT(released(watch));
    FT_ASSERT(released(source));
    return (1);
}

// WATCH-OWN-M44
FT_TEST(test_file_watch_owner_move_destroyed)
{
    ft_file_watch source;
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.move(source));
    FT_ASSERT(released(watch));
    FT_ASSERT(released(source));
    return (1);
}

// WATCH-OWN-M11
FT_TEST(test_file_watch_owner_mutex_storage)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    path_requests trace;
    FT_ASSERT(trace.begin(1U));
    const int32_t error = watch.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = false;
    FT_ASSERT(trace.verify({sizeof(pt_recursive_mutex)}, 0U));
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT(!watch.is_thread_safe() && !watch._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT(watch.is_thread_safe());
    return (1);
}

// WATCH-OWN-M12
FT_TEST(test_file_watch_owner_mutex_native)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    path_requests trace;
    FT_ASSERT(trace.begin());
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const int32_t error = watch.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = false;
    FT_ASSERT(trace.verify({sizeof(pt_recursive_mutex)}, 0U));
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT(!watch.is_thread_safe() && !watch._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT(watch.is_thread_safe());
    return (1);
}

// WATCH-OWN-M13
FT_TEST(test_file_watch_owner_safety_default)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT(!watch.is_thread_safe());
    return (1);
}

// WATCH-OWN-M14
FT_TEST(test_file_watch_owner_disable)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT(watch.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.disable_thread_safety());
    FT_ASSERT(!watch.is_thread_safe());
    return (1);
}

// WATCH-OWN-M15
FT_TEST(test_file_watch_owner_disable_twice)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT(watch.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.disable_thread_safety());
    FT_ASSERT(!watch.is_thread_safe());
    return (1);
}

// WATCH-OWN-M16
FT_TEST(test_file_watch_owner_safety_destroyed)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(watch));
    FT_ASSERT(!watch.is_thread_safe());
    return (1);
}

// WATCH-OWN-M17
FT_TEST(test_file_watch_owner_safety_fresh)
{
    ft_file_watch watch;
    FT_ASSERT(!watch.is_thread_safe());
    FT_ASSERT(!watch._state && !watch._mutex && inactive(watch));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, watch._initialised_state);
    return (1);
}

// WATCH-OWN-M18
FT_TEST(test_file_watch_owner_enable_thread_safety_fresh)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_abort([&]() { (void)watch.enable_thread_safety(); }));
    return (1);
}

// WATCH-OWN-M19
FT_TEST(test_file_watch_owner_enable_thread_safety_destroyed)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(watch));
    FT_ASSERT(test_guard_abort([&]() { (void)watch.enable_thread_safety(); }));
    return (1);
}

// WATCH-OWN-M20
FT_TEST(test_file_watch_owner_disable_thread_safety_fresh)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_abort([&]() { (void)watch.disable_thread_safety(); }));
    return (1);
}

// WATCH-OWN-M21
FT_TEST(test_file_watch_owner_disable_thread_safety_destroyed)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(watch));
    FT_ASSERT(test_guard_abort([&]() { (void)watch.disable_thread_safety(); }));
    return (1);
}

// WATCH-OWN-M22
FT_TEST(test_file_watch_owner_set_debounce_milliseconds_fresh)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_abort([&]() { (void)watch.set_debounce_milliseconds(2U); }));
    return (1);
}

// WATCH-OWN-M23
FT_TEST(test_file_watch_owner_set_debounce_milliseconds_destroyed)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(watch));
    FT_ASSERT(test_guard_abort([&]() { (void)watch.set_debounce_milliseconds(2U); }));
    return (1);
}

// WATCH-OWN-M24
FT_TEST(test_file_watch_owner_get_debounce_milliseconds_fresh)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_abort([&]() { (void)watch.get_debounce_milliseconds(); }));
    return (1);
}

// WATCH-OWN-M25
FT_TEST(test_file_watch_owner_get_debounce_milliseconds_destroyed)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(watch));
    FT_ASSERT(test_guard_abort([&]() { (void)watch.get_debounce_milliseconds(); }));
    return (1);
}

// WATCH-OWN-M26
FT_TEST(test_file_watch_owner_stop_fresh)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_abort([&]() { watch.stop(); }));
    return (1);
}

// WATCH-OWN-M27
FT_TEST(test_file_watch_owner_stop_destroyed)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(watch));
    FT_ASSERT(test_guard_abort([&]() { watch.stop(); }));
    return (1);
}

// WATCH-OWN-M28
FT_TEST(test_file_watch_owner_destroy_fresh)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, watch._initialised_state);
    FT_ASSERT(!watch._state && !watch._mutex && inactive(watch));
    return (1);
}

// WATCH-OWN-M29
FT_TEST(test_file_watch_owner_legacy_destroyed)
{
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(watch));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, watch.watch_directory(
        ft_nullptr, static_cast<file_watch_legacy_callback>(ft_nullptr), ft_nullptr));
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M31
FT_TEST(test_file_watch_owner_legacy_null)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, watch.watch_directory(
        f.root, static_cast<file_watch_legacy_callback>(ft_nullptr), ft_nullptr));
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M32
FT_TEST(test_file_watch_owner_typed_null)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, watch.watch_directory(
        f.root, static_cast<file_watch_callback>(ft_nullptr), ft_nullptr));
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M36
FT_TEST(test_file_watch_owner_typed_null_path)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, watch.watch_directory(
        ft_nullptr, typed_ignore, ft_nullptr));
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M47
FT_TEST(test_file_watch_owner_typed_fresh)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, watch.watch_directory(
        f.root, typed_ignore, ft_nullptr));
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M48
FT_TEST(test_file_watch_owner_typed_destroyed)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT(test_guard_destroy(watch));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, watch.watch_directory(
        f.root, typed_ignore, ft_nullptr));
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M33
FT_TEST(test_file_watch_owner_missing_retry)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT(!std::filesystem::exists(f.leaf));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, watch.watch_directory(f.leaf, legacy_ignore, &f));
    FT_ASSERT(blank(watch));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.watch_directory(f.root, typed_ignore, ft_nullptr));
    watch.stop();
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M34
FT_TEST(test_file_watch_owner_replace_active)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT(std::filesystem::create_directory(f.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.watch_directory(f.root, typed_ignore, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.watch_directory(f.leaf, legacy_ignore, &f));
    FT_ASSERT(watch._running.load() && watch._thread.joinable());
    FT_ASSERT(watch._path == f.leaf && watch._callback == legacy_ignore);
    FT_ASSERT(!watch._typed_callback && watch._user_data == &f);
    watch.stop();
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M35
FT_TEST(test_file_watch_owner_launch_retry)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    const std::string path = std::filesystem::absolute(f.root).string();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch._path.assign(path.c_str(), path.size()));
    file_watch_test_hooks hooks{};
    hooks.before_launch = deny_next_watch_request;
    path_requests trace;
    FT_ASSERT(trace.begin());
    g_watch_test_hooks = &hooks;
    const int32_t result = watch.watch_directory(path.c_str(), legacy_ignore, &f);
    g_watch_test_hooks = ft_nullptr;
    const ft_size_t outstanding = trace.memory.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(trace.memory));
    FT_ASSERT(trace.deny > 0U && trace.deny <= trace.count && trace.deny <= 16U);
    FT_ASSERT_EQ(0U, outstanding);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, result);
    FT_ASSERT(inactive(watch));
    FT_ASSERT_EQ(1, hooks.starts);
    FT_ASSERT_EQ(1, hooks.stops);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.watch_directory(f.root, typed_ignore, ft_nullptr));
    watch.stop();
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M37
FT_TEST(test_file_watch_owner_path_retry)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    const std::string path = std::filesystem::absolute(f.root).string();
    file_watch_test_hooks hooks{};
    hooks.before_path = deny_next_watch_request;
    path_requests trace;
    FT_ASSERT(trace.begin());
    g_watch_test_hooks = &hooks;
    const int32_t result = watch.watch_directory(path.c_str(), legacy_ignore, &f);
    g_watch_test_hooks = ft_nullptr;
    const ft_size_t outstanding = trace.memory.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(trace.memory));
    FT_ASSERT(trace.deny > 0U && trace.deny <= trace.count && trace.deny <= 16U);
    FT_ASSERT_EQ(0U, outstanding);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(inactive(watch));
    FT_ASSERT_EQ(0, hooks.starts);
    FT_ASSERT(blank(watch));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.watch_directory(f.root, typed_ignore, ft_nullptr));
    watch.stop();
    FT_ASSERT(inactive(watch));
    return (1);
}

// WATCH-OWN-M38
FT_TEST(test_file_watch_owner_start_lock)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.set_debounce_milliseconds(77U));
    pt_recursive_mutex_fail_lock_for_test = watch._mutex;
    const auto result = watch.watch_directory(ft_nullptr, typed_ignore, &watch);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(77U, watch.get_debounce_milliseconds());
    FT_ASSERT(blank(watch));
    return (1);
}

// WATCH-OWN-M40
FT_TEST(test_file_watch_owner_set_lock)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.set_debounce_milliseconds(77U));
    pt_recursive_mutex_fail_lock_for_test = watch._mutex;
    const auto result = watch.set_debounce_milliseconds(4U);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(77U, watch.get_debounce_milliseconds());
    FT_ASSERT(blank(watch));
    return (1);
}

// WATCH-OWN-M41
FT_TEST(test_file_watch_owner_get_lock)
{
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.set_debounce_milliseconds(77U));
    pt_recursive_mutex_fail_lock_for_test = watch._mutex;
    const auto result = watch.get_debounce_milliseconds();
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT_EQ(0U, result);
    FT_ASSERT_EQ(77U, watch.get_debounce_milliseconds());
    FT_ASSERT(blank(watch));
    return (1);
}

// WATCH-OWN-M45
FT_TEST(test_file_watch_owner_worker_legacy)
{
    worker_call call;
    call.action = [](ft_file_watch &owner, const char *path)
    {
        return (owner.watch_directory(path, legacy_ignore, ft_nullptr));
    };
    FT_ASSERT(call.run());
    return (1);
}

// WATCH-OWN-M46
FT_TEST(test_file_watch_owner_worker_destroy)
{
    worker_call call;
    call.action = [](ft_file_watch &owner, const char *)
    {
        return (owner.destroy());
    };
    FT_ASSERT(call.run());
    return (1);
}

// WATCH-OWN-M49
FT_TEST(test_file_watch_owner_worker_typed)
{
    worker_call call;
    call.action = [](ft_file_watch &owner, const char *path)
    {
        return (owner.watch_directory(path, typed_ignore, ft_nullptr));
    };
    FT_ASSERT(call.run());
    return (1);
}

// WATCH-OWN-M50
FT_TEST(test_file_watch_owner_destroy_active)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    ft_file_watch watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.watch_directory(f.root, typed_ignore, ft_nullptr));
    FT_ASSERT(watch._running.load() && watch._thread.joinable());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.destroy());
    FT_ASSERT(released(watch));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, watch.destroy());
    return (1);
}
