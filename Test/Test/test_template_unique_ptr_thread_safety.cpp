#include "../test_internal.hpp"
#include "../../Modules/Template/unique_ptr.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <atomic>
#include <chrono>
#include <thread>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_ft_uniqueptr_enable_thread_safety_installs_mutex)
{
    ft_uniqueptr<int> unique_pointer(new int(17));
    ft_bool              lock_acquired;

    FT_ASSERT_EQ(0, unique_pointer.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());
    FT_ASSERT(unique_pointer.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());

    lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, unique_pointer.lock(&lock_acquired));
    FT_ASSERT(lock_acquired);
    FT_ASSERT(unique_pointer.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());
    unique_pointer.unlock(lock_acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());

    unique_pointer.disable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());
    FT_ASSERT(unique_pointer.is_thread_safe() == FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());

    lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, unique_pointer.lock(&lock_acquired));
    FT_ASSERT(lock_acquired == FT_FALSE);
    unique_pointer.unlock(lock_acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());
    return (1);
}

FT_TEST(test_ft_uniqueptr_lock_blocks_until_release)
{
    ft_uniqueptr<int>            unique_pointer(new int(42));
    ft_bool                         main_lock_acquired;
    std::atomic<ft_bool>            ready;
    std::atomic<ft_bool>            worker_succeeded;
    std::atomic<long long>       wait_duration_ms;
    std::thread                  worker;

    FT_ASSERT_EQ(0, unique_pointer.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());

    main_lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, unique_pointer.lock(&main_lock_acquired));
    FT_ASSERT(main_lock_acquired);

    ready.store(FT_FALSE);
    worker_succeeded.store(FT_FALSE);
    wait_duration_ms.store(0);

    worker = std::thread([&unique_pointer, &ready, &worker_succeeded, &wait_duration_ms]() {
        ft_bool                                   worker_lock_acquired;
        std::chrono::steady_clock::time_point  start_time;
        std::chrono::steady_clock::time_point  end_time;

        worker_lock_acquired = FT_FALSE;
        ready.store(FT_TRUE);
        start_time = std::chrono::steady_clock::now();
        if (unique_pointer.lock(&worker_lock_acquired) != 0)
        {
            worker_succeeded.store(FT_FALSE);
            wait_duration_ms.store(-1);
            return ;
        }
        end_time = std::chrono::steady_clock::now();
        wait_duration_ms.store(std::chrono::duration_cast<std::chrono::milliseconds>(
                    end_time - start_time).count());
        worker_succeeded.store(worker_lock_acquired);
        unique_pointer.unlock(worker_lock_acquired);
    });

    while (!ready.load())
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    unique_pointer.unlock(main_lock_acquired);

    worker.join();

    FT_ASSERT(worker_succeeded.load());
    FT_ASSERT(wait_duration_ms.load() >= 10);

    unique_pointer.disable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unique_pointer.get_error());
    return (1);
}

FT_TEST(test_ft_uniqueptr_array_bounds_and_empty_contract)
{
    ft_uniqueptr<uint32_t> zero_array;
    ft_uniqueptr<uint32_t> null_array;
    uint32_t *values = new uint32_t[2U]{11U, 29U};
    ft_uniqueptr<uint32_t> array(values, FT_TRUE, 2U);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, zero_array.initialize(static_cast<ft_size_t>(0)));
    FT_ASSERT_EQ(ft_nullptr, zero_array.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, zero_array[0U].get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, null_array.initialize(ft_nullptr, FT_TRUE, 3U));
    FT_ASSERT_EQ(ft_nullptr, null_array.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, null_array[0U].get_error());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, array[1U].get_error());
    FT_ASSERT_EQ(29U, static_cast<uint32_t&>(array[1U]));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, array[2U].get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, array[0U].get_error());
    FT_ASSERT_EQ(11U, static_cast<uint32_t&>(array[0U]));

    ft_uniqueptr<uint32_t> retry;
    const ft_size_t oversized_count = FT_SYSTEM_SIZE_MAX / sizeof(uint32_t) + 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, retry.initialize(oversized_count));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, retry.get_error());
    uint32_t *retry_value = new uint32_t[1U]{37U};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, retry.initialize(retry_value, FT_TRUE, oversized_count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.initialize(retry_value, FT_TRUE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry[0U].get_error());
    FT_ASSERT_EQ(37U, static_cast<uint32_t&>(retry[0U]));
    return (1);
}
