#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"
#include "test_parser_dom_fixture.hpp"
#include <memory>

namespace
{
using scheduler_record = ft_task_scheduler::scheduled_task;
struct record_marker
{
    uint32_t hits = 0;
};

int32_t populate_record(scheduler_record &record,
    const std::shared_ptr<record_marker> &marker, int32_t id)
{
    if (record.initialize() != FT_ERR_SUCCESS)
        return (0);
    auto state = std::make_unique<ft_scheduled_task_state>();
    if (state->initialize() != FT_ERR_SUCCESS)
        return (0);
    record._state.reset(state.get());
    if (record._state.get() != state.get())
        return (0);
    (void)state.release();
    record._function = ft_function<void()>([marker]() { ++marker->hits; });
    record._interval_ms = id;
    record._time.milliseconds = id + 2;
    record._trace_id = static_cast<uint64_t>(id + 3);
    record._parent_id = static_cast<uint64_t>(id + 4);
    record._label = "fixture";
    return (record._function && record._state.use_count() == 1);
}

bool record_intact(scheduler_record &record, const ft_scheduled_task_state *expected)
{
    return (record.is_initialised() && record._state.get() == expected
        && record._interval_ms == 13 && record._time.milliseconds == 15
        && record._trace_id == 16 && record._parent_id == 17
        && record._label && !std::strcmp(record._label, "fixture") && record._function);
}
}

// TS-ARG-01
FT_TEST(test_threading_ts_arg_01)
{
    ft_task_scheduler::scheduled_task source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_task_scheduler::scheduled_task owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// TS-ARG-03
FT_TEST(test_threading_ts_arg_03)
{
    auto marker = std::make_shared<record_marker>();
    scheduler_record source;
    FT_ASSERT(populate_record(source, marker, 13));
    const auto *identity = source._state.get();
    auto previous = std::make_shared<record_marker>();
    std::weak_ptr<record_marker> retired = previous;
    scheduler_record owner;
    FT_ASSERT(populate_record(owner, previous, 41));
    previous.reset();
    ft_sharedptr<ft_scheduled_task_state> retained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retained.initialize(owner._state));
    FT_ASSERT_EQ(2, retained.use_count());
    FT_ASSERT(!retired.expired());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT(retired.expired());
    FT_ASSERT_EQ(1, retained.use_count());
    FT_ASSERT(record_intact(owner, identity));
    owner._function();
    FT_ASSERT_EQ(1U, marker->hits);
    FT_ASSERT(record_intact(source, identity));
    source._function();
    FT_ASSERT_EQ(2U, marker->hits);
    FT_ASSERT_EQ(2, source._state.use_count());
    return (1);
}

// TS-ARG-11
FT_TEST(test_threading_ts_arg_11)
{
    ft_task_scheduler::scheduled_task source;
    auto previous = std::make_shared<record_marker>();
    std::weak_ptr<record_marker> retired = previous;
    scheduler_record owner;
    FT_ASSERT(populate_record(owner, previous, 41));
    previous.reset();
    ft_sharedptr<ft_scheduled_task_state> retained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retained.initialize(owner._state));
    FT_ASSERT_EQ(2, retained.use_count());
    FT_ASSERT(!retired.expired());
    const auto *prior = owner._state.get();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "scheduled_task::initialize",
        "scheduled_task::initialize", [&]() { (void)owner.initialize(source); },
        [&]() { return (owner._state.get() == prior && !retired.expired() && owner._interval_ms == 41); }));
    return (1);
}

// TS-ARG-13
FT_TEST(test_threading_ts_arg_13)
{
    auto marker = std::make_shared<record_marker>();
    scheduler_record source;
    FT_ASSERT(populate_record(source, marker, 13));
    const auto *identity = source._state.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT(record_intact(source, identity));
    source._function();
    FT_ASSERT_EQ(1U, marker->hits);
    FT_ASSERT_EQ(1, source._state.use_count());
    return (1);
}

// TS-ARG-02
FT_TEST(test_threading_ts_arg_02)
{
    ft_task_scheduler::scheduled_task source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_task_scheduler::scheduled_task owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// TS-ARG-04
FT_TEST(test_threading_ts_arg_04)
{
    auto marker = std::make_shared<record_marker>();
    scheduler_record source;
    FT_ASSERT(populate_record(source, marker, 13));
    const auto *identity = source._state.get();
    auto previous = std::make_shared<record_marker>();
    std::weak_ptr<record_marker> retired = previous;
    scheduler_record owner;
    FT_ASSERT(populate_record(owner, previous, 41));
    previous.reset();
    ft_sharedptr<ft_scheduled_task_state> retained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retained.initialize(owner._state));
    FT_ASSERT_EQ(2, retained.use_count());
    FT_ASSERT(!retired.expired());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_move(source));
    FT_ASSERT(retired.expired());
    FT_ASSERT_EQ(1, retained.use_count());
    FT_ASSERT(record_intact(owner, identity));
    owner._function();
    FT_ASSERT_EQ(1U, marker->hits);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(1, owner._state.use_count());
    return (1);
}

