#include "test_rng_engine_snapshot.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/RNG/rng_provider_test_hooks.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../test_internal.hpp"
#include <exception>
#include <cstring>

namespace
{
struct provider_case
{
    inline static thread_local provider_case *current = ft_nullptr;
    provider_case *previous = current;
    decltype(rng_bytes_for_test) saved_bytes = rng_bytes_for_test;
    decltype(rng_word_for_test) saved_word = rng_word_for_test;
    decltype(rng_entropy_for_test) saved_entropy = rng_entropy_for_test;
    int32_t calls = 0;
    int32_t words = 0;
    int32_t fail_word = 0;
    ft_size_t requested = 0;
    ft_bool fail_primary = FT_FALSE;
    ft_bool locked = FT_FALSE;

    static int32_t bytes(unsigned char *out, ft_size_t size)
    {
        const unsigned char sequence[8] = {1, 35, 69, 103, 137, 171, 205, 239};
        ++current->calls;
        current->requested = size;
        if (current->fail_primary || size > sizeof(sequence))
            return (FT_ERR_INTERNAL);
        std::memcpy(out, sequence, size);
        return (FT_ERR_SUCCESS);
    }

    static uint32_t word()
    {
        ++current->words;
        if (current->words == current->fail_word)
            throw std::exception();
        if (current->words == 1)
            return (0x67452301U);
        return (0xefcdab89U);
    }

    static uint32_t entropy()
    {
        ++current->calls;
        auto *mutex = rng_engine_mutex_for_test();
        current->locked = mutex && mutex->lockState();
        throw std::exception();
    }

    provider_case()
    {
        current = this;
        rng_bytes_for_test = bytes;
        rng_word_for_test = word;
        rng_entropy_for_test = entropy;
    }

    ~provider_case()
    {
        rng_bytes_for_test = saved_bytes;
        rng_word_for_test = saved_word;
        rng_entropy_for_test = saved_entropy;
        current = previous;
    }
};

struct global_mutex_case
{
    ft_bool enabled = rng_engine_mutex_for_test() != ft_nullptr;
    test_cma_failure_controller control{};

    int32_t begin()
    {
        if (rng_disable_random_engine_thread_safety() != FT_ERR_SUCCESS)
            return (0);
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    ~global_mutex_case()
    {
        (void)rng_disable_random_engine_thread_safety();
        if (control.active)
            (void)test_cma_failure_controller_end(control);
        if (enabled)
            (void)rng_enable_random_engine_thread_safety();
    }
};
}

// RGE-L01
FT_TEST(test_rng_engine_deny_wrapper)
{
    global_mutex_case f;
    FT_ASSERT_EQ(1, f.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 1U));
    const auto status = rng_enable_random_engine_thread_safety();
    FT_ASSERT_EQ(sizeof(pt_mutex), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!rng_engine_mutex_for_test());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_disable_random_engine_thread_safety());
    return (1);
}

// RGE-L02
FT_TEST(test_rng_engine_deny_native)
{
    global_mutex_case f;
    FT_ASSERT_EQ(1, f.begin());
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = rng_enable_random_engine_thread_safety();
    const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!rng_engine_mutex_for_test());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_disable_random_engine_thread_safety());
    return (1);
}

// RGE-L03
FT_TEST(test_rng_engine_repeat_enable)
{
    global_mutex_case f;
    FT_ASSERT_EQ(1, f.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    auto *mutex = rng_engine_mutex_for_test();
    FT_ASSERT(mutex != ft_nullptr);
    const auto attempts = f.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        f.control, TEST_CMA_FAILURE_ALLOCATE, attempts + 1U));
    const auto result = rng_enable_random_engine_thread_safety();
    f.control.allocation_failure_call = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(attempts, f.control.allocation_attempts);
    FT_ASSERT(rng_engine_mutex_for_test() == mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_lock_random_engine_mutex());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_unlock_random_engine_mutex());
    return (1);
}

// RGE-L04
FT_TEST(test_rng_engine_repeat_disable)
{
    global_mutex_case f;
    FT_ASSERT_EQ(1, f.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_disable_random_engine_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_disable_random_engine_thread_safety());
    FT_ASSERT(!rng_engine_mutex_for_test());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// RGE-01
FT_TEST(test_rng_engine_seed_locked)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    std::mt19937 reference(9173U);
    const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    ft_seed_random_engine(42U);
    pt_mutex_lock_override_error_code.store(prior);
    FT_ASSERT(g_random_engine_seeded.load());
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RGE-02
FT_TEST(test_rng_engine_entropy_locked)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    std::mt19937 reference(9173U);
    g_random_engine_seeded.store(FT_FALSE);
    const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    ft_seed_random_engine_with_entropy();
    pt_mutex_lock_override_error_code.store(prior);
    FT_ASSERT(!g_random_engine_seeded.load());
    FT_ASSERT(g_random_engine == reference);
    return (1);
}

// RGE-03
FT_TEST(test_rng_engine_throw_after_lock)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    g_random_engine_seeded.store(FT_FALSE);
    auto *original = rng_engine_mutex_for_test();
    ft_bool caught = FT_FALSE;
    {
        provider_case script;
        try
        {
            ft_seed_random_engine_with_entropy();
        }
        catch (const std::exception &)
        {
            caught = FT_TRUE;
        }
        FT_ASSERT_EQ(1, script.calls);
        FT_ASSERT(script.locked);
    }
    FT_ASSERT(caught && !g_random_engine_seeded.load());
    FT_ASSERT(rng_engine_mutex_for_test() == original);
    FT_ASSERT(!original->lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_lock_random_engine_mutex());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_unlock_random_engine_mutex());
    return (1);
}

