#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/Time/time.hpp"

namespace
{
thread_local uint32_t chunks[2]{};
thread_local int32_t calls{};
thread_local int32_t yields{};

int32_t scripted_sleep(uint32_t duration)
{
    if (calls < 2)
        chunks[calls] = duration;
    ++calls;
    return (0);
}

int32_t scripted_yield()
{
    ++yields;
    return (0);
}

int64_t scripted_now()
{
    return (900);
}
}

#define pt_thread_sleep scripted_sleep
#define pt_thread_yield scripted_yield
#define time_monotonic scripted_now
#define ft_this_thread_sleep_for observed_sleep_for
#define ft_this_thread_sleep_until observed_sleep_until
#define ft_this_thread_yield observed_yield
#define ft_this_thread_get_id observed_thread_id
#include "../../Modules/Concurrency/PThread/concurrency_pthread_this_thread.cpp"
#undef ft_this_thread_get_id
#undef ft_this_thread_yield
#undef ft_this_thread_sleep_until
#undef ft_this_thread_sleep_for
#undef time_monotonic
#undef pt_thread_yield
#undef pt_thread_sleep

// PTU-10
FT_TEST(test_pthread_atomic_load)
{
    std::atomic<int32_t> value{-12};
    FT_ASSERT_EQ(-12, pt_atomic_load(value));
    FT_ASSERT_EQ(-12, value.load());
    return (1);
}

// PTU-11
FT_TEST(test_pthread_atomic_store)
{
    std::atomic<int32_t> value{-12};
    pt_atomic_store(value, 34);
    FT_ASSERT_EQ(34, value.load());
    return (1);
}

// PTU-12
FT_TEST(test_pthread_atomic_fetch_add)
{
    std::atomic<int32_t> value{-12};
    FT_ASSERT_EQ(-12, pt_atomic_fetch_add(value, 46));
    FT_ASSERT_EQ(34, value.load());
    return (1);
}

// PTU-13
FT_TEST(test_pthread_atomic_exchange_match)
{
    std::atomic<int32_t> value{-12};
    int32_t expected = -12;
    FT_ASSERT(pt_atomic_compare_exchange(value, expected, 34));
    FT_ASSERT_EQ(-12, expected);
    FT_ASSERT_EQ(34, value.load());
    return (1);
}

// PTU-14
FT_TEST(test_pthread_atomic_exchange_miss)
{
    std::atomic<int32_t> value{-12};
    int32_t expected = 0;
    FT_ASSERT(!pt_atomic_compare_exchange(value, expected, 34));
    FT_ASSERT_EQ(-12, expected);
    FT_ASSERT_EQ(-12, value.load());
    return (1);
}

// PTU-15
FT_TEST(test_pthread_current_thread_id)
{
    FT_ASSERT_EQ(pt_thread_self(), ft_this_thread_get_id().native_id);
    return (1);
}

// PTU-16
FT_TEST(test_pthread_sleep_negative)
{
    calls = 0;
    observed_sleep_for({ft_nullptr, FT_FALSE, -1});
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// PTU-17
FT_TEST(test_pthread_sleep_zero)
{
    calls = 0;
    observed_sleep_for({ft_nullptr, FT_FALSE, 0});
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// PTU-18
FT_TEST(test_pthread_sleep_positive)
{
    calls = 0;
    observed_sleep_for({ft_nullptr, FT_FALSE, 41});
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(41U, chunks[0]);
    return (1);
}

// PTU-19
FT_TEST(test_pthread_sleep_split)
{
    calls = 0;
    observed_sleep_for({ft_nullptr, FT_FALSE, INT64_C(4294967301)});
    FT_ASSERT_EQ(2, calls);
    FT_ASSERT_EQ(UINT32_MAX - 1U, chunks[0]);
    FT_ASSERT_EQ(7U, chunks[1]);
    return (1);
}

// PTU-20
FT_TEST(test_pthread_sleep_now)
{
    calls = 0;
    observed_sleep_until({ft_nullptr, FT_FALSE, 900});
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// PTU-21
FT_TEST(test_pthread_sleep_future)
{
    calls = 0;
    observed_sleep_until({ft_nullptr, FT_FALSE, 942});
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(42U, chunks[0]);
    return (1);
}

// PTU-22
FT_TEST(test_pthread_yield_once)
{
    yields = 0;
    observed_yield();
    FT_ASSERT_EQ(1, yields);
    return (1);
}
