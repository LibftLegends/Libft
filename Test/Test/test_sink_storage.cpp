#include "../test_internal.hpp"
#include "../../Modules/Sink/sink_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <atomic>
#include <chrono>
#include <thread>

struct sink_probe
{
    void *records[8];
    void *buffer;
    std::size_t record_bytes;
    std::size_t buffer_bytes;
    int32_t attempts;
    int32_t resizes;
    int32_t releases;
    int32_t buffer_releases;
    ft_bool invalid_release;
    ft_bool deny_record;
    ft_bool deny_resize;
};

static thread_local sink_probe g_probe;

static void *sink_probe_allocate(std::size_t bytes)
{
    g_probe.record_bytes = bytes;
    g_probe.attempts++;
    if (g_probe.deny_record || g_probe.attempts > 8)
        return (ft_nullptr);
    void *memory = std::malloc(bytes);
    g_probe.records[g_probe.attempts - 1] = memory;
    return (memory);
}

static void *sink_probe_resize(void *memory, std::size_t bytes)
{
    g_probe.buffer_bytes = bytes;
    g_probe.resizes++;
    if (memory != g_probe.buffer)
        g_probe.invalid_release = FT_TRUE;
    if (g_probe.deny_resize)
        return (ft_nullptr);
    void *block = std::realloc(memory, bytes);
    if (block != ft_nullptr)
        g_probe.buffer = block;
    return (block);
}

static void sink_probe_free_buffer(void *memory)
{
    if (memory != g_probe.buffer || memory == ft_nullptr)
    {
        g_probe.invalid_release = FT_TRUE;
        return ;
    }
    g_probe.buffer_releases++;
    g_probe.buffer = ft_nullptr;
    std::free(memory);
    return ;
}

static void sink_probe_free_record(void *memory)
{
    int32_t index = 0;
    while (index < 8)
    {
        if (memory != ft_nullptr && memory == g_probe.records[index])
        {
            g_probe.records[index] = ft_nullptr;
            g_probe.releases++;
            std::free(memory);
            return ;
        }
        index++;
    }
    g_probe.invalid_release = FT_TRUE;
    return ;
}

struct sink_fixture
{
    sink_fixture()
    {
        sink_clear();
        g_probe = {};
        sink_test_hooks::allocate_record = sink_probe_allocate;
        sink_test_hooks::release_record = sink_probe_free_record;
        sink_test_hooks::resize = sink_probe_resize;
        sink_test_hooks::release = sink_probe_free_buffer;
    }

    ~sink_fixture()
    {
        sink_test_hooks::fail_next_lock = FT_FALSE;
        sink_test_hooks::allocate_record = ft_nullptr;
        sink_test_hooks::release_record = ft_nullptr;
        sink_test_hooks::resize = ft_nullptr;
        sink_test_hooks::release = ft_nullptr;
        sink_clear();
    }
};

static ft_bool sink_has_count(ft_size_t expected)
{
    ft_size_t count = 99U;
    return (sink_get_record_count(&count) == FT_ERR_SUCCESS && count == expected);
}

// SNK-S01
FT_TEST(test_sink_counted_empty_span)
{
    sink_fixture fixture;
    sink_record item{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(12, "ignored", 0U));
    FT_ASSERT(sink_has_count(1U));
    FT_ASSERT_EQ(sizeof(sink_record) + 1U, g_probe.record_bytes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(0U, &item));
    FT_ASSERT_EQ(12, item.level);
    FT_ASSERT(item.message != ft_nullptr);
    FT_ASSERT_EQ('\0', item.message[0]);
    return (1);
}

// SNK-BR-01
FT_TEST(test_sink_counted_null_before_allocation)
{
    sink_fixture fixture;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sink_record_message(3, ft_nullptr, 2U));
    FT_ASSERT_EQ(0, g_probe.attempts);
    FT_ASSERT_EQ(0, g_probe.resizes);
    FT_ASSERT(sink_has_count(0U));
    return (1);
}

static int32_t sink_lookup_failure(ft_bool fail_lock)
{
    sink_fixture fixture;
    const char seed[] = "seed";
    sink_record item{47, seed};
    ft_size_t index = 1U;
    int32_t expected = FT_ERR_OUT_OF_RANGE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(7, "first"));
    if (fail_lock)
    {
        index = 0U;
        expected = FT_ERR_INTERNAL;
        sink_test_hooks::fail_next_lock = FT_TRUE;
    }
    FT_ASSERT_EQ(expected, sink_get_record(index, &item));
    FT_ASSERT_EQ(47, item.level);
    FT_ASSERT(item.message == seed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(0U, &item));
    FT_ASSERT_EQ(7, item.level);
    return (1);
}

