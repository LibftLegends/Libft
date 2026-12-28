#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_isolated_case.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Time/time.hpp"
#include <atomic>
#include <mutex>
#include <cstdlib>
#include <thread>
#include <new>

namespace tracking_case
{
namespace runtime
{
using std::atomic;
using std::mutex;
using std::memory_order_acquire;
using std::memory_order_release;
using std::memory_order_relaxed;
thread_local int32_t fault{};
thread_local int32_t attempts{};
thread_local int32_t installs{};
thread_local int32_t denied{};
thread_local uintptr_t storage{};
thread_local uintptr_t freed{};

void *malloc(std::size_t size)
{
    ++attempts;
    if (fault == 2 || fault == 4 || fault == 5 || fault == 6 || fault == 7)
    {
        ++denied;
        return (ft_nullptr);
    }
    void *result = std::malloc(size);
    storage = reinterpret_cast<uintptr_t>(result);
    return (result);
}

void free(void *data)
{
    freed = reinterpret_cast<uintptr_t>(data);
    std::free(data);
    return ;
}
}

int32_t install_key(pthread_key_t *key, void (*cleanup)(void *))
{
    if (runtime::fault == 1)
    {
        ++runtime::denied;
        return (EAGAIN);
    }
    return (pthread_key_create(key, cleanup));
}

int32_t install_value(pthread_key_t key, const void *value)
{
    ++runtime::installs;
    if (runtime::fault == 3)
        return (ENOMEM);
    return (pthread_setspecific(key, value));
}

#undef PTHREAD_LOCK_TRACKING_HPP
#include "../../Modules/PThread/pthread_lock_tracking.hpp"
#define pthread_key_create install_key
#define pthread_setspecific install_value
#define std runtime
#include "../../Modules/Concurrency/PThread/concurrency_pthread_lock_tracking.cpp"
#undef std
#undef pthread_setspecific
#undef pthread_key_create

using tracker = pt_lock_tracking;
using runtime::fault;
using runtime::denied;

void *refuse(void *, std::size_t)
{
    ++denied;
    return (ft_nullptr);
}

struct remote_record
{
    std::atomic<ft_bool> stop{};
    std::atomic<pt_thread_id_type> id{};
    std::thread worker;

    remote_record() : worker([this]()
    {
        id.store(THREAD_ID);
        while (!stop.load())
            std::this_thread::yield();
        return ;
    })
    {
        while (!id.load())
            std::this_thread::yield();
    }

