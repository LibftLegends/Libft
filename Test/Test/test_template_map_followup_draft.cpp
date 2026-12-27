#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/map.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"

namespace
{
struct stage_value
{
    static inline thread_local int32_t reject{};
    static inline thread_local int32_t live{};
    static inline thread_local int32_t failures{};
    static inline thread_local bool moved{};
    int32_t id{};
    bool counted{};

    stage_value() = default;
    stage_value(int32_t value) : id(value) {}
    ~stage_value()
    {
        if (counted)
            --live;
    }
    bool operator==(const stage_value &other) const { return (id == other.id); }
    int32_t initialize(const stage_value &src)
    {
        if (src.id == reject)
        {
            ++failures;
            return (FT_ERR_NO_MEMORY);
        }
        id = src.id;
        counted = true;
        ++live;
        return (FT_ERR_SUCCESS);
    }
    int32_t initialize(stage_value &&src)
    {
        moved = true;
        const int32_t status = initialize(src);
        if (status == FT_ERR_SUCCESS)
            src.id = -1;
        return (status);
    }
};
struct deny_stage
{
    explicit deny_stage(int32_t id)
    {
        stage_value::reject = id;
        stage_value::failures = 0;
        stage_value::moved = false;
    }
    ~deny_stage() { stage_value::reject = 0; }
};
using staged_map = ft_map<stage_value, stage_value>;
}

// MPO-L02
FT_TEST(test_template_mpo_l02)
{
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(2U, owner.capacity());
    FT_ASSERT(owner.empty());
    return (1);
}

// MPO-L03
FT_TEST(test_template_mpo_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    using entry = Pair<int32_t, int32_t>;
    FT_ASSERT_EQ(2U * sizeof(entry), heap.control.denied_size);
    return (1);
}

// MPO-L04
FT_TEST(test_template_mpo_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    using entry = Pair<int32_t, int32_t>;
    FT_ASSERT_EQ(2U * sizeof(entry), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(2U, owner.capacity());
    FT_ASSERT(owner.empty());
    return (1);
}

// MPO-L05
FT_TEST(test_template_mpo_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MPO-L06
FT_TEST(test_template_mpo_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    const auto first = owner.find(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move_from(owner));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(first == owner.find(1));
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    return (1);
}

// MPO-L09
FT_TEST(test_template_mpo_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    const auto first = owner.find(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_from(owner));
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(first == owner.find(1));
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    return (1);
}

// MPO-L07
FT_TEST(test_template_mpo_l07)
{
    ft_map<int32_t, int32_t> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto first = source.find(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move_from(source));
    FT_ASSERT(first == owner.find(1));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    FT_ASSERT_EQ(20, owner.at(2));
    return (1);
}

// MPO-L08
FT_TEST(test_template_mpo_l08)
{
    ft_map<int32_t, int32_t> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(9, 81);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.find(9) == owner.end());
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    FT_ASSERT_EQ(20, owner.at(2));
    return (1);
}

// MPO-L10
FT_TEST(test_template_mpo_l10)
{
    ft_map<int32_t, int32_t> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_from(source));
    owner.at(1) = 37;
    FT_ASSERT_EQ(37, owner.at(1));
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(10, source.at(1));
    FT_ASSERT_EQ(20, source.at(2));
    return (1);
}

// MPO-L11
FT_TEST(test_template_mpo_l11)
{
    ft_map<int32_t, int32_t> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    ft_map<int32_t, int32_t> owner(2U);
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.copy_from(source));
    }
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(10, source.at(1));
    FT_ASSERT_EQ(20, source.at(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_from(source));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    FT_ASSERT_EQ(20, owner.at(2));
    return (1);
}

// MPO-L12
FT_TEST(test_template_mpo_l12)
{
    ft_map<int32_t, int32_t> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    ft_map<int32_t, int32_t> owner(2U);
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.move_from(source));
    }
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(10, source.at(1));
    FT_ASSERT_EQ(20, source.at(2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move_from(source));
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    FT_ASSERT_EQ(20, owner.at(2));
    return (1);
}

