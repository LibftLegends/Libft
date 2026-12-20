#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"

FT_TEST(test_threading_task_scheduler_ts_g01_submit)
{
    ft_task_scheduler owner;
    ft_future<void> result;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.submit(result, []() { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g02_submit)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_future<void> result;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.submit(result, []() { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g03_schedule_after)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.schedule_after(std::chrono::milliseconds(1), []() { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g04_schedule_after)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.schedule_after(std::chrono::milliseconds(1), []() { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g05_schedule_every)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.schedule_every(std::chrono::milliseconds(1), []() { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g06_schedule_every)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.schedule_every(std::chrono::milliseconds(1), []() { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g07_get_queue_size)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_queue_size();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g08_get_queue_size)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_queue_size();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g09_get_queue_size)
{
    ft_task_scheduler owner;
    decltype(owner.get_queue_size()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_queue_size(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g10_get_queue_size)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    decltype(owner.get_queue_size()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_queue_size(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g11_get_scheduled_task_count)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_scheduled_task_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g12_get_scheduled_task_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_scheduled_task_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g13_get_scheduled_task_count)
{
    ft_task_scheduler owner;
    decltype(owner.get_scheduled_task_count()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_scheduled_task_count(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g14_get_scheduled_task_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    decltype(owner.get_scheduled_task_count()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_scheduled_task_count(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g15_get_worker_active_count)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_active_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g16_get_worker_active_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_active_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g17_get_worker_active_count)
{
    ft_task_scheduler owner;
    decltype(owner.get_worker_active_count()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_active_count(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g18_get_worker_active_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    decltype(owner.get_worker_active_count()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_active_count(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g19_get_worker_idle_count)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_idle_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g20_get_worker_idle_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_idle_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g21_get_worker_idle_count)
{
    ft_task_scheduler owner;
    decltype(owner.get_worker_idle_count()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_idle_count(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g22_get_worker_idle_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    decltype(owner.get_worker_idle_count()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_idle_count(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g23_get_worker_total_count)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_total_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g24_get_worker_total_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_total_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g25_get_worker_total_count)
{
    ft_task_scheduler owner;
    decltype(owner.get_worker_total_count()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_total_count(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g26_get_worker_total_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    decltype(owner.get_worker_total_count()) output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_worker_total_count(&output);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g27_enable_thread_safety)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g28_enable_thread_safety)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g29_disable_thread_safety)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g30_disable_thread_safety)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g31_is_thread_safe)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g32_is_thread_safe)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g33_lock)
{
    ft_task_scheduler owner;
    decltype(false) acquired = false;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g34_lock)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    decltype(false) acquired = false;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g35_unlock)
{
    ft_task_scheduler owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.unlock(false);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_g36_unlock)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.unlock(false);
        return ;
    }));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a01_get_queue_size)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_queue_size(ft_nullptr));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a02_get_scheduled_task_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_scheduled_task_count(ft_nullptr));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a03_get_worker_active_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_worker_active_count(ft_nullptr));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a04_get_worker_idle_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_worker_idle_count(ft_nullptr));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a05_get_worker_total_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_worker_total_count(ft_nullptr));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a06_get_queue_size)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_queue_size(ft_nullptr));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a07_get_scheduled_task_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_scheduled_task_count(ft_nullptr));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a08_get_worker_active_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_worker_active_count(ft_nullptr));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a09_get_worker_idle_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_worker_idle_count(ft_nullptr));
    return (1);
}

FT_TEST(test_threading_task_scheduler_ts_a10_get_worker_total_count)
{
    ft_task_scheduler owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_worker_total_count(ft_nullptr));
    return (1);
}
