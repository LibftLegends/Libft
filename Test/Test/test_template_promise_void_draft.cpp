#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/future.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"
#include <memory>
#include "test_isolated_case.hpp"
#include <thread>
#include <cstdlib>

int32_t pendingvoid_child(int32_t)
{
    ft_promise<void> owner;
    std::atomic<bool> done{false};
    std::thread watchdog([&]() {
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(3);
        while (!done.load())
        {
            if (std::chrono::steady_clock::now() >= limit)
                std::_Exit(77);
            std::this_thread::yield();
        }
    });
    owner.get();
    done.store(true);
    watchdog.join();
    return (owner.is_ready());
}

// VPR-L01
FT_TEST(test_template_vpr_l01)
{
    ft_promise<void> owner;
    FT_ASSERT(!owner.is_ready());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_promise<void>::initialize",
        "ft_promise<void>::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// VPR-L02
FT_TEST(test_template_vpr_l02)
{
    ft_promise<void> owner;
    owner.set_value();
    FT_ASSERT(owner.is_ready());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_promise<void>::initialize",
        "ft_promise<void>::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// VPR-L03
FT_TEST(test_template_vpr_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VPR-L04
FT_TEST(test_template_vpr_l04)
{
    ft_promise<void> owner;
    owner.set_value();
    FT_ASSERT(owner.is_ready());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.is_ready());
    return (1);
}

// VPR-L05
FT_TEST(test_template_vpr_l05)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// VPR-L06
FT_TEST(test_template_vpr_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VPR-L07
FT_TEST(test_template_vpr_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_promise<void> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VPR-L08
FT_TEST(test_template_vpr_l08)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// VPR-O01
FT_TEST(test_template_vpr_o01)
{
    ft_promise<void> owner;
    FT_ASSERT(!owner.is_ready());
    return (1);
}

// VPR-O06
FT_TEST(test_template_vpr_o06)
{
    ft_promise<void> owner;
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(!acquired);
    return (1);
}

// VPR-O07
FT_TEST(test_template_vpr_o07)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
    }
    FT_ASSERT(!acquired);
    return (1);
}

// VPR-O02
FT_TEST(test_template_vpr_o02)
{
    ft_promise<void> owner;
    FT_ASSERT(!owner.is_thread_safe());
    owner.set_value();
    FT_ASSERT(owner.is_ready());
    return (1);
}

// VPR-O03
FT_TEST(test_template_vpr_o03)
{
    ft_sharedptr<ft_promise<void>> shared;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shared.initialize(new ft_promise<void>()));
    ft_future<void> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(shared));
    shared->set_value();
    shared->set_value();
    FT_ASSERT(shared->is_ready());
    result.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.get_error());
    return (1);
}

// VPR-O04
FT_TEST(test_template_vpr_o04)
{
    FT_ASSERT_EQ(0, run_isolated_case(4, isolated_pendingvoid));
    return (1);
}

// VPR-O05
FT_TEST(test_template_vpr_o05)
{
    ft_promise<void> owner;
    owner.set_value();
    owner.get();
    FT_ASSERT(owner.is_ready());
    return (1);
}

// VPR-O08
FT_TEST(test_template_vpr_o08)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.set_value();
    }
    FT_ASSERT(!owner.is_ready());
    return (1);
}

// VPR-O09
FT_TEST(test_template_vpr_o09)
{
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.set_value();
    }
    FT_ASSERT(!owner.is_ready());
    owner.set_value();
    FT_ASSERT(owner.is_ready());
    return (1);
}

// VPR-O10
FT_TEST(test_template_vpr_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// VPR-O11
FT_TEST(test_template_vpr_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_promise<void> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}
