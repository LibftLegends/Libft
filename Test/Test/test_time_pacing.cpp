#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time_timer.hpp"
#include "../../Modules/Time/time_fps.hpp"
#include "../../Modules/Time/time_pacing_test_hooks.hpp"
#include "test_cma_failure_injection.hpp"
#include <cmath>

namespace
{
thread_local int64_t instant;
thread_local int32_t pacing_reads;
thread_local int32_t pacing_sleeps;
thread_local uint32_t chunks[2];

static std::chrono::steady_clock::time_point at_ms(int64_t value)
{
    return (std::chrono::steady_clock::time_point(std::chrono::milliseconds(value)));
}

static std::chrono::steady_clock::time_point pacing_now() noexcept
{
    ++pacing_reads;
    return (at_ms(instant));
}

static void pacing_sleep(uint32_t duration)
{
    if (pacing_sleeps < 2)
        chunks[pacing_sleeps] = duration;
    ++pacing_sleeps;
    instant += duration;
}

struct pacing_scope
{
    decltype(g_time_pacing_now) saved_now = g_time_pacing_now;
    decltype(g_time_pacing_sleep) saved_sleep = g_time_pacing_sleep;

    pacing_scope()
    {
        instant = 100;
        pacing_reads = 0;
        pacing_sleeps = 0;
        chunks[0] = 0;
        chunks[1] = 0;
        g_time_pacing_now = pacing_now;
        g_time_pacing_sleep = pacing_sleep;
    }

    ~pacing_scope()
    {
        g_time_pacing_now = saved_now;
        g_time_pacing_sleep = saved_sleep;
    }
};

template <typename Owner>
static int32_t check_reenable(Owner &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *original = owner._mutex;
    FT_ASSERT(original != ft_nullptr);
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto status = owner.enable_thread_safety();
    const auto attempts = control.allocation_attempts;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT(original == owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original->lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original->unlock());
    return (1);
}

template <typename Owner>
static int32_t check_disable(Owner &owner)
{
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto enabled = owner.enable_thread_safety();
    ft_bool tracked = FT_FALSE;
    ft_size_t index = 0;
    while (index < control.allocation_slots)
    {
        if (control.allocations[index].memory_pointer == owner._mutex)
            tracked = FT_TRUE;
        ++index;
    }
    const auto disabled = owner.disable_thread_safety();
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, enabled);
    FT_ASSERT_EQ(FT_TRUE, tracked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, disabled);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}
}

// TOP-01
FT_TEST(test_time_pacing_start_lock)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10LL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.enable_thread_safety());
    pacing_reads = 0;
    instant = 103;
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    timer.start(30);
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(10LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-02
FT_TEST(test_time_pacing_update_lock)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10LL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.enable_thread_safety());
    pacing_reads = 0;
    instant = 103;
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = timer.update();
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(10LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-03
FT_TEST(test_time_pacing_add_lock)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10LL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.enable_thread_safety());
    pacing_reads = 0;
    instant = 103;
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = timer.add_time(3);
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(10LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-04
FT_TEST(test_time_pacing_remove_lock)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10LL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.enable_thread_safety());
    pacing_reads = 0;
    instant = 103;
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = timer.remove_time(3);
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(10LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-05
FT_TEST(test_time_pacing_sleep_lock)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10LL);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.enable_thread_safety());
    pacing_reads = 0;
    instant = 103;
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    timer.sleep_remaining();
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(10LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-06
FT_TEST(test_time_pacing_negative_add)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10LL);
    pacing_reads = 0;
    instant = 103;
    const auto result = timer.add_time(-1);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(10LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-07
FT_TEST(test_time_pacing_negative_remove)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10LL);
    pacing_reads = 0;
    instant = 103;
    const auto result = timer.remove_time(-1);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(10LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-08
FT_TEST(test_time_pacing_partial_remove)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10LL);
    pacing_reads = 0;
    instant = 103;
    const auto result = timer.remove_time(2);
    FT_ASSERT_EQ(5, result);
    FT_ASSERT_EQ(1, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(8LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-09
FT_TEST(test_time_pacing_add_after_deadline)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(5LL);
    pacing_reads = 0;
    instant = 108;
    const auto result = timer.add_time(2);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(1, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(7LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_FALSE, timer._running);
    return (1);
}

// TOP-10
FT_TEST(test_time_pacing_sleep_chunks)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(4294967296LL);
    pacing_reads = 0;
    instant = 100;
    timer.sleep_remaining();
    FT_ASSERT_EQ(1, pacing_reads);
    FT_ASSERT_EQ(2, pacing_sleeps);
    FT_ASSERT_EQ(4294967296LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    FT_ASSERT_EQ(UINT32_MAX - 1U, chunks[0]);
    FT_ASSERT_EQ(2U, chunks[1]);
    FT_ASSERT_EQ(4294967396LL, instant);
    return (1);
}

// TOP-11
FT_TEST(test_time_pacing_exact_deadline)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10LL);
    pacing_reads = 0;
    instant = 110;
    timer.sleep_remaining();
    FT_ASSERT_EQ(1, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(10LL, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_FALSE, timer._running);
    FT_ASSERT_EQ(-1, timer.update());
    return (1);
}

// TOP-12
FT_TEST(test_time_pacing_get_rate_lock)
{
    pacing_scope script;
    time_fps fps;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.set_frames_per_second(60));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.enable_thread_safety());
    pacing_reads = 0;
    instant = 103;
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = fps.get_frames_per_second();
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(60, fps._frames_per_second);
    FT_ASSERT(std::abs(fps._frame_duration_ms - 1000.0 / 60.0) < 1e-10);
    FT_ASSERT(fps._last_frame_time == at_ms(100));
    return (1);
}