    ~remote_record()
    {
        stop.store(FT_TRUE);
        worker.join();
    }
};

int32_t exercise(int32_t id)
{
    const auto self = THREAD_ID;
    int32_t error = FT_ERR_SUCCESS;
    int32_t marker = 0;
    int32_t other = 0;
    if (id <= 3)
    {
        if (id == 2)
            pt_lock_tracking_initialise_exit_key(tracker::cleanup_thread_state);
        fault = id;
        const auto *state = tracker::get_local_state(&error);
        fault = 0;
        FT_ASSERT(!state && !pt_lock_tracking_current_state());
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
        FT_ASSERT(g_pt_lock_tracking_exit_mutex);
        if (id == 1)
        {
            FT_ASSERT_EQ(1, denied);
            FT_ASSERT(!g_pt_lock_tracking_exit_key_initialised.load());
        }
        if (id == 2)
        {
            FT_ASSERT_EQ(1, denied);
            FT_ASSERT_EQ(0, runtime::installs);
        }
        if (id == 3)
        {
            FT_ASSERT_EQ(1, runtime::installs);
            FT_ASSERT(runtime::storage && runtime::storage == runtime::freed);
        }
        FT_ASSERT(tracker::get_local_state(&error));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
        return (1);
    }
    if (id == 4 || id == 5)
    {
        if (id == 5)
        {
            FT_ASSERT(tracker::get_registry_mutex());
        }
        fault = id;
        auto list = tracker::get_owned_mutexes(self, &error);
        fault = 0;
        FT_ASSERT_EQ(1, denied);
        FT_ASSERT(!list.size && !list.data);
        if (id == 4)
        {
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
            FT_ASSERT_EQ(1, runtime::attempts);
        }
        else
        {
            FT_ASSERT_EQ(FT_ERR_INVALID_STATE, error);
            list = tracker::get_owned_mutexes(self, &error);
            FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
            FT_ASSERT(!list.size);
        }
        return (1);
    }
    auto *local = tracker::get_local_state(&error);
    FT_ASSERT(local);
    auto *records = tracker::get_thread_infos(&error);
    FT_ASSERT(records && tracker::get_registry_mutex());
    if (id == 6)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::lock_registry_mutex());
        FT_ASSERT(tracker::find_thread_info(self, local->generation, &error));
        fault = 6;
        const auto *owner = pt_lock_tracking_lookup_mutex_owner(&marker, &error);
        fault = 0;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::unlock_registry_mutex());
        FT_ASSERT_EQ(1, denied);
        FT_ASSERT(!owner);
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, error);
        return (1);
    }
    if (id == 7)
    {
        fault = 7;
        const auto status = tracker::notify_wait(self, &marker);
        fault = 0;
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        FT_ASSERT_EQ(1, denied);
        FT_ASSERT_EQ(0U, records->size);
        return (1);
    }
    if (id == 8)
    {
        auto *cache = pt_lock_tracking_get_owned_mutex_buffer_cache();
        FT_ASSERT(cache);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_reserve(cache->buffer, 3));
        const auto *data = cache->buffer.data;
        pt_buffer_test_hooks<s_pt_thread_lock_info>::resize = refuse;
        auto *failed = tracker::find_thread_info(self, local->generation, &error);
        pt_buffer_test_hooks<s_pt_thread_lock_info>::resize = ft_nullptr;
        FT_ASSERT(!failed && cache->buffer.data == data);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
        FT_ASSERT_EQ(1, denied);
        FT_ASSERT_EQ(0U, records->size);
        const auto *entry = tracker::find_thread_info(self, local->generation, &error);
        FT_ASSERT(entry && entry->owned_mutexes.data == data);
        FT_ASSERT_EQ(1U, records->size);
        return (1);
    }
    if (id == 9)
    {
        remote_record remote;
        const auto peer = remote.id.load();
        FT_ASSERT(tracker::find_thread_info(self, 1, &error));
        FT_ASSERT(tracker::find_thread_info(peer, 1, &error));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_lock_tracking_set_mutex_owner(&marker, self));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_lock_tracking_set_mutex_owner(&other, peer));
        const auto *updated = tracker::find_thread_info(self, 2, &error);
        FT_ASSERT(updated && updated->generation == 2);
        FT_ASSERT_EQ(2U, records->size);
        FT_ASSERT(!pt_lock_tracking_lookup_mutex_owner(&marker, &error));
        const auto *retained = pt_lock_tracking_lookup_mutex_owner(&other, &error);
        FT_ASSERT(retained && retained->owner_thread == peer);
        return (1);
    }
    using pointers = pt_buffer_test_hooks<const void *>;
    if (id == 10 || id == 11)
    {
        if (id == 11)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::notify_acquired(self, &marker));
        }
        pointers::resize = refuse;
        const auto status = tracker::notify_acquired(self, &marker);
        pointers::resize = ft_nullptr;
        if (id == 10)
        {
            FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
            FT_ASSERT_EQ(1, denied);
            FT_ASSERT_EQ(0U, local->owned_mutexes.size);
        }
        else
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
            FT_ASSERT_EQ(0, denied);
            FT_ASSERT_EQ(1U, local->owned_mutexes.size);
            FT_ASSERT(local->owned_mutexes.data[0] == &marker);
        }
        return (1);
    }
    if (id == 12)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::notify_acquired(self, &marker));
        pointers::resize = refuse;
        const auto status = tracker::notify_wait(self, &other);
        pointers::resize = ft_nullptr;
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        FT_ASSERT_EQ(1, denied);
        FT_ASSERT(!local->waiting_mutex);
        const auto *info = tracker::lookup_thread_info(self, &error);
        FT_ASSERT(!info || !info->waiting_mutex);
        return (1);
    }
    if (id == 13 || id == 14)
    {
        remote_record remote;
        const auto peer = remote.id.load();
        auto *entry = tracker::find_thread_info(peer, 1, &error);
        FT_ASSERT(entry);
        entry->waiting_mutex = &other;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_lock_tracking_set_mutex_owner(&marker, peer));
        s_pt_thread_lock_info origin{};
        origin.thread_identifier = self;
        bool cycle = true;
        pt_mutex_vector visited{};
        pt_thread_vector threads{};
        if (id == 13)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_reserve(threads, 4));
            pointers::resize = refuse;
        }
        else
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_reserve(visited, 4));
            pt_buffer_test_hooks<pt_thread_id_type>::resize = refuse;
        }
        const auto status = tracker::detect_cycle(&origin, &marker, &visited, &threads, &cycle);
        pointers::resize = ft_nullptr;
        pt_buffer_test_hooks<pt_thread_id_type>::resize = ft_nullptr;
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        FT_ASSERT_EQ(1, denied);
        FT_ASSERT(!cycle && !threads.size);
        FT_ASSERT_EQ(id == 14, visited.size == 1);
        pt_buffer_destroy(visited);
        pt_buffer_destroy(threads);
        return (1);
    }
    if (id <= 17)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::notify_wait(self, &marker));
        auto *info = tracker::lookup_thread_info(self, &error);
        auto *owners = pt_lock_tracking_get_mutex_owners(&error);
        FT_ASSERT(info && owners);
        if (id != 15)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_reserve(info->owned_mutexes, 4));
        }
        if (id == 17)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_reserve(*owners, 4));
        }
        if (id == 16)
            pt_buffer_test_hooks<s_pt_mutex_owner_info>::resize = refuse;
        else
            pointers::resize = refuse;
        const auto status = tracker::notify_acquired(self, &marker);
        pointers::resize = ft_nullptr;
        pt_buffer_test_hooks<s_pt_mutex_owner_info>::resize = ft_nullptr;
        FT_ASSERT_EQ(1, denied);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        FT_ASSERT_EQ(0U, owners->size);
        FT_ASSERT_EQ(0U, info->owned_mutexes.size);
        FT_ASSERT_EQ(0U, local->owned_mutexes.size);
        FT_ASSERT(info->waiting_mutex == &marker && local->waiting_mutex == &marker);
        return (1);
    }
    remote_record remote;
    auto target = self;
    if (id == 19 || id == 21)
        target = remote.id.load();
    if (id == 22)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::notify_acquired(remote.id.load(), &marker));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::notify_wait(self, &marker));
        pt_lock_wait_snapshot_vector output{};
        pt_buffer_test_hooks<s_pt_lock_wait_snapshot>::resize = refuse;
        const auto status = tracker::snapshot_waiters(output);
        pt_buffer_test_hooks<s_pt_lock_wait_snapshot>::resize = ft_nullptr;
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        FT_ASSERT_EQ(1, denied);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::snapshot_waiters(output));
        FT_ASSERT_EQ(1U, output.size);
        FT_ASSERT(output.data[0].mutex_pointer == &marker);
        FT_ASSERT_EQ(self, output.data[0].waiting_thread);
        FT_ASSERT_EQ(remote.id.load(), output.data[0].owner_thread);
        pt_buffer_destroy(output);
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::notify_acquired(target, &marker));
    pointers::resize = refuse;
    if (id < 20)
    {
        auto output = tracker::get_owned_mutexes(target, &error);
        pointers::resize = ft_nullptr;
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
        FT_ASSERT(!output.size && !output.data);
        output = tracker::get_owned_mutexes(target, &error);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
        FT_ASSERT(output.size == 1 && output.data[0] == &marker);
        pt_buffer_destroy(output);
    }
    else
    {
        s_pt_lock_tracking_thread_state state{};
        const auto status = tracker::get_thread_state(target, state);
        pointers::resize = ft_nullptr;
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        FT_ASSERT(!state.owned_mutexes.size);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker::get_thread_state(target, state));
        FT_ASSERT_EQ(1U, state.owned_mutexes.size);
        FT_ASSERT(state.owned_mutexes.data[0] == &marker);
        pt_buffer_destroy(state.owned_mutexes);
    }
    FT_ASSERT_EQ(1, denied);
    return (1);
}
}

