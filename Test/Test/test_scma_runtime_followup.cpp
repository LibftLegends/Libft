#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include "test_isolated_case.hpp"
#include "../../Modules/SCMA/scma_internal.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include <thread>
#include <atomic>
#include <chrono>
#include <cstring>

namespace
{
struct runtime_reset
{
    runtime_reset() { scma_test_reset(); }
    ~runtime_reset()
    {
        scma_release_for_test = ft_nullptr;
        (void)scma_test_stop_failing_allocations();
        (void)scma_enable_thread_safety_timed(2000U);
        scma_test_reset();
    }
};

static thread_local const void *target;
static thread_local ft_size_t extent;
static thread_local uint32_t hits;
static thread_local ft_bool clean;

void observe_release(const void *data, ft_size_t size)
{
    if (data != target)
        return ;
    ++hits;
    const auto *bytes = static_cast<const unsigned char *>(data);
    ft_size_t index = 0;
    while (index < size && bytes[index] == 0)
        ++index;
    clean = index == extent && size == extent;
}
}

int32_t scma_child(int32_t id)
{
    if (id != 6 || scma_initialize(64U) != FT_ERR_SUCCESS
        || scma_disable_thread_safety_timed(1000U) != FT_ERR_SUCCESS)
        return (1);
    int32_t status = FT_ERR_INTERNAL;
    std::thread worker([&]() { status = scma_mutex_lock(); });
    worker.join();
    if (status != FT_ERR_SUCCESS || scma_enable_thread_safety_timed(1000U) != FT_ERR_SUCCESS)
        return (2);
    scma_shutdown();
    return (0);
}

// SCRT-L01
FT_TEST(test_scma_runtime_l01)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety_timed(1000U));
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto status = scma_initialize(64U);
    const auto unused = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = false;
    FT_ASSERT(!unused);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(!scma_is_thread_safe_enabled() && !scma_mutex_present_for_test());
    FT_ASSERT(!scma_allocator_transition_pending_for_test());
    FT_ASSERT(!scma_is_initialised() && !scma_heap_data_ref());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    return (1);
}

// SCRT-L02
FT_TEST(test_scma_runtime_l02)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety_timed(1000U));
    const auto block = scma_allocate(4U);
    FT_ASSERT(scma_handle_is_valid(block));
    const uint32_t value = 0xabcdef12U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(block, 0, &value, sizeof(value)));
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto status = scma_enable_thread_safety_timed(1000U);
    const auto unused = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = false;
    FT_ASSERT(!unused);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(!scma_is_thread_safe_enabled() && !scma_mutex_present_for_test());
    FT_ASSERT(!scma_allocator_transition_pending_for_test());
    FT_ASSERT_EQ(4U, scma_get_size(block));
    uint32_t copy = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read(block, 0, &copy, sizeof(copy)));
    FT_ASSERT_EQ(value, copy);
    return (1);
}

// SCRT-L03
FT_TEST(test_scma_runtime_l03)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety_timed(1000U));
    std::atomic<ft_bool> entered{FT_FALSE};
    std::atomic<ft_bool> release{FT_FALSE};
    int32_t released = FT_ERR_INTERNAL;
    std::thread blocker([&]() {
        if (scma_mutex_lock() != FT_ERR_SUCCESS)
            return ;
        entered.store(FT_TRUE);
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(6);
        while (!release.load() && std::chrono::steady_clock::now() < until)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        released = scma_mutex_unlock();
    });
    const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(1);
    while (!entered.load() && std::chrono::steady_clock::now() < limit)
        std::this_thread::yield();
    const auto ready = entered.load();
    int32_t status = FT_ERR_INTERNAL;
    std::thread request([&]() { status = scma_enable_thread_safety_timed(3000U); });
    const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(1);
    while (!scma_allocator_transition_pending_for_test() && std::chrono::steady_clock::now() < end)
        std::this_thread::yield();
    const auto pending = scma_allocator_transition_pending_for_test();
    release.store(FT_TRUE);
    blocker.join();
    request.join();
    FT_ASSERT(ready);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(pending && scma_is_thread_safe_enabled());
    return (1);
}

