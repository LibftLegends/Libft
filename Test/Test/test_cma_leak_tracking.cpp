#include "../test_internal.hpp"
#include "test_isolated_case.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/PThread/recursive_mutex.hpp"
#include <cstdio>
#include <cstdlib>
#include <inttypes.h>
#include <unistd.h>

static constexpr ft_size_t page_size = CMA_SMALL_ARENA_MAX_ALLOCATION + 64U;

static ft_bool same_totals(const cma_leak_summary &left,
    const cma_leak_summary &right)
{
    return (left.live_block_count == right.live_block_count
        && left.live_bytes == right.live_bytes
        && left.ignored_block_count == right.ignored_block_count
        && left.ignored_bytes == right.ignored_bytes);
}

static ft_bool check_entries(void *live, ft_size_t size, void *ignored)
{
    cma_leak_summary summary = {};
    if (cma_get_leak_summary(&summary) != FT_ERR_SUCCESS
        || summary.live_block_count == 0U
        || summary.live_block_count > SIZE_MAX / sizeof(cma_leak_entry))
        return (FT_FALSE);
    const ft_size_t capacity = summary.live_block_count;
    cma_leak_entry *entries = static_cast<cma_leak_entry *>(
        std::calloc(capacity, sizeof(cma_leak_entry)));
    if (entries == ft_nullptr)
        return (FT_FALSE);
    ft_size_t count = 0;
    const int32_t status = cma_get_leak_entries(entries, capacity, &count);
    ft_bool valid = status == FT_ERR_SUCCESS && count == capacity;
    ft_size_t matches = 0;
    ft_size_t index = 0;
    while (valid && index < count)
    {
        if (entries[index].memory_pointer == live)
        {
            ++matches;
            valid = entries[index].size == size;
        }
        if (entries[index].memory_pointer == ignored)
            valid = FT_FALSE;
        ++index;
    }
    std::free(entries);
    return (valid && matches == 1U);
}

static ft_bool check_report(void *live, ft_size_t size, void *ignored,
    const cma_leak_summary &summary)
{
    char totals[256];
    char listed[128];
    char excluded[128];
    std::snprintf(totals, sizeof(totals),
        "[cma] leak summary: live_blocks=%" PRIu64 " live_bytes=%" PRIu64
        " ignored_blocks=%" PRIu64 " ignored_bytes=%" PRIu64,
        summary.live_block_count, summary.live_bytes,
        summary.ignored_block_count, summary.ignored_bytes);
    std::snprintf(listed, sizeof(listed), " pointer=%p size=%" PRIu64, live, size);
    std::snprintf(excluded, sizeof(excluded), " pointer=%p size=", ignored);
    if (std::fflush(stdout) != 0)
        return (FT_FALSE);
    FILE *capture = std::tmpfile();
    if (capture == ft_nullptr)
        return (FT_FALSE);
    const int32_t saved = dup(STDOUT_FILENO);
    if (saved < 0 || dup2(fileno(capture), STDOUT_FILENO) < 0)
    {
        if (saved >= 0)
            (void)close(saved);
        (void)std::fclose(capture);
        return (FT_FALSE);
    }
    const int32_t status = cma_report_leaks();
    const int32_t flushed = std::fflush(stdout);
    const int32_t restored = dup2(saved, STDOUT_FILENO);
    const int32_t closed = close(saved);
    ft_bool valid = status == FT_ERR_SUCCESS && flushed == 0 && restored >= 0
        && closed == 0 && std::fseek(capture, 0, SEEK_SET) == 0;
    char line[1024];
    ft_size_t matches = 0;
    ft_size_t records = 0;
    while (valid && std::fgets(line, sizeof(line), capture) != ft_nullptr)
    {
        line[std::strcspn(line, "\r\n")] = '\0';
        if (records == 0U)
            valid = std::strcmp(line, totals) == 0;
        if (std::strstr(line, excluded) != ft_nullptr)
            valid = FT_FALSE;
        const char *entry = std::strstr(line, listed);
        if (entry != ft_nullptr && std::strcmp(entry, listed) == 0)
            ++matches;
        ++records;
    }
    const int32_t read_error = std::ferror(capture);
    return (std::fclose(capture) == 0 && read_error == 0 && valid
        && records > 1U && matches == 1U);
}