int32_t tracking_child(int32_t id)
{
    if (id < 1 || id > 22 || tracking_case::exercise(id) != 1)
        return (3);
    return (0);
}

// PLT-01
FT_TEST(test_pthread_tracking_exit_key)
{
    FT_ASSERT_EQ(0, run_isolated_case(1, isolated_tracking));
    return (1);
}

// PLT-02
FT_TEST(test_pthread_tracking_local_storage)
{
    FT_ASSERT_EQ(0, run_isolated_case(2, isolated_tracking));
    return (1);
}

// PLT-03
FT_TEST(test_pthread_tracking_install_state)
{
    FT_ASSERT_EQ(0, run_isolated_case(3, isolated_tracking));
    return (1);
}

// PLT-04
FT_TEST(test_pthread_tracking_registry_mutex)
{
    FT_ASSERT_EQ(0, run_isolated_case(4, isolated_tracking));
    return (1);
}

// PLT-05
FT_TEST(test_pthread_tracking_thread_infos)
{
    FT_ASSERT_EQ(0, run_isolated_case(5, isolated_tracking));
    return (1);
}

// PLT-06
FT_TEST(test_pthread_tracking_owner_index)
{
    FT_ASSERT_EQ(0, run_isolated_case(6, isolated_tracking));
    return (1);
}