// SCRT-L04
FT_TEST(test_scma_runtime_l04)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety_timed(1000U));
    std::atomic<ft_bool> entered{FT_FALSE};
    std::atomic<ft_bool> release{FT_FALSE};
    int32_t released = FT_ERR_INTERNAL;
    std::thread blocker([&]() {
        if (scma_mutex_lock() != FT_ERR_SUCCESS)
            return ;
        entered.store(FT_TRUE);
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(6);
        while (!release.load() && std::chrono::steady_clock::now() < until)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        released = scma_mutex_unlock();
    });
    const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(1);
    while (!entered.load() && std::chrono::steady_clock::now() < limit)
        std::this_thread::yield();
    const auto ready = entered.load();
    const auto status = scma_enable_thread_safety_timed(25U);
    const auto pending = scma_allocator_transition_pending_for_test();
    const auto enabled = scma_is_thread_safe_enabled();
    release.store(FT_TRUE);
    blocker.join();
    FT_ASSERT(ready);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, status);
    FT_ASSERT(!pending && !enabled);
    return (1);
}

// SCRT-L05
FT_TEST(test_scma_runtime_l05)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety_timed(1000U));
    std::atomic<ft_bool> entered{FT_FALSE};
    std::atomic<ft_bool> release{FT_FALSE};
    int32_t released = FT_ERR_INTERNAL;
    std::thread blocker([&]() {
        if (scma_mutex_lock() != FT_ERR_SUCCESS)
            return ;
        entered.store(FT_TRUE);
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(6);
        while (!release.load() && std::chrono::steady_clock::now() < until)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        released = scma_mutex_unlock();
    });
    const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(1);
    while (!entered.load() && std::chrono::steady_clock::now() < limit)
        std::this_thread::yield();
    const auto ready = entered.load();
    int32_t status = FT_ERR_INTERNAL;
    std::thread request([&]() { status = scma_enable_thread_safety_timed(3000U); });
    const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(1);
    while (!scma_allocator_transition_pending_for_test() && std::chrono::steady_clock::now() < end)
        std::this_thread::yield();
    const auto pending = scma_allocator_transition_pending_for_test();
    const auto second = scma_enable_thread_safety_timed(50U);
    release.store(FT_TRUE);
    blocker.join();
    request.join();
    FT_ASSERT(ready);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(pending && scma_is_thread_safe_enabled());
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, second);
    return (1);
}

// SCRT-L06
FT_TEST(test_scma_runtime_l06)
{
    FT_ASSERT_EQ(0, run_isolated_case(6, isolated_scma));
    return (1);
}

// SCRT-L07
FT_TEST(test_scma_runtime_l07)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety_timed(1000U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_mutex_lock());
    const auto status = scma_enable_thread_safety_timed(50U);
    const auto depth = scma_mutex_lock_count();
    const auto unlocked = scma_mutex_unlock();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unlocked);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, status);
    FT_ASSERT_EQ(1U, depth);
    FT_ASSERT_EQ(0U, scma_mutex_lock_count());
    FT_ASSERT(!scma_is_thread_safe_enabled() && !scma_mutex_present_for_test());
    FT_ASSERT(!scma_allocator_transition_pending_for_test());
    return (1);
}

// SCRT-L08
FT_TEST(test_scma_runtime_l08)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, scma_mutex_close());
    FT_ASSERT_EQ(0U, scma_mutex_lock_count());
    return (1);
}

// SCRT-L09
FT_TEST(test_scma_runtime_l09)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, scma_mutex_unlock());
    FT_ASSERT_EQ(0U, scma_mutex_lock_count());
    return (1);
}

// SCRT-L10
FT_TEST(test_scma_runtime_l10)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    const auto block = scma_allocate(4U);
    FT_ASSERT(scma_handle_is_valid(block));
    const uint32_t value = 0xabcdef12U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(block, 0, &value, sizeof(value)));
    target = scma_heap_data_ref();
    extent = scma_heap_capacity_ref();
    FT_ASSERT(target && extent > 0);
    hits = 0;
    clean = FT_FALSE;
    scma_release_for_test = observe_release;
    scma_shutdown();
    scma_release_for_test = ft_nullptr;
    FT_ASSERT_EQ(1U, hits);
    FT_ASSERT(clean);
    FT_ASSERT(!scma_is_initialised());
    return (1);
}

