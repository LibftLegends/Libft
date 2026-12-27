#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Threading/task_scheduler_tracing.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_isolated_case.hpp"
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <thread>

namespace
{
thread_local char trace_log[32];
thread_local ft_size_t used;
thread_local int32_t mutation_status;

struct trace_scope
{
    trace_scope()
    {
        task_scheduler_trace_destroy_for_tests();
        used = 0;
        trace_log[0] = 0;
        mutation_status = -1;
    }

    ~trace_scope()
    {
        task_scheduler_trace_destroy_for_tests();
    }
};

template <char Id>
void record(const ft_task_trace_event &)
{
    if (used < sizeof(trace_log) - 1U)
    {
        trace_log[used++] = Id;
        trace_log[used] = 0;
    }
}

void remove_self(const ft_task_trace_event &event)
{
    record<'r'>(event);
    mutation_status = task_scheduler_unregister_trace_sink(remove_self);
}

void add_next(const ft_task_trace_event &event)
{
    record<'s'>(event);
    if (mutation_status == -1)
        mutation_status = task_scheduler_register_trace_sink(record<'b'>);
}

int32_t mutate_registry(int32_t id)
{
    trace_scope registry;
    task_scheduler_trace_sink sink = remove_self;
    if (id == 13)
        sink = add_next;
    if (task_scheduler_register_trace_sink(sink) || task_scheduler_register_trace_sink(record<'a'>))
        return (1);
    task_scheduler_trace_emit({});
    if (mutation_status || used != 2U)
        return (2);
    task_scheduler_trace_emit({});
    if (id == 12)
        return (std::strcmp(trace_log, "raa") != 0);
    return (std::strcmp(trace_log, "sasab") != 0);
}
}

int32_t trace_child(int32_t id)
{
    std::atomic<bool> done{false};
    std::thread watchdog([&]() {
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(5);
        while (!done.load())
        {
            if (std::chrono::steady_clock::now() >= limit)
                std::_Exit(42);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    });
    const auto result = mutate_registry(id);
    done.store(true);
    watchdog.join();
    return (result);
}

// TH-TR-01
FT_TEST(test_threading_trace_01)
{
    trace_scope registry;
    FT_ASSERT_EQ(-1, task_scheduler_register_trace_sink(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, task_scheduler_trace_get_error());
    FT_ASSERT(!task_scheduler_trace_has_sinks());
    return (1);
}

// TH-TR-02
FT_TEST(test_threading_trace_02)
{
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(-1, task_scheduler_unregister_trace_sink(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, task_scheduler_trace_get_error());
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "a"));
    return (1);
}

// TH-TR-03
FT_TEST(test_threading_trace_03)
{
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(-1, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, task_scheduler_trace_get_error());
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "a"));
    return (1);
}

// TH-TR-04
FT_TEST(test_threading_trace_04)
{
    trace_scope registry;
    FT_ASSERT_EQ(-1, task_scheduler_unregister_trace_sink(record<'b'>));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, task_scheduler_trace_get_error());
    FT_ASSERT(!task_scheduler_trace_has_sinks());
    return (1);
}

// TH-TR-05
FT_TEST(test_threading_trace_05)
{
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'c'>));
    FT_ASSERT_EQ(-1, task_scheduler_unregister_trace_sink(record<'b'>));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, task_scheduler_trace_get_error());
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "ac"));
    return (1);
}

// TH-TR-06
FT_TEST(test_threading_trace_06)
{
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(0, task_scheduler_unregister_trace_sink(record<'a'>));
    FT_ASSERT(!task_scheduler_trace_has_sinks());
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, ""));
    return (1);
}

// TH-TR-07
FT_TEST(test_threading_trace_07)
{
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'b'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'c'>));
    FT_ASSERT_EQ(0, task_scheduler_unregister_trace_sink(record<'b'>));
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "ac"));
    return (1);
}

// TH-TR-08
FT_TEST(test_threading_trace_08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    trace_scope registry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.reallocation_attempts);
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "a"));
    return (1);
}

// TH-TR-09
FT_TEST(test_threading_trace_09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'b'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'c'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'d'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'e'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'f'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'g'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'h'>));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(-1, task_scheduler_register_trace_sink(record<'i'>));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size >= 9U * sizeof(task_scheduler_trace_sink));
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "abcdefgh"));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'i'>));
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "abcdefghabcdefghi"));
    return (1);
}

// TH-TR-10
FT_TEST(test_threading_trace_10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'b'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'c'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'d'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'e'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'f'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'g'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'h'>));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "abcdefgh"));
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.reallocation_attempts);
    return (1);
}

// TH-TR-11
FT_TEST(test_threading_trace_11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'b'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'c'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'d'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'e'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'f'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'g'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'h'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'i'>));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(9U * sizeof(task_scheduler_trace_sink), heap.control.denied_size);
    FT_ASSERT_EQ(0, std::strcmp(trace_log, ""));
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "abcdefghi"));
    return (1);
}