// SNK-BR-02
FT_TEST(test_sink_positive_index_preserves_output)
{
    return (sink_lookup_failure(FT_FALSE));
}

// SNK-BR-03
FT_TEST(test_sink_counted_embedded_null)
{
    sink_fixture fixture;
    sink_record item{};
    const char bytes[] = {'a', '\0', 'b'};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(6, bytes, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(0U, &item));
    FT_ASSERT_EQ(sizeof(sink_record) + 4U, g_probe.record_bytes);
    FT_ASSERT(item.message != ft_nullptr);
    FT_ASSERT_EQ(0, std::memcmp(item.message, "a\0b", 4U));
    return (1);
}

static int32_t sink_append_failure(ft_bool deny_record, ft_bool deny_resize)
{
    sink_fixture fixture;
    sink_record before[4]{};
    sink_record after{};
    ft_size_t index = 0U;
    const char *values[] = {"first", "second", "third", "fourth"};

    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(5, values[index]));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(index, &before[index]));
        index++;
    }
    FT_ASSERT_EQ(1, g_probe.resizes);
    FT_ASSERT_EQ(4U * sizeof(sink_record *), g_probe.buffer_bytes);
    void *buffer = g_probe.buffer;
    int32_t expected = FT_ERR_NO_MEMORY;
    if (!deny_record && !deny_resize)
    {
        sink_test_hooks::fail_next_lock = FT_TRUE;
        expected = FT_ERR_INTERNAL;
    }
    g_probe.deny_record = deny_record;
    g_probe.deny_resize = deny_resize;
    const int32_t result = sink_record_message(9, "fifth");
    g_probe.deny_record = FT_FALSE;
    g_probe.deny_resize = FT_FALSE;
    FT_ASSERT_EQ(expected, result);
    FT_ASSERT_EQ(5, g_probe.attempts);
    FT_ASSERT_EQ(sizeof(sink_record) + 6U, g_probe.record_bytes);
    FT_ASSERT_EQ(FT_FALSE, g_probe.invalid_release);
    FT_ASSERT(g_probe.buffer == buffer);
    FT_ASSERT_EQ(0, g_probe.buffer_releases);
    if (deny_resize)
    {
        FT_ASSERT_EQ(2, g_probe.resizes);
        FT_ASSERT_EQ(8U * sizeof(sink_record *), g_probe.buffer_bytes);
    }
    else
        FT_ASSERT_EQ(1, g_probe.resizes);
    if (deny_record)
        FT_ASSERT_EQ(0, g_probe.releases);
    else
        FT_ASSERT_EQ(1, g_probe.releases);
    FT_ASSERT(g_probe.records[4] == ft_nullptr);
    FT_ASSERT(sink_has_count(4U));
    index = 0U;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(index, &after));
        FT_ASSERT(after.message == before[index].message);
        FT_ASSERT_EQ(5, after.level);
        FT_ASSERT_EQ(0, ft_strcmp(values[index], after.message));
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(9, "fifth"));
    FT_ASSERT(sink_has_count(5U));
    return (1);
}

// SNK-BR-04
FT_TEST(test_sink_record_allocation_failure)
{
    return (sink_append_failure(FT_TRUE, FT_FALSE));
}

// SNK-BR-05
FT_TEST(test_sink_initial_index_denial_frees_record)
{
    sink_fixture fixture;

    g_probe.deny_resize = FT_TRUE;
    const int32_t result = sink_record_message(8, "one");
    g_probe.deny_resize = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(1, g_probe.attempts);
    FT_ASSERT_EQ(1, g_probe.resizes);
    FT_ASSERT_EQ(4U * sizeof(sink_record *), g_probe.buffer_bytes);
    FT_ASSERT_EQ(1, g_probe.releases);
    FT_ASSERT_EQ(FT_FALSE, g_probe.invalid_release);
    FT_ASSERT(g_probe.records[0] == ft_nullptr);
    FT_ASSERT(sink_has_count(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(8, "retry"));
    FT_ASSERT(sink_has_count(1U));
    return (1);
}

// SNK-BR-06
FT_TEST(test_sink_index_growth_denial_preserves_records)
{
    return (sink_append_failure(FT_FALSE, FT_TRUE));
}

// SNK-BR-07
FT_TEST(test_sink_append_lock_failure_releases_candidate)
{
    return (sink_append_failure(FT_FALSE, FT_FALSE));
}

// SNK-BR-08
FT_TEST(test_sink_count_lock_failure_preserves_output)
{
    sink_fixture fixture;
    ft_size_t count = 37U;

    sink_test_hooks::fail_next_lock = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, sink_get_record_count(&count));
    FT_ASSERT_EQ(37U, count);
    FT_ASSERT(sink_has_count(0U));
    return (1);
}