// TOP-13
FT_TEST(test_time_pacing_set_rate_lock)
{
    pacing_scope script;
    time_fps fps;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.set_frames_per_second(60));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.enable_thread_safety());
    pacing_reads = 0;
    instant = 103;
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = fps.set_frames_per_second(45);
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(60, fps._frames_per_second);
    FT_ASSERT(std::abs(fps._frame_duration_ms - 1000.0 / 60.0) < 1e-10);
    FT_ASSERT(fps._last_frame_time == at_ms(100));
    return (1);
}

// TOP-14
FT_TEST(test_time_pacing_frame_lock)
{
    pacing_scope script;
    time_fps fps;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.set_frames_per_second(60));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.enable_thread_safety());
    pacing_reads = 0;
    instant = 103;
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    fps.sleep_to_next_frame();
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(0, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(60, fps._frames_per_second);
    FT_ASSERT(std::abs(fps._frame_duration_ms - 1000.0 / 60.0) < 1e-10);
    FT_ASSERT(fps._last_frame_time == at_ms(100));
    return (1);
}

// TOP-15
FT_TEST(test_time_pacing_frame_truncation)
{
    pacing_scope script;
    time_fps fps;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.set_frames_per_second(60));
    pacing_reads = 0;
    instant = 106;
    fps.sleep_to_next_frame();
    FT_ASSERT_EQ(2, pacing_reads);
    FT_ASSERT_EQ(1, pacing_sleeps);
    FT_ASSERT_EQ(60, fps._frames_per_second);
    FT_ASSERT(std::abs(fps._frame_duration_ms - 1000.0 / 60.0) < 1e-10);
    FT_ASSERT(fps._last_frame_time == at_ms(116));
    FT_ASSERT_EQ(10U, chunks[0]);
    return (1);
}

// TOP-16
FT_TEST(test_time_pacing_fractional_remainder)
{
    pacing_scope script;
    time_fps fps;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.set_frames_per_second(60));
    pacing_reads = 0;
    instant = 116;
    fps.sleep_to_next_frame();
    FT_ASSERT_EQ(1, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(60, fps._frames_per_second);
    FT_ASSERT(std::abs(fps._frame_duration_ms - 1000.0 / 60.0) < 1e-10);
    FT_ASSERT(fps._last_frame_time == at_ms(116));
    return (1);
}

// TOP-17
FT_TEST(test_time_pacing_minimum_rate)
{
    pacing_scope script;
    time_fps fps;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.initialize());
    pacing_reads = 0;
    instant = 100;
    const auto result = fps.set_frames_per_second(24);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(1, pacing_reads);
    FT_ASSERT_EQ(0, pacing_sleeps);
    FT_ASSERT_EQ(24, fps._frames_per_second);
    FT_ASSERT(std::abs(fps._frame_duration_ms - 1000.0 / 24.0) < 1e-10);
    FT_ASSERT(fps._last_frame_time == at_ms(100));
    return (1);
}

// TOP-L01
FT_TEST(test_time_pacing_timer_reenable)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10);
    FT_ASSERT_EQ(1, check_reenable(timer));
    FT_ASSERT_EQ(10, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-L02
FT_TEST(test_time_pacing_timer_disable)
{
    pacing_scope script;
    time_timer timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(10);
    FT_ASSERT_EQ(1, check_disable(timer));
    FT_ASSERT_EQ(10, timer._duration_ms);
    FT_ASSERT(timer._start_time == at_ms(100));
    FT_ASSERT_EQ(FT_TRUE, timer._running);
    return (1);
}

// TOP-L03
FT_TEST(test_time_pacing_fps_reenable)
{
    pacing_scope script;
    time_fps fps;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.set_frames_per_second(60));
    FT_ASSERT_EQ(1, check_reenable(fps));
    FT_ASSERT_EQ(60, fps.get_frames_per_second());
    FT_ASSERT(fps._last_frame_time == at_ms(100));
    FT_ASSERT(std::abs(fps._frame_duration_ms - 1000.0 / 60.0) < 1e-10);
    return (1);
}

// TOP-L04
FT_TEST(test_time_pacing_fps_disable)
{
    pacing_scope script;
    time_fps fps;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fps.set_frames_per_second(60));
    FT_ASSERT_EQ(1, check_disable(fps));
    FT_ASSERT_EQ(60, fps.get_frames_per_second());
    FT_ASSERT(fps._last_frame_time == at_ms(100));
    FT_ASSERT(std::abs(fps._frame_duration_ms - 1000.0 / 60.0) < 1e-10);
    return (1);
}