// MPO-O01
FT_TEST(test_template_mpo_o01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, node_sample> owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, node_sample(10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto original = owner.find(1);
    node_sample input(20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.insert(2, ft_move(input));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(20, input.value);
    FT_ASSERT(owner.find(1) == original);
    FT_ASSERT_EQ(10, owner.at(1).value);
    FT_ASSERT_EQ(1U, owner.size());
    return (1);
}

// MPO-O02
FT_TEST(test_template_mpo_o02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto live = stage_value::live;
    const auto attempts = heap.control.allocation_attempts;
    stage_value input(20);
    {
        deny_stage fault(2);
        owner.insert(2, input);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT(owner.find(2) == owner.end());
    return (1);
}

// MPO-O03
FT_TEST(test_template_mpo_o03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto live = stage_value::live;
    const auto attempts = heap.control.allocation_attempts;
    stage_value input(20);
    {
        deny_stage fault(20);
        owner.insert(2, input);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT(owner.find(2) == owner.end());
    return (1);
}

// MPO-O04
FT_TEST(test_template_mpo_o04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto live = stage_value::live;
    const auto attempts = heap.control.allocation_attempts;
    stage_value input(20);
    {
        deny_stage fault(2);
        owner.insert(2, input);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT(owner.find(2) == owner.end());
    return (1);
}

// MPO-O05
FT_TEST(test_template_mpo_o05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto live = stage_value::live;
    const auto attempts = heap.control.allocation_attempts;
    stage_value input(20);
    {
        deny_stage fault(20);
        owner.insert(2, input);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT(owner.find(2) == owner.end());
    return (1);
}

// MPO-O06
FT_TEST(test_template_mpo_o06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto live = stage_value::live;
    const auto attempts = heap.control.allocation_attempts;
    stage_value input(20);
    {
        deny_stage fault(2);
        owner.insert(2, ft_move(input));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT(owner.find(2) == owner.end());
    FT_ASSERT_EQ(20, input.id);
    return (1);
}

// MPO-O07
FT_TEST(test_template_mpo_o07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto live = stage_value::live;
    const auto attempts = heap.control.allocation_attempts;
    stage_value input(20);
    {
        deny_stage fault(20);
        owner.insert(2, ft_move(input));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
        FT_ASSERT(stage_value::moved);

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT(owner.find(2) == owner.end());
    return (1);
}

// MPO-O08
FT_TEST(test_template_mpo_o08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto original = owner.find(1);
    const auto live = stage_value::live;
    const auto attempts = heap.control.allocation_attempts;
    stage_value input(20);
    {
        deny_stage fault(1);
        owner.insert(2, input);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT(owner.find(2) == owner.end());
    FT_ASSERT(owner.find(1) == original);
    return (1);
}

// MPO-O09
FT_TEST(test_template_mpo_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto original = owner.find(1);
    const auto live = stage_value::live;
    const auto attempts = heap.control.allocation_attempts;
    stage_value input(20);
    {
        deny_stage fault(1);
        owner.insert(2, ft_move(input));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT(owner.find(2) == owner.end());
    FT_ASSERT(owner.find(1) == original);
    FT_ASSERT_EQ(20, input.id);
    return (1);
}

// MPO-O10
FT_TEST(test_template_mpo_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(9, 81);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.copy_from(source));
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(81, owner.at(9));
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(10, source.at(1));
    FT_ASSERT_EQ(20, source.at(2));
    return (1);
}

// MPO-O11
FT_TEST(test_template_mpo_o11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    staged_map owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(9, 81);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto live = stage_value::live;
    {
        deny_stage fault(2);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.copy_from(source));

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(10, source.at(1).id);
    FT_ASSERT_EQ(20, source.at(2).id);
    FT_ASSERT_EQ(81, owner.at(9).id);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    return (1);
}

// MPO-O12
FT_TEST(test_template_mpo_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    staged_map owner;
    const auto live = stage_value::live;
    {
        deny_stage fault(2);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.copy_from(source));

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(2U, source.size());
    FT_ASSERT_EQ(10, source.at(1).id);
    FT_ASSERT_EQ(20, source.at(2).id);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.is_initialised());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// MPO-O13
FT_TEST(test_template_mpo_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(3, 30);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto live = stage_value::live;
    const auto original = owner.find(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.remove_transactional(2));
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner.find(1) == original);
    FT_ASSERT_EQ(3U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT_EQ(20, owner.at(2).id);
    FT_ASSERT_EQ(30, owner.at(3).id);
    FT_ASSERT(owner.find(2) == original + 1);
    FT_ASSERT(owner.find(3) == original + 2);
    return (1);
}

// MPO-O14
FT_TEST(test_template_mpo_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    staged_map owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(3, 30);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto live = stage_value::live;
    const auto original = owner.find(1);
    {
        deny_stage fault(1);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.remove_transactional(2));

        FT_ASSERT_EQ(1, stage_value::failures);
    }
    FT_ASSERT_EQ(live, stage_value::live);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner.find(1) == original);
    FT_ASSERT_EQ(3U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1).id);
    FT_ASSERT_EQ(20, owner.at(2).id);
    FT_ASSERT_EQ(30, owner.at(3).id);
    FT_ASSERT(owner.find(2) == original + 1);
    FT_ASSERT(owner.find(3) == original + 2);
    return (1);
}

// MPO-O15
FT_TEST(test_template_mpo_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto original = owner.find(1);
    const auto attempts = heap.control.allocation_attempts;
    owner.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.find(1) == original);
    FT_ASSERT_EQ(2U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    FT_ASSERT_EQ(20, owner.at(2));
    return (1);
}

// MPO-O16
FT_TEST(test_template_mpo_o16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    owner.insert(2, 37);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(37, owner.at(2));
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// MPO-O17
FT_TEST(test_template_mpo_o17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    owner.insert(3, 30);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    FT_ASSERT_EQ(20, owner.at(2));
    FT_ASSERT_EQ(30, owner.at(3));
    return (1);
}

// MPO-O18
FT_TEST(test_template_mpo_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.insert(2, 20);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.insert(3, 30);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    const auto &view = owner;
    const auto result = view.find(3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(result == view.end());
    return (1);
}

// MPO-O19
FT_TEST(test_template_mpo_o19)
{
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto &view = owner;
    const auto result = view.find(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(result != view.end());
    FT_ASSERT_EQ(10, result->value);
    return (1);
}

// MPO-O20
FT_TEST(test_template_mpo_o20)
{
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto &view = owner;
    (void)view.at(9);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// MPO-O21
FT_TEST(test_template_mpo_o21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, node_sample> owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, node_sample(10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    node_sample input(20);
    {
        parser_lock_error fault;
        owner.insert(2, input);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(20, input.value);
    FT_ASSERT_EQ(10, owner.at(1).value);
    FT_ASSERT_EQ(1U, owner.size());
    return (1);
}

// MPO-O22
FT_TEST(test_template_mpo_o22)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, node_sample> owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, node_sample(10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    node_sample input(20);
    {
        parser_lock_error fault;
        owner.insert(2, ft_move(input));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(20, input.value);
    FT_ASSERT_EQ(10, owner.at(1).value);
    FT_ASSERT_EQ(1U, owner.size());
    return (1);
}

// MPO-O23
FT_TEST(test_template_mpo_o23)
{
    ft_map<int32_t, int32_t> owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    Pair<int32_t, int32_t> next(2, 20);
    int32_t calls = 0;
    auto relocate = [&](auto &dst, auto &src) noexcept { ++calls; dst = ft_move(src); };
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.insert_unique(next, relocate));
    }
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    return (1);
}

// MPO-O24
FT_TEST(test_template_mpo_o24)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    return (1);
}

// MPO-O25
FT_TEST(test_template_mpo_o25)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    const auto saved = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto status = owner.enable_thread_safety();
    const bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    return (1);
}

// MPO-O26
FT_TEST(test_template_mpo_o26)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    const auto saved = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto status = owner.enable_thread_safety();
    const bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(1U, owner.size());
    FT_ASSERT_EQ(10, owner.at(1));
    return (1);
}
