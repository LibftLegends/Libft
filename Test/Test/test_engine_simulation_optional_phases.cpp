#include "test_engine_simulation_callback_helpers.hpp"

static int32_t verify_optional_phases(ft_simulation_callbacks callbacks,
    uint32_t expected_order)
{
    ft_simulation simulation;
    simulation_dispatch_probe probe = {};

    callbacks.update = guard_update;
    callbacks.state_hash = guard_hash;
    callbacks.record = guard_record;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({1U, 0U, 0U}, callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(expected_order, probe.entry.state_hash);
    FT_ASSERT_EQ(expected_order * 10U + 7U, probe.order);
    FT_ASSERT_EQ(1U, simulation.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_order_update_only)
{
    ft_simulation_callbacks callbacks = {};

    return (verify_optional_phases(callbacks, 2U));
}

FT_TEST(test_engine_simulation_order_input)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.input = guard_input;
    return (verify_optional_phases(callbacks, 12U));
}

FT_TEST(test_engine_simulation_order_physics)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.physics = guard_physics;
    return (verify_optional_phases(callbacks, 23U));
}

FT_TEST(test_engine_simulation_order_input_physics)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.input = guard_input;
    callbacks.physics = guard_physics;
    return (verify_optional_phases(callbacks, 123U));
}

FT_TEST(test_engine_simulation_order_events)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.events = guard_events;
    return (verify_optional_phases(callbacks, 24U));
}

FT_TEST(test_engine_simulation_order_input_events)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.input = guard_input;
    callbacks.events = guard_events;
    return (verify_optional_phases(callbacks, 124U));
}

FT_TEST(test_engine_simulation_order_physics_events)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.physics = guard_physics;
    callbacks.events = guard_events;
    return (verify_optional_phases(callbacks, 234U));
}

FT_TEST(test_engine_simulation_order_input_physics_events)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.input = guard_input;
    callbacks.physics = guard_physics;
    callbacks.events = guard_events;
    return (verify_optional_phases(callbacks, 1234U));
}

FT_TEST(test_engine_simulation_order_commit)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.commit = guard_commit;
    return (verify_optional_phases(callbacks, 25U));
}

FT_TEST(test_engine_simulation_order_input_commit)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.input = guard_input;
    callbacks.commit = guard_commit;
    return (verify_optional_phases(callbacks, 125U));
}

FT_TEST(test_engine_simulation_order_physics_commit)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.physics = guard_physics;
    callbacks.commit = guard_commit;
    return (verify_optional_phases(callbacks, 235U));
}

FT_TEST(test_engine_simulation_order_input_physics_commit)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.input = guard_input;
    callbacks.physics = guard_physics;
    callbacks.commit = guard_commit;
    return (verify_optional_phases(callbacks, 1235U));
}

FT_TEST(test_engine_simulation_order_events_commit)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.events = guard_events;
    callbacks.commit = guard_commit;
    return (verify_optional_phases(callbacks, 245U));
}

FT_TEST(test_engine_simulation_order_input_events_commit)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.input = guard_input;
    callbacks.events = guard_events;
    callbacks.commit = guard_commit;
    return (verify_optional_phases(callbacks, 1245U));
}

FT_TEST(test_engine_simulation_order_physics_events_commit)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.physics = guard_physics;
    callbacks.events = guard_events;
    callbacks.commit = guard_commit;
    return (verify_optional_phases(callbacks, 2345U));
}

FT_TEST(test_engine_simulation_order_input_physics_events_commit)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.input = guard_input;
    callbacks.physics = guard_physics;
    callbacks.events = guard_events;
    callbacks.commit = guard_commit;
    return (verify_optional_phases(callbacks, 12345U));
}