// TS-ARG-12
FT_TEST(test_threading_ts_arg_12)
{
    ft_task_scheduler::scheduled_task source;
    auto previous = std::make_shared<record_marker>();
    std::weak_ptr<record_marker> retired = previous;
    scheduler_record owner;
    FT_ASSERT(populate_record(owner, previous, 41));
    previous.reset();
    ft_sharedptr<ft_scheduled_task_state> retained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retained.initialize(owner._state));
    FT_ASSERT_EQ(2, retained.use_count());
    FT_ASSERT(!retired.expired());
    const auto *prior = owner._state.get();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "scheduled_task::initialize_move",
        "scheduled_task::initialize_move", [&]() { (void)owner.initialize_move(source); },
        [&]() { return (owner._state.get() == prior && !retired.expired() && owner._interval_ms == 41); }));
    return (1);
}

// TS-ARG-14
FT_TEST(test_threading_ts_arg_14)
{
    auto marker = std::make_shared<record_marker>();
    scheduler_record source;
    FT_ASSERT(populate_record(source, marker, 13));
    const auto *identity = source._state.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_move(source));
    FT_ASSERT(record_intact(source, identity));
    source._function();
    FT_ASSERT_EQ(1U, marker->hits);
    FT_ASSERT_EQ(1, source._state.use_count());
    return (1);
}

// TS-ARG-05
FT_TEST(test_threading_ts_arg_05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_task_scheduler::scheduled_task owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._state.get_lifecycle_state());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    FT_ASSERT(!owner._function);
    return (1);
}

// TS-ARG-06
FT_TEST(test_threading_ts_arg_06)
{
    ft_task_scheduler::scheduled_task owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._state.get_lifecycle_state());
    FT_ASSERT(!owner._state.get() && !owner._function && !owner._label);
    FT_ASSERT_EQ(0, owner._interval_ms);
    FT_ASSERT_EQ(0, owner._time.milliseconds);
    FT_ASSERT(!owner._trace_id && !owner._parent_id);
    return (1);
}

// TS-ARG-07
FT_TEST(test_threading_ts_arg_07)
{
    ft_task_scheduler::scheduled_task owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "scheduled_task::initialize",
        "scheduled_task::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TS-ARG-08
FT_TEST(test_threading_ts_arg_08)
{
    ft_task_scheduler::scheduled_task owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._state.get_lifecycle_state());
    return (1);
}

// TS-ARG-09
FT_TEST(test_threading_ts_arg_09)
{
    auto previous = std::make_shared<record_marker>();
    std::weak_ptr<record_marker> retired = previous;
    scheduler_record owner;
    FT_ASSERT(populate_record(owner, previous, 41));
    previous.reset();
    ft_sharedptr<ft_scheduled_task_state> retained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retained.initialize(owner._state));
    FT_ASSERT_EQ(2, retained.use_count());
    FT_ASSERT(!retired.expired());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(retired.expired());
    FT_ASSERT_EQ(1, retained.use_count());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// TS-ARG-10
FT_TEST(test_threading_ts_arg_10)
{
    auto previous = std::make_shared<record_marker>();
    std::weak_ptr<record_marker> retired = previous;
    scheduler_record owner;
    FT_ASSERT(populate_record(owner, previous, 41));
    previous.reset();
    ft_sharedptr<ft_scheduled_task_state> retained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retained.initialize(owner._state));
    FT_ASSERT_EQ(2, retained.use_count());
    FT_ASSERT(!retired.expired());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(retired.expired());
    FT_ASSERT_EQ(1, retained.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(retired.expired());
    FT_ASSERT_EQ(1, retained.use_count());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// TS-ARG-15
FT_TEST(test_threading_ts_arg_15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    auto marker = std::make_shared<record_marker>();
    scheduler_record source;
    FT_ASSERT(populate_record(source, marker, 13));
    const auto *identity = source._state.get();
    ft_task_scheduler::scheduled_task owner;
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(sizeof(std::shared_ptr<record_marker>), heap.control.denied_size);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1, source._state.use_count());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(record_intact(source, identity));
    source._function();
    FT_ASSERT_EQ(1U, marker->hits);
    return (1);
}

// TS-ARG-16
FT_TEST(test_threading_ts_arg_16)
{
    auto previous = std::make_shared<record_marker>();
    std::weak_ptr<record_marker> retired = previous;
    scheduler_record owner;
    FT_ASSERT(populate_record(owner, previous, 41));
    previous.reset();
    ft_sharedptr<ft_scheduled_task_state> retained;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retained.initialize(owner._state));
    FT_ASSERT_EQ(2, retained.use_count());
    FT_ASSERT(!retired.expired());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(retired.expired());
    FT_ASSERT_EQ(1, retained.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._state.get_lifecycle_state());
    FT_ASSERT(!owner._state.get() && !owner._function && !owner._label);
    FT_ASSERT_EQ(0, owner._interval_ms);
    FT_ASSERT_EQ(0, owner._time.milliseconds);
    FT_ASSERT(!owner._trace_id && !owner._parent_id);
    return (1);
}