// TH-TR-12
FT_TEST(test_threading_trace_12)
{
    FT_ASSERT_EQ(0, run_isolated_case(12, isolated_trace));
    return (1);
}

// TH-TR-13
FT_TEST(test_threading_trace_13)
{
    FT_ASSERT_EQ(0, run_isolated_case(13, isolated_trace));
    return (1);
}

// TH-TR-14
FT_TEST(test_threading_trace_14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    trace_scope registry;
    FT_ASSERT_EQ(-1, task_scheduler_register_trace_sink(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, task_scheduler_trace_get_error());
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, ""));
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.reallocation_attempts);
    return (1);
}

// TH-TR-15
FT_TEST(test_threading_trace_15)
{
    trace_scope registry;
    FT_ASSERT_EQ(-1, task_scheduler_unregister_trace_sink(record<'b'>));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(task_scheduler_trace_get_error_str(), ft_strerror(FT_ERR_NOT_FOUND)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, task_scheduler_trace_get_error());
    return (1);
}

// TH-TR-16
FT_TEST(test_threading_trace_16)
{
    trace_scope registry;
    FT_ASSERT_EQ(-1, task_scheduler_register_trace_sink(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, task_scheduler_trace_get_error());
    int32_t other = FT_ERR_SUCCESS;
    std::thread worker([&]() {
        (void)task_scheduler_unregister_trace_sink(record<'b'>);
        other = task_scheduler_trace_get_error();
    });
    worker.join();
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, other);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, task_scheduler_trace_get_error());
    return (1);
}

// TH-TR-17
FT_TEST(test_threading_trace_17)
{
    trace_scope registry;
    const auto original = task_scheduler_trace_push_span(17U);
    FT_ASSERT_EQ(0ULL, original);
    const auto previous = task_scheduler_trace_push_span(29U);
    FT_ASSERT_EQ(17ULL, previous);
    FT_ASSERT_EQ(29ULL, task_scheduler_trace_current_span());
    task_scheduler_trace_pop_span(previous);
    FT_ASSERT_EQ(17ULL, task_scheduler_trace_current_span());
    task_scheduler_trace_pop_span(original);
    FT_ASSERT_EQ(0ULL, task_scheduler_trace_current_span());
    return (1);
}

// TH-TR-18
FT_TEST(test_threading_trace_18)
{
    trace_scope registry;
    (void)task_scheduler_trace_push_span(17U);
    uint64_t initial = 1U;
    std::thread worker([&]() {
        initial = task_scheduler_trace_current_span();
        (void)task_scheduler_trace_push_span(99U);
    });
    worker.join();
    FT_ASSERT_EQ(0U, initial);
    FT_ASSERT_EQ(17ULL, task_scheduler_trace_current_span());
    return (1);
}

// TH-TR-19
FT_TEST(test_threading_trace_19)
{
    trace_scope registry;
    uint64_t ids[32] = {};
    std::atomic<bool> start{false};
    auto generate = [&](uint32_t index) {
        while (!start.load())
            std::this_thread::yield();
        while (index < 32U)
        {
            ids[index] = task_scheduler_trace_generate_span_id();
            index += 2U;
        }
    };
    std::thread worker(generate, 1U);
    start.store(true);
    generate(0U);
    worker.join();
    uint32_t i = 0;
    while (i < 32U)
    {
        FT_ASSERT(ids[i] != 0U);
        uint32_t j = 0;
        while (j < i)
        {
            FT_ASSERT(ids[i] != ids[j]);
            ++j;
        }
        ++i;
    }
    return (1);
}

// TH-TR-20
FT_TEST(test_threading_trace_20)
{
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    (void)task_scheduler_trace_push_span(17U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_reset_for_tests());
    FT_ASSERT(!task_scheduler_trace_has_sinks());
    FT_ASSERT_EQ(0ULL, task_scheduler_trace_current_span());
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'b'>));
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "b"));
    return (1);
}

// TH-TR-21
FT_TEST(test_threading_trace_21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    trace_scope registry;
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'b'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'c'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'d'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'e'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'f'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'g'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'h'>));
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'i'>));
    (void)task_scheduler_trace_push_span(17U);
    FT_ASSERT(heap.control.allocation_slots > 0);
    task_scheduler_trace_destroy_for_tests();
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!task_scheduler_trace_has_sinks());
    FT_ASSERT_EQ(0ULL, task_scheduler_trace_current_span());
    FT_ASSERT_EQ(0, task_scheduler_register_trace_sink(record<'a'>));
    task_scheduler_trace_emit({});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, task_scheduler_trace_get_error());
    FT_ASSERT_EQ(0, std::strcmp(trace_log, "a"));
    return (1);
}