static ft_bool check_path(void *block, ft_size_t request)
{
    ft_bool acquired = FT_FALSE;
    const int32_t locked = cma_lock_allocator_arena(&acquired);
    ft_bool correct_path = FT_FALSE;
    if (locked == FT_ERR_SUCCESS)
    {
        correct_path = cma_small_arena_owns_pointer_locked(block)
            == (request <= CMA_SMALL_ARENA_MAX_ALLOCATION);
        if (cma_unlock_allocator(acquired) != FT_ERR_SUCCESS)
            correct_path = FT_FALSE;
    }
    return (correct_path);
}

template <typename Check>
static int32_t check_leak_pair(ft_size_t request, Check check)
{
    cma_leak_summary before = {};
    cma_leak_summary after = {};
    cma_leak_summary cleaned = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    void *live = cma_malloc(request);
    void *ignored = cma_malloc(page_size + 64U);
    const ft_size_t size = cma_alloc_size(live);
    const ft_size_t ignored_size = cma_alloc_size(ignored);
    const ft_bool correct_path = check_path(live, request);
    const ft_bool ready = correct_path && size >= request
        && ignored_size >= page_size + 64U
        && cma_untrack_leak(ignored) == FT_ERR_SUCCESS
        && cma_get_leak_summary(&after) == FT_ERR_SUCCESS;
    const ft_bool valid = ready && check(live, size, ignored, after);
    cma_free(live);
    cma_free(ignored);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&cleaned));
    FT_ASSERT(same_totals(before, cleaned));
    FT_ASSERT(ready);
    FT_ASSERT(valid);
    FT_ASSERT_EQ(before.live_block_count + 1U, after.live_block_count);
    FT_ASSERT_EQ(before.live_bytes + size, after.live_bytes);
    FT_ASSERT_EQ(before.ignored_block_count + 1U, after.ignored_block_count);
    FT_ASSERT_EQ(before.ignored_bytes + ignored_size, after.ignored_bytes);
    return (1);
}

static int32_t check_tracking(ft_size_t request, ft_bool restore)
{
    cma_leak_summary before = {};
    cma_leak_summary ignored = {};
    cma_leak_summary after = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    void *block = cma_malloc(request);
    FT_ASSERT(block != ft_nullptr);
    const ft_size_t size = cma_alloc_size(block);
    std::memcpy(block, "live", 5U);
    const ft_bool correct_path = check_path(block, request);
    const int32_t untracked = cma_untrack_leak(block);
    const int32_t queried = cma_get_leak_summary(&ignored);
    ft_bool valid = cma_alloc_size(block) == size
        && std::memcmp(block, "live", 5U) == 0;
    if (restore)
        valid = valid && cma_track_leak(block) == FT_ERR_SUCCESS
            && cma_get_leak_summary(&after) == FT_ERR_SUCCESS
            && check_entries(block, size, ft_nullptr);
    cma_free(block);
    FT_ASSERT(correct_path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untracked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queried);
    FT_ASSERT(valid);
    FT_ASSERT_EQ(before.live_block_count, ignored.live_block_count);
    FT_ASSERT_EQ(before.live_bytes, ignored.live_bytes);
    FT_ASSERT_EQ(before.ignored_block_count + 1U, ignored.ignored_block_count);
    FT_ASSERT_EQ(before.ignored_bytes + size, ignored.ignored_bytes);
    if (restore)
    {
        ++before.live_block_count;
        before.live_bytes += size;
        FT_ASSERT(same_totals(before, after));
    }
    return (1);
}

template <typename Operation>
static int32_t check_leak_lock_failure(Operation operation)
{
    const ft_bool initial = cma_is_thread_safe_enabled();
    const int32_t setup = cma_enable_thread_safety_timed(1000U);
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t status = operation();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    const int32_t marker = g_cma_last_arena_mutex_error_for_test;
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    const int32_t restored = cma_set_thread_safety(initial);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, marker);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    return (1);
}

