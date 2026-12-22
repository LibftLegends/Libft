#include "test_card_game_engine_guard_fixture.hpp"

static int32_t check_set_random_seed(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.set_random_seed(42U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_set_random_seed_uninitialised)
{
    return (check_set_random_seed(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_set_random_seed_destroyed)
{
    return (check_set_random_seed(FT_TRUE));
}

static int32_t check_get_random_state(ft_bool destroyed)
{
    card_game_engine engine;
    uint64_t state = 123U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_random_state(&state);
        return ;
    }));
    FT_ASSERT_EQ(123U, state);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_random_state_uninitialised)
{
    return (check_get_random_state(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_random_state_destroyed)
{
    return (check_get_random_state(FT_TRUE));
}

static int32_t check_random_bounded(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.random_bounded(5U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_random_bounded_uninitialised)
{
    return (check_random_bounded(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_random_bounded_destroyed)
{
    return (check_random_bounded(FT_TRUE));
}

static int32_t check_get_turn(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;
    uint32_t player = 98U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_turn(&value, &player);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(98U, player);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_turn_uninitialised)
{
    return (check_get_turn(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_turn_destroyed)
{
    return (check_get_turn(FT_TRUE));
}

static int32_t check_get_current_phase(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_current_phase(&value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_current_phase_uninitialised)
{
    return (check_get_current_phase(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_current_phase_destroyed)
{
    return (check_get_current_phase(FT_TRUE));
}

static int32_t check_get_phase(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_phase_definition phase{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    phase.phase_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_phase(1U, &phase);
        return ;
    }));
    FT_ASSERT_EQ(99U, phase.phase_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_phase_uninitialised)
{
    return (check_get_phase(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_phase_destroyed)
{
    return (check_get_phase(FT_TRUE));
}

static int32_t check_get_instance(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_card_instance instance{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    instance.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_instance(0U, 0U, &instance);
        return ;
    }));
    FT_ASSERT_EQ(99U, instance.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_instance_uninitialised)
{
    return (check_get_instance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_instance_destroyed)
{
    return (check_get_instance(FT_TRUE));
}

static int32_t check_add_card_modifier(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.add_card_modifier(
        0U, 0U, 1U, 2U, CARD_GAME_MODIFIER_PERMANENT, 0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_add_card_modifier_uninitialised)
{
    return (check_add_card_modifier(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_add_card_modifier_destroyed)
{
    return (check_add_card_modifier(FT_TRUE));
}

static int32_t check_remove_card_modifier(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.remove_card_modifier(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_remove_card_modifier_uninitialised)
{
    return (check_remove_card_modifier(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_remove_card_modifier_destroyed)
{
    return (check_remove_card_modifier(FT_TRUE));
}

static int32_t check_get_card_modifier(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_card_modifier modifier{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    modifier.modifier_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_card_modifier(1U, &modifier);
        return ;
    }));
    FT_ASSERT_EQ(99U, modifier.modifier_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_card_modifier_uninitialised)
{
    return (check_get_card_modifier(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_card_modifier_destroyed)
{
    return (check_get_card_modifier(FT_TRUE));
}

static int32_t check_get_effective_instance_stats(ft_bool destroyed)
{
    card_game_engine engine;
    int32_t attack = -7;
    int32_t health = -8;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_effective_instance_stats(0U, 0U, &attack, &health);
        return ;
    }));
    FT_ASSERT_EQ(-7, attack);
    FT_ASSERT_EQ(-8, health);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_effective_instance_stats_uninitialised)
{
    return (check_get_effective_instance_stats(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_effective_instance_stats_destroyed)
{
    return (check_get_effective_instance_stats(FT_TRUE));
}

static int32_t check_resolve_combat(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.resolve_combat(
        0U, 0U, 1U, 0U, CARD_GAME_COMBAT_ORDERED);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_resolve_combat_uninitialised)
{
    return (check_resolve_combat(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_resolve_combat_destroyed)
{
    return (check_resolve_combat(FT_TRUE));
}