// SCRT-L11
FT_TEST(test_scma_runtime_l11)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    const auto block = scma_allocate(4U);
    FT_ASSERT(scma_handle_is_valid(block));
    const uint32_t value = 0xabcdef12U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(block, 0, &value, sizeof(value)));
    target = scma_blocks_data_ref();
    extent = scma_block_capacity_ref() * sizeof(scma_block);
    FT_ASSERT(target && extent > 0);
    hits = 0;
    clean = FT_FALSE;
    scma_release_for_test = observe_release;
    scma_shutdown();
    scma_release_for_test = ft_nullptr;
    FT_ASSERT_EQ(1U, hits);
    FT_ASSERT(clean);
    FT_ASSERT(!scma_is_initialised());
    return (1);
}

// SCRT-O01
FT_TEST(test_scma_runtime_o01)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    const auto block = scma_allocate(4U);
    FT_ASSERT(scma_handle_is_valid(block));
    const uint32_t value = 0xabcdef12U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(block, 0, &value, sizeof(value)));
    const auto second = scma_allocate(4U);
    FT_ASSERT(scma_handle_is_valid(second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(second, 0, "abcd", 4U));
    FT_ASSERT_EQ(2U, scma_block_capacity_ref());
    scma_fail_first_growth_for_test();
    const auto third = scma_allocate(1U);
    FT_ASSERT_EQ(1U, scma_test_stop_failing_allocations());
    FT_ASSERT_EQ(3U, scma_block_capacity_ref());
    FT_ASSERT(scma_handle_is_valid(third));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(third, 0, "z", 1U));
    char bytes[4] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read(second, 0, bytes, 4U));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abcd", 4U));
    FT_ASSERT_EQ(4U, scma_get_size(block));
    uint32_t copy = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read(block, 0, &copy, sizeof(copy)));
    FT_ASSERT_EQ(value, copy);
    return (1);
}

// SCRT-O02
FT_TEST(test_scma_runtime_o02)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    const auto block = scma_allocate(4U);
    FT_ASSERT(scma_handle_is_valid(block));
    const uint32_t value = 0xabcdef12U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(block, 0, &value, sizeof(value)));
    scma_test_fail_allocations_at(scma_allocation_site::grow_heap);
    const auto rejected = scma_allocate(80U);
    FT_ASSERT_EQ(1U, scma_test_stop_failing_allocations());
    FT_ASSERT(scma_handle_is_invalid(rejected));
    FT_ASSERT_EQ(4U, scma_live_size_ref());
    FT_ASSERT_EQ(4U, scma_get_size(block));
    uint32_t copy = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read(block, 0, &copy, sizeof(copy)));
    FT_ASSERT_EQ(value, copy);
    FT_ASSERT(scma_handle_is_valid(scma_allocate(80U)));
    return (1);
}

// SCRT-O03
FT_TEST(test_scma_runtime_o03)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety_timed(1000U));
    const auto block = scma_allocate(4U);
    FT_ASSERT(scma_handle_is_valid(block));
    const uint32_t value = 0xabcdef12U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(block, 0, &value, sizeof(value)));
    FT_ASSERT_EQ(4U, scma_get_size(block));
    uint32_t copy = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read(block, 0, &copy, sizeof(copy)));
    FT_ASSERT_EQ(value, copy);
    FT_ASSERT(!scma_is_thread_safe_enabled() && !scma_mutex_present_for_test());
    FT_ASSERT(!scma_allocator_transition_pending_for_test());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_free(block));
    FT_ASSERT(!scma_handle_is_valid(block));
    return (1);
}

// SCRT-O04
FT_TEST(test_scma_runtime_o04)
{
    runtime_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_initialize(64U));
    const auto stale = scma_allocate(4U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_free(stale));
    const auto block = scma_allocate(4U);
    FT_ASSERT(scma_handle_is_valid(block));
    const uint32_t value = 0xabcdef12U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(block, 0, &value, sizeof(value)));
    FT_ASSERT_EQ(stale.index, block.index);
    FT_ASSERT(stale.generation != block.generation);
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, scma_resize(stale, 8U));
    FT_ASSERT_EQ(4U, scma_get_size(block));
    uint32_t copy = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read(block, 0, &copy, sizeof(copy)));
    FT_ASSERT_EQ(value, copy);
    return (1);
}
