#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/matrix.hpp"
#include "test_parser_dom_fixture.hpp"
#include <memory>
#include <cstring>

namespace
{
struct cell
{
    static inline thread_local int32_t made{};
    static inline thread_local int32_t drops{};
    cell() { ++made; }
    ~cell() { ++drops; }
};
using grid = ft_matrix<cell>;
using numeric = ft_matrix<double>;
}

// TMX-L04
FT_TEST(test_template_tmx_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TMX-L05
FT_TEST(test_template_tmx_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(0U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.rows());
    FT_ASSERT_EQ(0U, owner.cols());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// TMX-L06
FT_TEST(test_template_tmx_l06)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(0.0, owner.at(1, 2));
    return (1);
}

// TMX-L07
FT_TEST(test_template_tmx_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(2U, 3U);
    const auto made = cell::made;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(6U * sizeof(cell), heap.control.denied_size);
    FT_ASSERT_EQ(made, cell::made);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TMX-L08
FT_TEST(test_template_tmx_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(2U, 3U);
    const auto made = cell::made;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(6U * sizeof(cell), heap.control.denied_size);
    FT_ASSERT_EQ(made, cell::made);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(made + 6, cell::made);
    return (1);
}

// TMX-L09
FT_TEST(test_template_tmx_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto before = cell::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 6, cell::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TMX-L10
FT_TEST(test_template_tmx_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = cell::drops;
    {
        grid owner(2U, 3U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    }
    FT_ASSERT_EQ(before + 6, cell::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TMX-L11
FT_TEST(test_template_tmx_l11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = cell::drops;
    {
        grid owner(2U, 3U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(before + 6, cell::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TMX-L12
FT_TEST(test_template_tmx_l12)
{
    grid owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.at(2, 0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    {
        grid unused;
        (void)unused;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// TMX-L14
FT_TEST(test_template_tmx_l14)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    const auto ptr = &owner.at(1, 2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(ptr == &owner.at(1, 2));
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-L15
FT_TEST(test_template_tmx_l15)
{
    grid owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    return (1);
}

// TMX-L16
FT_TEST(test_template_tmx_l16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(1U, 2U);
    grid source(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = cell::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 0, cell::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    return (1);
}

// TMX-L17
FT_TEST(test_template_tmx_l17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(1U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    grid source(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = cell::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 0, cell::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    return (1);
}

// TMX-L18
FT_TEST(test_template_tmx_l18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(1U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    grid source(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = cell::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 2, cell::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    return (1);
}

// TMX-L19
FT_TEST(test_template_tmx_l19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    grid source(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto first = &source.at(0, 0);
    const auto made = cell::made;
    const auto before = cell::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 0, cell::drops);
    FT_ASSERT_EQ(made, cell::made);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT(first == &owner.at(0, 0));
    return (1);
}

// TMX-L20
FT_TEST(test_template_tmx_l20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(2U, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    grid source(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto first = &source.at(0, 0);
    const auto made = cell::made;
    const auto before = cell::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 2, cell::drops);
    FT_ASSERT_EQ(made, cell::made);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT(first == &owner.at(0, 0));
    return (1);
}

// TMX-L21
FT_TEST(test_template_tmx_l21)
{
    grid owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// TMX-L22
FT_TEST(test_template_tmx_l22)
{
    grid owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// TMX-O01
FT_TEST(test_template_tmx_o01)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    const auto &view = owner;
    FT_ASSERT(&view.at(1, 2) == &owner.at(1, 2));
    FT_ASSERT_EQ(17.0, view.at(1, 2));
    return (1);
}

// TMX-O02
FT_TEST(test_template_tmx_o02)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    const auto ptr = &owner.at(2, 0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT(ptr != &owner.at(0, 0));
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O03
FT_TEST(test_template_tmx_o03)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    const auto ptr = &owner.at(0, 3);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT(ptr != &owner.at(0, 0));
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O04
FT_TEST(test_template_tmx_o04)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    const auto &view = owner;
    const auto ptr = &view.at(2, 0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT(ptr != &owner.at(0, 0));
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O05
FT_TEST(test_template_tmx_o05)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    const auto &view = owner;
    const auto ptr = &view.at(0, 3);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT(ptr != &owner.at(0, 0));
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O06
FT_TEST(test_template_tmx_o06)
{
    grid owner(0U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.at(0, 0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// TMX-O07
FT_TEST(test_template_tmx_o07)
{
    grid owner(2U, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    (void)owner.at(0, 0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// TMX-O08
FT_TEST(test_template_tmx_o08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT(!owner.init(FT_SYSTEM_SIZE_MAX, 2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O09
FT_TEST(test_template_tmx_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT(!owner.init(FT_SYSTEM_SIZE_MAX / sizeof(double) + 1U, 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O10
FT_TEST(test_template_tmx_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT(!owner.init(3, 4));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(12U * sizeof(double), heap.control.denied_size);
    FT_ASSERT(owner.init(3, 4));
    FT_ASSERT_EQ(3U, owner.rows());
    FT_ASSERT_EQ(4U, owner.cols());
    owner.at(2, 3) = 19.0;
    FT_ASSERT_EQ(19.0, owner.at(2, 3));
    return (1);
}

// TMX-O11
FT_TEST(test_template_tmx_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    grid owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto before = cell::drops;
    owner.clear();
    FT_ASSERT_EQ(before + 6, cell::drops);
    FT_ASSERT_EQ(0U, owner.rows());
    FT_ASSERT_EQ(0U, owner.cols());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TMX-O12
FT_TEST(test_template_tmx_o12)
{
    grid owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.clear();
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    owner.unlock(acquired);
    FT_ASSERT(acquired);
    return (1);
}

// TMX-O13
FT_TEST(test_template_tmx_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    numeric other(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    const auto attempts = heap.control.allocation_attempts;
    std::unique_ptr<numeric> result(owner.multiply(other));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT(!result);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O14
FT_TEST(test_template_tmx_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(0U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    numeric other(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    const auto attempts = heap.control.allocation_attempts;
    std::unique_ptr<numeric> result(owner.multiply(other));
    FT_ASSERT(result);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0U, result->rows());
    FT_ASSERT_EQ(3U, result->cols());
    return (1);
}

// TMX-O15
FT_TEST(test_template_tmx_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(0.0, owner.determinant());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    return (1);
}

// TMX-O16
FT_TEST(test_template_tmx_o16)
{
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    owner.at(1, 0) = 0.0;
    FT_ASSERT_EQ(0.0, owner.determinant());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// TMX-O17
FT_TEST(test_template_tmx_o17)
{
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    FT_ASSERT_EQ(-6.0, owner.determinant());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    return (1);
}

// TMX-O18
FT_TEST(test_template_tmx_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(0.0, owner.determinant());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(4U * sizeof(double), heap.control.denied_size);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    return (1);
}

// TMX-O19
FT_TEST(test_template_tmx_o19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    numeric other(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    other.at(1, 0) = 41.0;
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    std::unique_ptr<numeric> result(owner.add(other));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!result);
    FT_ASSERT_EQ(sizeof(numeric), heap.control.denied_size);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    FT_ASSERT_EQ(41.0, other.at(1, 0));
    return (1);
}

// TMX-O20
FT_TEST(test_template_tmx_o20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    numeric other(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    other.at(1, 0) = 41.0;
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    std::unique_ptr<numeric> result(owner.add(other));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!result);
    FT_ASSERT_EQ(4U * sizeof(double), heap.control.denied_size);
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    FT_ASSERT_EQ(41.0, other.at(1, 0));
    return (1);
}

// TMX-O21
FT_TEST(test_template_tmx_o21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    numeric other(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    other.at(1, 0) = 41.0;
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    std::unique_ptr<numeric> result(owner.multiply(other));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!result);
    FT_ASSERT_EQ(sizeof(numeric), heap.control.denied_size);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    FT_ASSERT_EQ(41.0, other.at(1, 0));
    return (1);
}

// TMX-O22
FT_TEST(test_template_tmx_o22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    numeric other(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    other.at(1, 0) = 41.0;
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    std::unique_ptr<numeric> result(owner.multiply(other));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!result);
    FT_ASSERT_EQ(4U * sizeof(double), heap.control.denied_size);
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    FT_ASSERT_EQ(41.0, other.at(1, 0));
    return (1);
}

// TMX-O23
FT_TEST(test_template_tmx_o23)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    std::unique_ptr<numeric> result(owner.transpose());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!result);
    FT_ASSERT_EQ(sizeof(numeric), heap.control.denied_size);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    return (1);
}

// TMX-O24
FT_TEST(test_template_tmx_o24)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    const auto attempts = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    std::unique_ptr<numeric> result(owner.transpose());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!result);
    FT_ASSERT_EQ(4U * sizeof(double), heap.control.denied_size);
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    return (1);
}

// TMX-O25
FT_TEST(test_template_tmx_o25)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.init(3, 1));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O26
FT_TEST(test_template_tmx_o26)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto ptr = &owner.at(1, 2);
    {
        parser_lock_error fault;
        FT_ASSERT(ptr != &owner.at(1, 2));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O27
FT_TEST(test_template_tmx_o27)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto &view = owner;
    const auto ptr = &owner.at(1, 2);
    {
        parser_lock_error fault;
        FT_ASSERT(ptr != &view.at(1, 2));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O28
FT_TEST(test_template_tmx_o28)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.rows());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O29
FT_TEST(test_template_tmx_o29)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.cols());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O30
FT_TEST(test_template_tmx_o30)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O31
FT_TEST(test_template_tmx_o31)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O32
FT_TEST(test_template_tmx_o32)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(2U, owner.rows());
    FT_ASSERT_EQ(3U, owner.cols());
    FT_ASSERT_EQ(17.0, owner.at(1, 2));
    return (1);
}

// TMX-O33
FT_TEST(test_template_tmx_o33)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// TMX-O34
FT_TEST(test_template_tmx_o34)
{
    numeric owner(2U, 3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(1, 2) = 17.0;
    (void)owner.at(2, 0);
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_INVALID_ARGUMENT), owner.get_error_str()));
    return (1);
}

// TMX-O35
FT_TEST(test_template_tmx_o35)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    numeric other(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    other.at(1, 0) = 41.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        std::unique_ptr<numeric> result(owner.add(other));
        FT_ASSERT(!result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    FT_ASSERT_EQ(41.0, other.at(1, 0));
    return (1);
}

// TMX-O36
FT_TEST(test_template_tmx_o36)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    numeric other(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    other.at(1, 0) = 41.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        std::unique_ptr<numeric> result(owner.multiply(other));
        FT_ASSERT(!result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    FT_ASSERT_EQ(41.0, other.at(1, 0));
    return (1);
}

// TMX-O37
FT_TEST(test_template_tmx_o37)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        std::unique_ptr<numeric> result(owner.transpose());
        FT_ASSERT(!result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    return (1);
}

// TMX-O38
FT_TEST(test_template_tmx_o38)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    numeric owner(2U, 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.at(0, 0) = 0.0;
    owner.at(0, 1) = 2.0;
    owner.at(1, 0) = 3.0;
    owner.at(1, 1) = 4.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0.0, owner.determinant());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0.0, owner.at(0, 0));
    FT_ASSERT_EQ(2.0, owner.at(0, 1));
    FT_ASSERT_EQ(3.0, owner.at(1, 0));
    FT_ASSERT_EQ(4.0, owner.at(1, 1));
    return (1);
}
