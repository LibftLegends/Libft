#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/result.hpp"
#include "test_parser_dom_fixture.hpp"
#include <memory>
#include <cstring>

namespace
{
struct sample
{
    static inline thread_local int32_t drops{};
    static inline thread_local int32_t copies{};
    static inline thread_local int32_t moves{};
    int32_t value;

    explicit sample(int32_t n) noexcept : value(n) {}
    sample(const sample &other) noexcept : value(other.value) { ++copies; }
    sample(sample &&other) noexcept : value(other.value)
    {
        other.value = -1;
        ++moves;
    }
    ~sample() { ++drops; }
};
using record = ft_result<sample>;
}

// RES-L01
FT_TEST(test_template_res_l01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    record owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.is_success());
    FT_ASSERT(!owner.has_value());
    FT_ASSERT(!owner.get_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// RES-L02
FT_TEST(test_template_res_l02)
{
    record owner;
    sample original(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(original));
    const auto before = sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.is_success());
    FT_ASSERT(!owner.has_value());
    FT_ASSERT(!owner.get_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, sample::drops);
    return (1);
}

// RES-L03
FT_TEST(test_template_res_l03)
{
    record owner;
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize_error(FT_ERR_IO));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.is_success());
    FT_ASSERT(!owner.has_value());
    FT_ASSERT(!owner.get_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// RES-L04
FT_TEST(test_template_res_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    record owner;
    sample input(59);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(input));
    input.value = 25;
    FT_ASSERT(owner.is_success() && owner.has_value() && owner.get_value());
    FT_ASSERT_EQ(59, owner.get_value()->value);
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// RES-L05
FT_TEST(test_template_res_l05)
{
    record owner;
    sample original(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(original));
    const auto before = sample::drops;
    sample input(59);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(input));
    input.value = 25;
    FT_ASSERT(owner.is_success() && owner.has_value() && owner.get_value());
    FT_ASSERT_EQ(59, owner.get_value()->value);
    FT_ASSERT_EQ(before + 1, sample::drops);
    return (1);
}

// RES-L06
FT_TEST(test_template_res_l06)
{
    record owner;
    sample original(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(original));
    const auto before = sample::drops;
    sample input(59);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(ft_move(input)));
    FT_ASSERT_EQ(-1, input.value);
    FT_ASSERT(owner.is_success() && owner.has_value() && owner.get_value());
    FT_ASSERT_EQ(59, owner.get_value()->value);
    FT_ASSERT_EQ(before + 1, sample::drops);
    return (1);
}

// RES-L07
FT_TEST(test_template_res_l07)
{
    record owner;
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize_error(FT_ERR_IO));
    sample input(59);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(input));
    input.value = 25;
    FT_ASSERT(owner.is_success() && owner.has_value() && owner.get_value());
    FT_ASSERT_EQ(59, owner.get_value()->value);
    return (1);
}

// RES-L08
FT_TEST(test_template_res_l08)
{
    record owner;
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize_error(FT_ERR_IO));
    sample input(59);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(ft_move(input)));
    FT_ASSERT_EQ(-1, input.value);
    FT_ASSERT(owner.is_success() && owner.has_value() && owner.get_value());
    FT_ASSERT_EQ(59, owner.get_value()->value);
    return (1);
}

// RES-L15
FT_TEST(test_template_res_l15)
{
    record owner;
    sample original(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    sample input(59);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(input));
    input.value = 25;
    FT_ASSERT(owner.is_success() && owner.has_value() && owner.get_value());
    FT_ASSERT_EQ(59, owner.get_value()->value);
    return (1);
}

// RES-L16
FT_TEST(test_template_res_l16)
{
    record owner;
    sample original(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    sample input(59);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(ft_move(input)));
    FT_ASSERT_EQ(-1, input.value);
    FT_ASSERT(owner.is_success() && owner.has_value() && owner.get_value());
    FT_ASSERT_EQ(59, owner.get_value()->value);
    return (1);
}

// RES-L09
FT_TEST(test_template_res_l09)
{
    record owner;
    sample original(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(original));
    const auto before = sample::drops;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize_error(FT_ERR_SUCCESS));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT(!owner.get_value());
    FT_ASSERT_EQ(before + 1, sample::drops);
    return (1);
}

// RES-L10
FT_TEST(test_template_res_l10)
{
    record owner;
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize_error(FT_ERR_IO));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize_error(FT_ERR_NO_MEMORY));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    return (1);
}

// RES-L11
FT_TEST(test_template_res_l11)
{
    record owner;
    sample original(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(original));
    const auto before = sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(owner.is_success());
    FT_ASSERT(!owner.has_value());
    FT_ASSERT(!owner.get_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, sample::drops);
    return (1);
}