// PLT-07
FT_TEST(test_pthread_tracking_buffer_cache)
{
    FT_ASSERT_EQ(0, run_isolated_case(7, isolated_tracking));
    return (1);
}

// PLT-08
FT_TEST(test_pthread_tracking_cache_return)
{
    FT_ASSERT_EQ(0, run_isolated_case(8, isolated_tracking));
    return (1);
}

// PLT-09
FT_TEST(test_pthread_tracking_replace_generation)
{
    FT_ASSERT_EQ(0, run_isolated_case(9, isolated_tracking));
    return (1);
}

// PLT-10
FT_TEST(test_pthread_tracking_local_growth)
{
    FT_ASSERT_EQ(0, run_isolated_case(10, isolated_tracking));
    return (1);
}

// PLT-11
FT_TEST(test_pthread_tracking_duplicate_local)
{
    FT_ASSERT_EQ(0, run_isolated_case(11, isolated_tracking));
    return (1);
}

// PLT-12
FT_TEST(test_pthread_tracking_publish_wait)
{
    FT_ASSERT_EQ(0, run_isolated_case(12, isolated_tracking));
    return (1);
}

// PLT-13
FT_TEST(test_pthread_tracking_visit_mutex)
{
    FT_ASSERT_EQ(0, run_isolated_case(13, isolated_tracking));
    return (1);
}

// PLT-14
FT_TEST(test_pthread_tracking_visit_thread)
{
    FT_ASSERT_EQ(0, run_isolated_case(14, isolated_tracking));
    return (1);
}

// PLT-15
FT_TEST(test_pthread_tracking_registry_append)
{
    FT_ASSERT_EQ(0, run_isolated_case(15, isolated_tracking));
    return (1);
}

// PLT-16
FT_TEST(test_pthread_tracking_index_append)
{
    FT_ASSERT_EQ(0, run_isolated_case(16, isolated_tracking));
    return (1);
}

// PLT-17
FT_TEST(test_pthread_tracking_local_append)
{
    FT_ASSERT_EQ(0, run_isolated_case(17, isolated_tracking));
    return (1);
}

// PLT-18
FT_TEST(test_pthread_tracking_local_list)
{
    FT_ASSERT_EQ(0, run_isolated_case(18, isolated_tracking));
    return (1);
}

// PLT-19
FT_TEST(test_pthread_tracking_remote_list)
{
    FT_ASSERT_EQ(0, run_isolated_case(19, isolated_tracking));
    return (1);
}

// PLT-20
FT_TEST(test_pthread_tracking_local_state)
{
    FT_ASSERT_EQ(0, run_isolated_case(20, isolated_tracking));
    return (1);
}

// PLT-21
FT_TEST(test_pthread_tracking_remote_state)
{
    FT_ASSERT_EQ(0, run_isolated_case(21, isolated_tracking));
    return (1);
}

// PLT-22
FT_TEST(test_pthread_tracking_snapshot)
{
    FT_ASSERT_EQ(0, run_isolated_case(22, isolated_tracking));
    return (1);
}