// SNK-BR-09
FT_TEST(test_sink_get_lock_failure_preserves_output)
{
    return (sink_lookup_failure(FT_TRUE));
}

// SNK-BR-10
FT_TEST(test_sink_clear_lock_failure_preserves_storage)
{
    sink_fixture fixture;
    sink_record before{};
    sink_record after{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(3, "kept"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(0U, &before));
    sink_test_hooks::fail_next_lock = FT_TRUE;
    sink_clear();
    FT_ASSERT_EQ(0, g_probe.releases);
    FT_ASSERT_EQ(0, g_probe.buffer_releases);
    FT_ASSERT(sink_has_count(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(0U, &after));
    FT_ASSERT(before.message == after.message);
    FT_ASSERT_EQ(0, ft_strcmp("kept", after.message));
    sink_clear();
    FT_ASSERT(sink_has_count(0U));
    FT_ASSERT_EQ(1, g_probe.releases);
    FT_ASSERT_EQ(1, g_probe.buffer_releases);
    return (1);
}

// SNK-BR-11
FT_TEST(test_sink_clear_releases_each_block_once)
{
    sink_fixture fixture;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(1, "a"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(2, "b"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(3, "c"));
    sink_clear();
    FT_ASSERT_EQ(3, g_probe.attempts);
    FT_ASSERT_EQ(1, g_probe.resizes);
    FT_ASSERT_EQ(3, g_probe.releases);
    FT_ASSERT_EQ(1, g_probe.buffer_releases);
    FT_ASSERT(g_probe.buffer == ft_nullptr);
    FT_ASSERT(g_probe.records[0] == ft_nullptr && g_probe.records[1] == ft_nullptr
        && g_probe.records[2] == ft_nullptr);
    FT_ASSERT(sink_has_count(0U));
    sink_clear();
    FT_ASSERT_EQ(FT_FALSE, g_probe.invalid_release);
    FT_ASSERT_EQ(3, g_probe.releases);
    FT_ASSERT_EQ(1, g_probe.buffer_releases);
    return (1);
}

static std::atomic<int32_t> g_sink_stage{0};

static ft_bool sink_wait_stage(int32_t stage)
{
    const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (g_sink_stage.load() != stage)
    {
        if (std::chrono::steady_clock::now() >= limit)
            return (FT_FALSE);
        std::this_thread::yield();
    }
    return (FT_TRUE);
}

static void sink_pause_detached()
{
    g_sink_stage.store(1);
    if (!sink_wait_stage(2))
        g_sink_stage.store(-1);
    else
        g_sink_stage.store(3);
    return ;
}

static void sink_clear_worker()
{
    sink_test_hooks::after_detach = sink_pause_detached;
    sink_clear();
    sink_test_hooks::after_detach = ft_nullptr;
    return ;
}

// SNK-BR-12
FT_TEST(test_sink_append_during_detached_clear)
{
    sink_record item{};
    int32_t result = FT_ERR_INTERNAL;

    sink_clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_record_message(1, "old"));
    g_sink_stage.store(0);
    std::thread worker(sink_clear_worker);
    const ft_bool paused = sink_wait_stage(1);
    if (paused)
        result = sink_record_message(2, "new");
    int32_t expected = 1;
    const ft_bool resumed = g_sink_stage.compare_exchange_strong(expected, 2);
    worker.join();
    FT_ASSERT(paused && resumed && g_sink_stage.load() == 3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(sink_has_count(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink_get_record(0U, &item));
    FT_ASSERT_EQ(2, item.level);
    FT_ASSERT_EQ(0, ft_strcmp("new", item.message));
    sink_clear();
    return (1);
}
