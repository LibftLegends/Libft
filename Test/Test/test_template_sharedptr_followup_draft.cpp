#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/shared_ptr.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"
#include <memory>
#include "../../Modules/Template/move.hpp"

// SHR-G14U
FT_TEST(test_template_shr_g14u)
{
    ft_sharedptr<node_sample> witness;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, witness.initialize());
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    const auto before = node_sample::drops;
    owner.reset(candidate.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, witness.get_error());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(61, candidate->value);
    return (1);
}

// SHR-G14D
FT_TEST(test_template_shr_g14d)
{
    ft_sharedptr<node_sample> witness;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, witness.initialize());
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    auto candidate = std::make_unique<node_sample>(61);
    const auto before = node_sample::drops;
    owner.reset(candidate.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, witness.get_error());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(61, candidate->value);
    return (1);
}

// SHR-L01
FT_TEST(test_template_shr_l01)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(0, owner.use_count());
    FT_ASSERT(!owner.get());
    return (1);
}

// SHR-L02
FT_TEST(test_template_shr_l02)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<node_sample *>(ft_nullptr)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(0, owner.use_count());
    FT_ASSERT(!owner.get());
    return (1);
}

// SHR-L03
FT_TEST(test_template_shr_l03)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-L04
FT_TEST(test_template_shr_l04)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(72, owner[2]->value);
    return (1);
}

// SHR-L05
FT_TEST(test_template_shr_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<node_sample> owner;
    const auto before = node_sample::drops;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(3U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size >= 3U * sizeof(node_sample));
    return (1);
}

// SHR-L06
FT_TEST(test_template_shr_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<node_sample> owner;
    const auto before = node_sample::drops;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(3U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size >= 3U * sizeof(node_sample));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    FT_ASSERT_EQ(1, owner.use_count());
    return (1);
}

// SHR-L07
FT_TEST(test_template_shr_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(candidate.get()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(sizeof(std::atomic<ft_size_t>), heap.control.denied_size);
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-L08
FT_TEST(test_template_shr_l08)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner.get_lifecycle_state());
    return (1);
}

// SHR-L09
FT_TEST(test_template_shr_l09)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// SHR-L10
FT_TEST(test_template_shr_l10)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// SHR-L11
FT_TEST(test_template_shr_l11)
{
    ft_sharedptr<node_sample> source;
    auto other = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(other.get()));
    auto *address = other.release();
    FT_ASSERT(address == source.get());
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(2, owner.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(address == source.get());
    FT_ASSERT_EQ(1, source.use_count());
    FT_ASSERT_EQ(61, source->value);
    return (1);
}

// SHR-L12
FT_TEST(test_template_shr_l12)
{
    ft_sharedptr<node_sample> source;
    auto other = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(other.get()));
    auto *address = other.release();
    FT_ASSERT(address == source.get());
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(2, owner.use_count());
    FT_ASSERT(owner.get() == address);
    return (1);
}

// SHR-L13
FT_TEST(test_template_shr_l13)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// SHR-L23
FT_TEST(test_template_shr_l23)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// SHR-L16
FT_TEST(test_template_shr_l16)
{
    ft_sharedptr<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_sharedptr<node_sample> owner;
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    return (1);
}

// SHR-L17
FT_TEST(test_template_shr_l17)
{
    ft_sharedptr<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// SHR-L18
FT_TEST(test_template_shr_l18)
{
    ft_sharedptr<node_sample> source;
    auto other = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(other.get()));
    auto *address = other.release();
    FT_ASSERT(address == source.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    ft_sharedptr<node_sample> owner;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.initialize(source));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    }
    FT_ASSERT(address == source.get());
    FT_ASSERT_EQ(1, source.use_count());
    FT_ASSERT_EQ(61, source->value);
    return (1);
}

// SHR-L19
FT_TEST(test_template_shr_l19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<node_sample> source;
    auto other = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(other.get()));
    auto *address = other.release();
    FT_ASSERT(address == source.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(address == source.get());
    FT_ASSERT_EQ(1, source.use_count());
    FT_ASSERT_EQ(61, source->value);
    return (1);
}

// SHR-L20
FT_TEST(test_template_shr_l20)
{
    ft_sharedptr<node_sample> source;
    auto other = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(other.get()));
    auto *address = other.release();
    FT_ASSERT(address == source.get());
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT(address == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-L24
FT_TEST(test_template_shr_l24)
{
    ft_sharedptr<node_sample> source;
    auto other = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(other.get()));
    auto *address = other.release();
    FT_ASSERT(address == source.get());
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT(address == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O01
FT_TEST(test_template_shr_o01)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, (*owner).get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// SHR-O02
FT_TEST(test_template_shr_o02)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, (*view).get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// SHR-O03
FT_TEST(test_template_shr_o03)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// SHR-O04
FT_TEST(test_template_shr_o04)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    FT_ASSERT(!view.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// SHR-O05
FT_TEST(test_template_shr_o05)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner[0].get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// SHR-O06
FT_TEST(test_template_shr_o06)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto &view = owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, view[0].get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// SHR-O07
FT_TEST(test_template_shr_o07)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    const auto &view = owner;
    FT_ASSERT_EQ(72, view[2]->value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// SHR-O08
FT_TEST(test_template_shr_o08)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    const auto &view = owner;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, view[3].get_error());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    return (1);
}

// SHR-O09
FT_TEST(test_template_shr_o09)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    int32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, view.visit_retained([&](const node_sample &) noexcept { ++calls; }));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, owner.use_count());
    return (1);
}

// SHR-O10
FT_TEST(test_template_shr_o10)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    int32_t calls = 0;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, view.visit_retained([&](const node_sample &) noexcept { ++calls; }));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(1, owner.use_count());
    return (1);
}

// SHR-O11
FT_TEST(test_template_shr_o11)
{
    ft_sharedptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// SHR-O12
FT_TEST(test_template_shr_o12)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0, owner.use_count());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O13
FT_TEST(test_template_shr_o13)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.unique());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O14
FT_TEST(test_template_shr_o14)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    auto array = std::make_unique<node_sample[]>(2);
    const auto before = node_sample::drops;
    owner.reset(array.get(), FT_SYSTEM_SIZE_MAX, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    array.reset();
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    return (1);
}

// SHR-O15
FT_TEST(test_template_shr_o15)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto next = std::make_unique<node_sample>(61);
    const auto before = node_sample::drops;
    {
        parser_lock_error fault;
        owner.reset(next.get());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    next.reset();
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// SHR-O16
FT_TEST(test_template_shr_o16)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    ft_sharedptr<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto before = node_sample::drops;
    owner = source;
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT_EQ(0, owner.use_count());
    FT_ASSERT(!owner.get());
    return (1);
}

// SHR-O17
FT_TEST(test_template_shr_o17)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    auto &alias = owner;
    owner = alias;
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O18
FT_TEST(test_template_shr_o18)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    auto &alias = owner;
    owner = ft_move(alias);
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O19
FT_TEST(test_template_shr_o19)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    auto &alias = owner;
    owner.swap(alias);
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O20
FT_TEST(test_template_shr_o20)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    ft_sharedptr<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    source.swap(owner);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O21
FT_TEST(test_template_shr_o21)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    ft_sharedptr<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    owner.swap(source);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O22
FT_TEST(test_template_shr_o22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O23
FT_TEST(test_template_shr_o23)
{
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(!acquired);
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// SHR-O24
FT_TEST(test_template_shr_o24)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_sharedptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(1, owner.use_count());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}
