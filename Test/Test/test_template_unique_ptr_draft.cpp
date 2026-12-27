#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/unique_ptr.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"

#include <memory>
#include <cstring>
#include "../../Modules/Template/move.hpp"

namespace
{
struct throwing_payload
{
    static inline thread_local int32_t attempts{};
    throwing_payload()
    {
        ++attempts;
        throw 42;
    }
};
}

// UP-G10U
FT_TEST(test_template_up_g10u)
{
    ft_uniqueptr<node_sample> witness;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, witness.initialize());
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    const auto before = node_sample::drops;
    owner.reset(candidate.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, witness.get_error());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    candidate.reset();
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// UP-G10D
FT_TEST(test_template_up_g10d)
{
    ft_uniqueptr<node_sample> witness;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, witness.initialize());
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    auto candidate = std::make_unique<node_sample>(61);
    const auto before = node_sample::drops;
    owner.reset(candidate.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, witness.get_error());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    candidate.reset();
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// UP-L03
FT_TEST(test_template_up_l03)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT_EQ(0, std::strcmp(owner.get_error_str(), ft_strerror(FT_ERR_INVALID_STATE)));
    return (1);
}

// UP-L04
FT_TEST(test_template_up_l04)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-L05
FT_TEST(test_template_up_l05)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// UP-L06
FT_TEST(test_template_up_l06)
{
    ft_uniqueptr<node_sample> owner;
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

// UP-L07
FT_TEST(test_template_up_l07)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-L08
FT_TEST(test_template_up_l08)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// UP-L09
FT_TEST(test_template_up_l09)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    FT_ASSERT_EQ(72, owner[2]->value);
    return (1);
}

// UP-L10
FT_TEST(test_template_up_l10)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(19));
    FT_ASSERT_EQ(19, owner->value);
    return (1);
}

// UP-L11
FT_TEST(test_template_up_l11)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.operator->());
    {
        ft_uniqueptr<node_sample> source;
        (void)source;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UP-L12
FT_TEST(test_template_up_l12)
{
    const auto before = node_sample::drops;
    {
        ft_uniqueptr<node_sample> owner;
        auto candidate = std::make_unique<node_sample>(61);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
        auto *original = candidate.release();
        FT_ASSERT(original == owner.get());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// UP-L13
FT_TEST(test_template_up_l13)
{
    const auto before = node_sample::drops;
    {
        ft_uniqueptr<node_sample> owner;
        auto candidate = std::make_unique<node_sample>(61);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
        auto *original = candidate.release();
        FT_ASSERT(original == owner.get());
    }
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// UP-L14
FT_TEST(test_template_up_l14)
{
    const auto before = node_sample::drops;
    {
        ft_uniqueptr<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
        owner[2]->value = 72;
    }
    FT_ASSERT_EQ(before + 3, node_sample::drops);
    return (1);
}

// UP-L15
FT_TEST(test_template_up_l15)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    ft_uniqueptr<node_sample> source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_uniqueptr::move",
        "ft_uniqueptr::move", [&]() { (void)owner.move(source); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// UP-L23
FT_TEST(test_template_up_l23)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    ft_uniqueptr<node_sample> source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_uniqueptr::move",
        "ft_uniqueptr::move", [&]() { (void)(owner = ft_move(source)); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// UP-L16
FT_TEST(test_template_up_l16)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// UP-L17
FT_TEST(test_template_up_l17)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// UP-L18
FT_TEST(test_template_up_l18)
{
    ft_uniqueptr<node_sample> owner;
    ft_uniqueptr<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-L19
FT_TEST(test_template_up_l19)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_uniqueptr<node_sample> source;
    auto other = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(other.get()));
    auto *address = other.release();
    FT_ASSERT(address == source.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(address == owner.get());
    FT_ASSERT_EQ(61, owner->value);
    FT_ASSERT(!source.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.get_error());
    return (1);
}

// UP-L20
FT_TEST(test_template_up_l20)
{
    ft_uniqueptr<node_sample> owner;
    ft_uniqueptr<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// UP-L21
FT_TEST(test_template_up_l21)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    ft_uniqueptr<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = node_sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// UP-L22
FT_TEST(test_template_up_l22)
{
    ft_uniqueptr<node_sample> owner;
    ft_uniqueptr<node_sample> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(3U));
    source[2]->value = 72;
    auto *address = source.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.get() == address);
    FT_ASSERT_EQ(72, owner[2]->value);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner[3].get_error());
    return (1);
}

// UP-L24
FT_TEST(test_template_up_l24)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    auto &alias = owner;
    owner = ft_move(alias);
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// UP-L25
FT_TEST(test_template_up_l25)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_uniqueptr<node_sample> owner;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(3U));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// UP-L26
FT_TEST(test_template_up_l26)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_uniqueptr<node_sample> owner;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize_value(19));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    return (1);
}

// UP-L27
FT_TEST(test_template_up_l27)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_uniqueptr<node_sample> owner;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(3U));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    FT_ASSERT_EQ(72, owner[2]->value);
    return (1);
}

// UP-L28
FT_TEST(test_template_up_l28)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_uniqueptr<node_sample> owner;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize_value(19));
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(19));
    FT_ASSERT_EQ(19, owner->value);
    return (1);
}

// UP-L29
FT_TEST(test_template_up_l29)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_uniqueptr<throwing_payload> owner;
    const auto before = throwing_payload::attempts;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize_value());
    FT_ASSERT_EQ(before + 1, throwing_payload::attempts);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// UP-L30