static int32_t check_tracking_failure(ft_bool track)
{
    void *block = cma_malloc(page_size);
    FT_ASSERT(block != ft_nullptr);
    cma_leak_summary before = {};
    cma_leak_summary after = {};
    const ft_bool ready = (!track || cma_untrack_leak(block) == FT_ERR_SUCCESS)
        && cma_get_leak_summary(&before) == FT_ERR_SUCCESS;
    const int32_t result = check_leak_lock_failure([block, track]()
    {
        if (track)
            return (cma_track_leak(block));
        return (cma_untrack_leak(block));
    });
    const int32_t queried = cma_get_leak_summary(&after);
    cma_free(block);
    FT_ASSERT(ready);
    FT_ASSERT_EQ(1, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queried);
    FT_ASSERT(same_totals(before, after));
    return (1);
}

// CMA-LEAK-01
FT_TEST(test_cma_leak_summary)
{
    return (check_leak_pair(page_size, [](void *, ft_size_t,
        void *, const cma_leak_summary &)
    {
        return (FT_TRUE);
    }));
}

// CMA-LEAK-04
FT_TEST(test_cma_leak_entries)
{
    return (check_leak_pair(page_size, [](void *live, ft_size_t size,
        void *ignored, const cma_leak_summary &)
    {
        return (check_entries(live, size, ignored));
    }));
}

// CMA-LEAK-10
FT_TEST(test_cma_leak_report)
{
    return (check_leak_pair(page_size, check_report));
}

// CNP-T01
FT_TEST(test_cma_leak_small_summary)
{
    return (check_leak_pair(32U, [](void *, ft_size_t,
        void *, const cma_leak_summary &)
    {
        return (FT_TRUE);
    }));
}

// CNP-T02
FT_TEST(test_cma_leak_small_entries)
{
    return (check_leak_pair(32U, [](void *live, ft_size_t size,
        void *ignored, const cma_leak_summary &)
    {
        return (check_entries(live, size, ignored));
    }));
}

// CNP-T05
FT_TEST(test_cma_leak_small_report)
{
    return (check_leak_pair(32U, check_report));
}

// CMA-LEAK-02
FT_TEST(test_cma_leak_null_summary)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cma_get_leak_summary(ft_nullptr));
    return (1);
}

// CMA-LEAK-05
FT_TEST(test_cma_leak_null_count)
{
    cma_leak_entry entry = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cma_get_leak_entries(&entry, 1U, ft_nullptr));
    return (1);
}

// CMA-LEAK-06
FT_TEST(test_cma_leak_null_entries)
{
    ft_size_t count = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cma_get_leak_entries(ft_nullptr, 1U, &count));
    return (1);
}

// CMA-LEAK-12
FT_TEST(test_cma_leak_untrack_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cma_untrack_leak(ft_nullptr));
    return (1);
}

// CMA-LEAK-13
FT_TEST(test_cma_leak_track_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cma_track_leak(ft_nullptr));
    return (1);
}

// CMA-LEAK-16
FT_TEST(test_cma_leak_untrack_stack)
{
    int32_t value = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, cma_untrack_leak(&value));
    return (1);
}

// CMA-LEAK-17
FT_TEST(test_cma_leak_track_stack)
{
    int32_t value = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, cma_track_leak(&value));
    return (1);
}

// CMA-LEAK-08
FT_TEST(test_cma_leak_insufficient_capacity)
{
    void *block = cma_malloc(page_size);
    FT_ASSERT(block != ft_nullptr);
    cma_leak_summary summary = {};
    const int32_t queried = cma_get_leak_summary(&summary);
    ft_size_t count = 0;
    const int32_t status = cma_get_leak_entries(ft_nullptr, 0U, &count);
    cma_free(block);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queried);
    FT_ASSERT(summary.live_block_count > 0U);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, status);
    FT_ASSERT_EQ(summary.live_block_count, count);
    return (1);
}

// CMA-LEAK-14
FT_TEST(test_cma_leak_untrack)
{
    return (check_tracking(page_size, FT_FALSE));
}

// CMA-LEAK-15
FT_TEST(test_cma_leak_track)
{
    return (check_tracking(page_size, FT_TRUE));
}