// RES-L12
FT_TEST(test_template_res_l12)
{
    record owner;
    const auto before = sample::drops;
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize_error(FT_ERR_IO));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(owner.is_success());
    FT_ASSERT(!owner.has_value());
    FT_ASSERT(!owner.get_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before, sample::drops);
    return (1);
}

// RES-L13
FT_TEST(test_template_res_l13)
{
    record owner;
    sample original(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(original));
    const auto before = sample::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 1, sample::drops);
    FT_ASSERT(owner.is_success());
    FT_ASSERT(!owner.has_value());
    FT_ASSERT(!owner.get_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// RES-L14
FT_TEST(test_template_res_l14)
{
    sample input(59);
    const auto before = sample::drops;
    {
        record owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(input));
    }
    FT_ASSERT_EQ(before + 1, sample::drops);
    return (1);
}

// RES-O01
FT_TEST(test_template_res_o01)
{
    record owner;
    FT_ASSERT(owner.is_success());
    FT_ASSERT(!owner.has_value());
    FT_ASSERT(!owner.get_value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// RES-O02
FT_TEST(test_template_res_o02)
{
    record owner;
    sample original(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_value(original));
    const record &view = owner;
    FT_ASSERT(owner.get_value());
    FT_ASSERT(view.get_value() == owner.get_value());
    return (1);
}

// RES-O03
FT_TEST(test_template_res_o03)
{
    record owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const record &view = owner;
    FT_ASSERT(!view.get_value() && view.is_success());
    return (1);
}

// RES-O04
FT_TEST(test_template_res_o04)
{
    record owner;
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize_error(FT_ERR_IO));
    const record &view = owner;
    FT_ASSERT(!view.get_value());
    FT_ASSERT_EQ(FT_ERR_IO, view.get_error());
    return (1);
}

// RES-O05
FT_TEST(test_template_res_o05)
{
    record owner;
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize_error(FT_ERR_IO));
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_IO), owner.get_error_str()));
    return (1);
}

// RES-O06
FT_TEST(test_template_res_o06)
{
    record owner;
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize_error(FT_ERR_IO));
    record other;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, other.initialize_error(FT_ERR_NO_MEMORY));
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, other.get_error());
    return (1);
}

// RES-O07
FT_TEST(test_template_res_o07)
{
    sample input(59);
    std::unique_ptr<record> owner(record::success(input));
    input.value = -5;
    FT_ASSERT(owner && owner->get_value());
    FT_ASSERT_EQ(59, owner->get_value()->value);
    return (1);
}

// RES-O08
FT_TEST(test_template_res_o08)
{
    using result = ft_result<std::unique_ptr<int32_t>>;
    auto input = std::make_unique<int32_t>(33);
    const auto address = input.get();
    std::unique_ptr<result> owner(result::success(ft_move(input)));
    FT_ASSERT(!input && owner && owner->get_value());
    FT_ASSERT(owner->get_value()->get() == address);
    FT_ASSERT_EQ(33, **owner->get_value());
    return (1);
}

// RES-O09
FT_TEST(test_template_res_o09)
{
    std::unique_ptr<record> owner(record::failure(FT_ERR_IO));
    FT_ASSERT(owner && owner->is_error() && !owner->get_value());
    FT_ASSERT_EQ(FT_ERR_IO, owner->get_error());
    return (1);
}

// RES-O10
FT_TEST(test_template_res_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    sample input(59);
    const auto copies = sample::copies;
    const auto moves = sample::moves;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    std::unique_ptr<record> owner(record::success(input));
    FT_ASSERT(!owner);
    FT_ASSERT_EQ(sizeof(record), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(copies, sample::copies);
    FT_ASSERT_EQ(moves, sample::moves);
    FT_ASSERT_EQ(59, input.value);
    return (1);
}

// RES-O11
FT_TEST(test_template_res_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    sample input(59);
    const auto copies = sample::copies;
    const auto moves = sample::moves;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    std::unique_ptr<record> owner(record::success(ft_move(input)));
    FT_ASSERT(!owner);
    FT_ASSERT_EQ(sizeof(record), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(copies, sample::copies);
    FT_ASSERT_EQ(moves, sample::moves);
    FT_ASSERT_EQ(59, input.value);
    return (1);
}

// RES-O12
FT_TEST(test_template_res_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    std::unique_ptr<record> owner(record::failure(FT_ERR_IO));
    FT_ASSERT(!owner);
    FT_ASSERT_EQ(sizeof(record), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