// RGE-04
FT_TEST(test_rng_engine_uint32_bytes)
{
    provider_case script;
    int32_t used = 7;
    uint32_t output[3] = {13U, 17U, 19U};
    const auto result = rng_secure_uint32(output + 1, &used);
    FT_ASSERT_EQ(13U, output[0]);
    FT_ASSERT_EQ(19U, output[2]);
    FT_ASSERT_EQ(0x67452301U, output[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(0, used);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(4U, script.requested);
    FT_ASSERT_EQ(0, script.words);
    return (1);
}

// RGE-05
FT_TEST(test_rng_engine_uint64_bytes)
{
    provider_case script;
    int32_t used = 7;
    uint64_t output[3] = {13U, 17U, 19U};
    const auto result = rng_secure_uint64(output + 1, &used);
    FT_ASSERT_EQ(13U, output[0]);
    FT_ASSERT_EQ(19U, output[2]);
    FT_ASSERT_EQ(0xefcdab8967452301ULL, output[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(0, used);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(8U, script.requested);
    FT_ASSERT_EQ(0, script.words);
    return (1);
}

// RGE-06
FT_TEST(test_rng_engine_null_uint64)
{
    provider_case script;
    int32_t used = 7;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rng_secure_uint64(ft_nullptr, &used));
    FT_ASSERT_EQ(0, used);
    FT_ASSERT_EQ(0, script.calls);
    FT_ASSERT_EQ(0, script.words);
    return (1);
}

// RGE-07
FT_TEST(test_rng_engine_byte_guards)
{
    provider_case script;
    int32_t used = 7;
    unsigned char output[7] = {11, 0, 0, 0, 0, 0, 13};
    const auto result = rng_secure_bytes_with_fallback(output + 1, 5, &used);
    FT_ASSERT_EQ(11, output[0]);
    FT_ASSERT_EQ(13, output[6]);
    const unsigned char expected[5] = {1, 35, 69, 103, 137};
    FT_ASSERT_EQ(0, std::memcmp(output + 1, expected, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(0, used);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(5U, script.requested);
    FT_ASSERT_EQ(0, script.words);
    return (1);
}

// RGE-08
FT_TEST(test_rng_engine_fallback_tail)
{
    provider_case script;
    int32_t used = 7;
    script.fail_primary = FT_TRUE;
    unsigned char output[7] = {11, 0, 0, 0, 0, 0, 13};
    const auto result = rng_secure_bytes_with_fallback(output + 1, 5, &used);
    FT_ASSERT_EQ(11, output[0]);
    FT_ASSERT_EQ(13, output[6]);
    const unsigned char expected[5] = {1, 35, 69, 103, 137};
    FT_ASSERT_EQ(0, std::memcmp(output + 1, expected, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(1, used);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(5U, script.requested);
    FT_ASSERT_EQ(2, script.words);
    return (1);
}

// RGE-09
FT_TEST(test_rng_engine_fail_first)
{
    provider_case script;
    int32_t used = 7;
    script.fail_primary = FT_TRUE;
    script.fail_word = 1;
    unsigned char output[7] = {11, 0, 0, 0, 0, 0, 13};
    const auto result = rng_secure_bytes_with_fallback(output + 1, 5, &used);
    FT_ASSERT_EQ(11, output[0]);
    FT_ASSERT_EQ(13, output[6]);
    const unsigned char expected[5] = {0, 0, 0, 0, 0};
    FT_ASSERT_EQ(0, std::memcmp(output + 1, expected, 5));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(0, used);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(5U, script.requested);
    FT_ASSERT_EQ(1, script.words);
    return (1);
}

// RGE-10
FT_TEST(test_rng_engine_fail_second)
{
    provider_case script;
    int32_t used = 7;
    script.fail_primary = FT_TRUE;
    script.fail_word = 2;
    unsigned char output[7] = {11, 0, 0, 0, 0, 0, 13};
    const auto result = rng_secure_bytes_with_fallback(output + 1, 5, &used);
    FT_ASSERT_EQ(11, output[0]);
    FT_ASSERT_EQ(13, output[6]);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(0, used);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(5U, script.requested);
    FT_ASSERT_EQ(2, script.words);
    return (1);
}

// RGE-11
FT_TEST(test_rng_engine_preserve_uint32)
{
    provider_case script;
    int32_t used = 7;
    script.fail_primary = FT_TRUE;
    script.fail_word = 1;
    uint32_t output[3] = {13U, 17U, 19U};
    const auto result = rng_secure_uint32(output + 1, &used);
    FT_ASSERT_EQ(13U, output[0]);
    FT_ASSERT_EQ(19U, output[2]);
    FT_ASSERT_EQ(17U, output[1]);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(0, used);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(4U, script.requested);
    FT_ASSERT_EQ(1, script.words);
    return (1);
}

// RGE-12
FT_TEST(test_rng_engine_preserve_uint64)
{
    provider_case script;
    int32_t used = 7;
    script.fail_primary = FT_TRUE;
    script.fail_word = 2;
    uint64_t output[3] = {13U, 17U, 19U};
    const auto result = rng_secure_uint64(output + 1, &used);
    FT_ASSERT_EQ(13U, output[0]);
    FT_ASSERT_EQ(19U, output[2]);
    FT_ASSERT_EQ(17U, output[1]);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(0, used);
    FT_ASSERT_EQ(1, script.calls);
    FT_ASSERT_EQ(8U, script.requested);
    FT_ASSERT_EQ(2, script.words);
    return (1);
}