// CNP-T03
FT_TEST(test_cma_leak_small_untrack)
{
    return (check_tracking(32U, FT_FALSE));
}

// CNP-T04
FT_TEST(test_cma_leak_small_track)
{
    return (check_tracking(32U, FT_TRUE));
}

// CMA-LEAK-03
FT_TEST(test_cma_leak_summary_lock_failure)
{
    const cma_leak_summary expected = {11U, 22U, 33U, 44U};
    cma_leak_summary summary = expected;
    FT_ASSERT_EQ(1, check_leak_lock_failure([&summary]()
    {
        return (cma_get_leak_summary(&summary));
    }));
    FT_ASSERT(same_totals(expected, summary));
    return (1);
}

// CMA-LEAK-09
FT_TEST(test_cma_leak_entries_lock_failure)
{
    int32_t value = 0;
    cma_leak_entry entry = {&value, 37U};
    ft_size_t count = 42U;
    FT_ASSERT_EQ(1, check_leak_lock_failure([&]()
    {
        return (cma_get_leak_entries(&entry, 1U, &count));
    }));
    FT_ASSERT_EQ(42U, count);
    FT_ASSERT(entry.memory_pointer == &value);
    FT_ASSERT_EQ(37U, entry.size);
    return (1);
}

// CMA-LEAK-11
FT_TEST(test_cma_leak_report_lock_failure)
{
    FT_ASSERT_EQ(0, std::fflush(stdout));
    FILE *capture = std::tmpfile();
    FT_ASSERT(capture != ft_nullptr);
    const int32_t saved = dup(STDOUT_FILENO);
    if (saved < 0 || dup2(fileno(capture), STDOUT_FILENO) < 0)
    {
        if (saved >= 0)
            (void)close(saved);
        (void)std::fclose(capture);
        return (0);
    }
    const ft_bool initial = cma_is_thread_safe_enabled();
    const int32_t setup = cma_enable_thread_safety_timed(1000U);
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = cma_report_leaks();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    const int32_t marker = g_cma_last_arena_mutex_error_for_test;
    g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;
    const int32_t mode_status = cma_set_thread_safety(initial);
    const int32_t flushed = std::fflush(stdout);
    const int32_t restored = dup2(saved, STDOUT_FILENO);
    const int32_t closed = close(saved);
    const int32_t seek = std::fseek(capture, 0, SEEK_END);
    const auto length = std::ftell(capture);
    const int32_t finished = std::fclose(capture);
    FT_ASSERT(restored >= 0);
    FT_ASSERT_EQ(0, closed);
    FT_ASSERT_EQ(0, flushed);
    FT_ASSERT_EQ(0, seek);
    FT_ASSERT_EQ(0, length);
    FT_ASSERT_EQ(0, finished);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mode_status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, marker);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    return (1);
}

// CMA-LEAK-20
FT_TEST(test_cma_leak_untrack_lock_failure)
{
    return (check_tracking_failure(FT_FALSE));
}

// CMA-LEAK-21
FT_TEST(test_cma_leak_track_lock_failure)
{
    return (check_tracking_failure(FT_TRUE));
}

FT_TEST(test_cma_leak_small_reuse_clears_ignored)
{
    cma_leak_summary before = {};
    cma_leak_summary after = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    void *block = cma_malloc(48U);
    FT_ASSERT(block != ft_nullptr);
    const uintptr_t address = reinterpret_cast<uintptr_t>(block);
    const int32_t untracked = cma_untrack_leak(block);
    cma_free(block);
    void *replacement = cma_malloc(48U);
    const ft_bool reused = reinterpret_cast<uintptr_t>(replacement) == address;
    const ft_bool listed = reused && check_entries(replacement, 48U, ft_nullptr);
    cma_free(replacement);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&after));
    FT_ASSERT(same_totals(before, after));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, untracked);
    FT_ASSERT(reused);
    FT_ASSERT(listed);
    return (1);
}

