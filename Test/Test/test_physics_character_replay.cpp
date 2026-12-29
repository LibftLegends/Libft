#include "test_physics_helpers.hpp"
#include "../../Modules/Physics/Character/character.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

struct motion_replay
{
    const geometry_aabb3 *wall;
    ft_size_t count;
    ft_physics_body body;
    ft_physics_vector delta;
    ft_simulation_record record;
};

static int32_t prepare_step(void *context, const ft_simulation_tick &tick) noexcept
{
    motion_replay &world = *static_cast<motion_replay *>(context);

    world.delta = {};
    if (tick.actions.held & 1U)
        world.delta.z = 5.0;
    return (FT_ERR_SUCCESS);
}

static int32_t step_character(void *context, const ft_simulation_tick &) noexcept
{
    motion_replay &world = *static_cast<motion_replay *>(context);
    ft_character_motion motion = {};
    const int32_t status = physics_move_character(world.body, world.delta,
        world.wall, world.count, motion);

    if (status == FT_ERR_SUCCESS)
        world.body.center = motion.center;
    return (status);
}

static uint64_t position_hash(const void *context) noexcept
{
    return (static_cast<uint64_t>(static_cast<const motion_replay *>(context)->body.center.z));
}

static void record_step(void *context, const ft_simulation_record &entry) noexcept
{
    static_cast<motion_replay *>(context)->record = entry;
    return ;
}

FT_TEST(test_physics_character_replay_reports_first_missing_wall_tick)
{
    geometry_aabb3 wall;
    const ft_simulation_config config = {60U, 42U, 1U};
    ft_simulation_callbacks callbacks = {};
    ft_simulation original;
    ft_simulation replay;
    ft_simulation broken;
    ft_simulation_difference difference = {};
    motion_replay game = {&wall, 1U, {{}, {50.0, 100.0, 50.0}}, {}, {}};
    motion_replay copy = game;
    motion_replay missing = game;

    missing.count = 0U;
    callbacks.update = prepare_step;
    callbacks.physics = step_character;
    callbacks.record = record_step;
    callbacks.state_hash = position_hash;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, setup_obstacle(wall, {-500.0, -200.0, 500.0}, {500.0, 200.0, 510.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.initialize(config, callbacks, &game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replay.initialize(config, callbacks, &copy));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, broken.initialize(config, callbacks, &missing));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, original.submit({1U, 1U, 0U}));
    uint64_t tick = 0U;

    while (tick <= 120U)
    {
        if (tick == 120U)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, original.submit({0U, 0U, 1U}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, original.step());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, replay.replay(game.record, difference));
        FT_ASSERT_DOUBLE_EQ(game.body.center.z, copy.body.center.z);
        if (tick < 90U)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, broken.replay(game.record, difference));
        if (tick == 90U)
        {
            FT_ASSERT_EQ(FT_ERR_INVALID_STATE, broken.replay(game.record, difference));
            FT_ASSERT_EQ(90U, difference.tick);
            FT_ASSERT_EQ(450U, difference.expected);
            FT_ASSERT_EQ(455U, difference.actual);
        }
        ++tick;
    }
    FT_ASSERT_EQ(121U, replay.completed_ticks());
    FT_ASSERT_DOUBLE_EQ(450.0, copy.body.center.z);
    return (1);
}