FT_TEST(test_template_up_l30)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        ft_uniqueptr<node_sample> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(owner.is_thread_safe());
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// UP-O01
FT_TEST(test_template_up_o01)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, (*owner).get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UP-O02
FT_TEST(test_template_up_o02)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, (*view).get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UP-O03
FT_TEST(test_template_up_o03)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UP-O04
FT_TEST(test_template_up_o04)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto &view = owner;
    FT_ASSERT(!view.operator->());
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, owner.get_error());
    return (1);
}

// UP-O05
FT_TEST(test_template_up_o05)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT(original == (*owner).operator->());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-O06
FT_TEST(test_template_up_o06)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto &view = owner;
    FT_ASSERT(original == (*view).operator->());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-O07
FT_TEST(test_template_up_o07)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto &view = owner;
    FT_ASSERT(original == view.operator->());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-O08
FT_TEST(test_template_up_o08)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto &view = owner;
    FT_ASSERT(original == view.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-O09
FT_TEST(test_template_up_o09)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner[0].get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// UP-O10
FT_TEST(test_template_up_o10)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto &view = owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, view[0].get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// UP-O11
FT_TEST(test_template_up_o11)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    const auto &view = owner;
    FT_ASSERT_EQ(72, view[2]->value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-O12
FT_TEST(test_template_up_o12)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    const auto &view = owner;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, view[3].get_error());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    return (1);
}

// UP-O13
FT_TEST(test_template_up_o13)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<node_sample *>(ft_nullptr), FT_TRUE, 3U));
    const auto &view = owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, view[0].get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_error());
    return (1);
}

// UP-O14
FT_TEST(test_template_up_o14)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-O15
FT_TEST(test_template_up_o15)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-O16
FT_TEST(test_template_up_o16)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto before = node_sample::drops;
    std::unique_ptr<node_sample> released(owner.release());
    FT_ASSERT(original == released.get());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    released.reset();
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// UP-O17
FT_TEST(test_template_up_o17)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    auto *original = owner.get();
    const auto before = node_sample::drops;
    std::unique_ptr<node_sample[]> released(owner.release());
    FT_ASSERT(original == released.get());
    FT_ASSERT_EQ(before + 0, node_sample::drops);
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    released.reset();
    FT_ASSERT_EQ(before + 3, node_sample::drops);
    return (1);
}

// UP-O18
FT_TEST(test_template_up_o18)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(!owner.release());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-O19
FT_TEST(test_template_up_o19)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.reset();
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(19));
    FT_ASSERT_EQ(19, owner->value);
    return (1);
}

// UP-O20
FT_TEST(test_template_up_o20)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    auto next = std::make_unique<node_sample>(61);
    const auto before = node_sample::drops;
    owner.reset(next.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(next.release() == owner.get());
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// UP-O21
FT_TEST(test_template_up_o21)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    auto next = std::make_unique<node_sample>(61);
    const auto before = node_sample::drops;
    owner.reset(next.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(next.release() == owner.get());
    FT_ASSERT_EQ(before + 3, node_sample::drops);
    return (1);
}

// UP-O22
FT_TEST(test_template_up_o22)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    const auto before = node_sample::drops;
    owner.reset();
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    FT_ASSERT(!owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// UP-O23
FT_TEST(test_template_up_o23)
{
    ft_uniqueptr<node_sample> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(3U));
    owner[2]->value = 72;
    auto array = std::make_unique<node_sample[]>(2);
    array[1].value = 18;
    owner.reset(array.get(), 2U, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(owner.get() == array.release());
    FT_ASSERT_EQ(18, owner[1]->value);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner[2].get_error());
    return (1);
}

// UP-O24
FT_TEST(test_template_up_o24)
{
    ft_uniqueptr<node_sample> owner;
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
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// UP-O25
FT_TEST(test_template_up_o25)
{
    ft_uniqueptr<node_sample> owner;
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
    FT_ASSERT_EQ(61, owner->value);
    next.reset();
    FT_ASSERT_EQ(before + 1, node_sample::drops);
    return (1);
}

// UP-O26
FT_TEST(test_template_up_o26)
{
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.release());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// UP-O27
FT_TEST(test_template_up_o27)
{
    ft_uniqueptr<node_sample> owner;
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
    return (1);
}

// UP-O28
FT_TEST(test_template_up_o28)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(acquired);
    const auto attempts = heap.control.allocation_attempts;
    const auto status = owner.enable_thread_safety();
    const auto enabled = owner.is_thread_safe();
    owner.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(enabled);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// UP-O30
FT_TEST(test_template_up_o30)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(acquired);
    const auto attempts = heap.control.allocation_attempts;
    const auto status = owner.disable_thread_safety();
    const auto enabled = owner.is_thread_safe();
    owner.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, status);
    FT_ASSERT(enabled);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// UP-O29
FT_TEST(test_template_up_o29)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_uniqueptr<node_sample> owner;
    auto candidate = std::make_unique<node_sample>(61);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(candidate.get()));
    auto *original = candidate.release();
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(original == owner.get());
    FT_ASSERT_EQ(61, owner->value);
    return (1);
}

// UP-O31
FT_TEST(test_template_up_o31)
{
    ft_uniqueptr<node_sample> owner(std::in_place, 14);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(14, owner->value);
    return (1);
}

// UP-O32
FT_TEST(test_template_up_o32)
{
    const auto before = node_sample::drops;
    {
        auto array = std::make_unique<node_sample[]>(2);
        ft_uniqueptr<node_sample> owner(array.release(), FT_TRUE, FT_SYSTEM_SIZE_MAX);
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    }
    FT_ASSERT_EQ(before + 2, node_sample::drops);
    return (1);
}