FT_TEST(test_cma_leak_small_resize_replaces_entry)
{
    cma_leak_summary before = {};
    cma_leak_summary after = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    void *block = cma_malloc(16U);
    FT_ASSERT(block != ft_nullptr);
    void *replacement = cma_realloc(block, 73U);
    if (replacement == ft_nullptr)
    {
        cma_free(block);
        return (0);
    }
    const ft_size_t size = cma_alloc_size(replacement);
    const ft_bool listed = check_entries(replacement, size, ft_nullptr);
    const int32_t status = cma_get_leak_summary(&after);
    cma_free(replacement);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(listed);
    FT_ASSERT(size >= 73U);
    FT_ASSERT_EQ(before.live_block_count + 1U, after.live_block_count);
    FT_ASSERT_EQ(before.live_bytes + size, after.live_bytes);
    return (1);
}

FT_TEST(test_cma_leak_aligned_small_ignored_report)
{
    void *block = cma_aligned_alloc(128U, 48U);
    FT_ASSERT(block != ft_nullptr);
    void *live = cma_malloc(32U);
    cma_leak_summary summary = {};
    const ft_bool valid = live != ft_nullptr && check_path(block, 48U)
        && cma_untrack_leak(block) == FT_ERR_SUCCESS
        && cma_get_leak_summary(&summary) == FT_ERR_SUCCESS
        && check_report(live, cma_alloc_size(live), block, summary);
    cma_free(block);
    cma_free(live);
    FT_ASSERT(valid);
    return (1);
}


// Run before the shared runner creates persistent allocations.
static int32_t check_empty_leak_entries()
{
    cma_leak_summary summary = {};
    ft_size_t count = SIZE_MAX;

    const int32_t status = cma_get_leak_summary(&summary);
    if (status != FT_ERR_SUCCESS || summary.live_block_count != 0U)
    {
        std::fprintf(stderr, "Initial CMA summary status=%" PRId32
            " live_blocks=%" PRIu64 " live_bytes=%" PRIu64 "\n",
            status, summary.live_block_count, summary.live_bytes);
        return (1);
    }
    if (cma_get_leak_entries(ft_nullptr, 0U, &count) != FT_ERR_SUCCESS || count != 0U)
        return (2);
    return (0);
}

static ft_bool retained_free_block(void *address)
{
    ft_bool acquired = FT_FALSE;
    if (cma_lock_allocator(&acquired) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const Block *block = cma_find_block_for_pointer(address);
    const ft_bool retained = block && cma_block_is_free(block)
        && block->prev && !cma_block_is_free(block->prev)
        && block->next && !cma_block_is_free(block->next);
    cma_unlock_allocator(acquired);
    return (retained);
}

int32_t cma_leak_child(int32_t id)
{
    if (id == 7)
        return (check_empty_leak_entries());
    if (id != 18 && id != 19)
        return (3);
    // Keep both neighbours allocated so the middle block cannot coalesce.
    void *left = cma_malloc(page_size);
    void *middle = cma_malloc(page_size);
    void *right = cma_malloc(page_size);
    int32_t result = 4;
    if (left && middle && right)
    {
        cma_free(middle);
        result = 5;
        if (retained_free_block(middle))
        {
            int32_t status;
            if (id == 18)
                status = cma_untrack_leak(middle);
            else
                status = cma_track_leak(middle);
            result = 6;
            if (status == FT_ERR_INVALID_HANDLE && retained_free_block(middle))
                result = 0;
        }
    }
    else if (middle)
        cma_free(middle);
    if (right)
        cma_free(right);
    if (left)
        cma_free(left);
    return (result);
}

// CMA-LEAK-07
FT_TEST(test_cma_leak_empty_entries)
{
    FT_ASSERT_EQ(0, run_isolated_case(7, isolated_cma_leak));
    return (1);
}

// CMA-LEAK-18
FT_TEST(test_cma_leak_untrack_freed_block)
{
    FT_ASSERT_EQ(0, run_isolated_case(18, isolated_cma_leak));
    return (1);
}

// CMA-LEAK-19
FT_TEST(test_cma_leak_track_freed_block)
{
    FT_ASSERT_EQ(0, run_isolated_case(19, isolated_cma_leak));
    return (1);
}
