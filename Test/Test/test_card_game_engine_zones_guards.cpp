#include "test_card_game_engine_guard_fixture.hpp"

static int32_t check_zone_push_top(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_push_top(0U, 41U, 91U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_push_top_uninitialised)
{
    return (check_zone_push_top(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_push_top_destroyed)
{
    return (check_zone_push_top(FT_TRUE));
}

static int32_t check_zone_push_bottom(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_push_bottom(0U, 41U, 91U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_push_bottom_uninitialised)
{
    return (check_zone_push_bottom(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_push_bottom_destroyed)
{
    return (check_zone_push_bottom(FT_TRUE));
}

static int32_t check_zone_insert_at(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_insert_at(0U, 41U, 0U, 91U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_insert_at_uninitialised)
{
    return (check_zone_insert_at(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_insert_at_destroyed)
{
    return (check_zone_insert_at(FT_TRUE));
}

static int32_t check_zone_inspect(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_inspect(0U, 41U, 0U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_inspect_uninitialised)
{
    return (check_zone_inspect(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_inspect_destroyed)
{
    return (check_zone_inspect(FT_TRUE));
}

static int32_t check_zone_pop_top(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_pop_top(0U, 41U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_pop_top_uninitialised)
{
    return (check_zone_pop_top(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_pop_top_destroyed)
{
    return (check_zone_pop_top(FT_TRUE));
}

static int32_t check_zone_pop_bottom(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_pop_bottom(0U, 41U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_pop_bottom_uninitialised)
{
    return (check_zone_pop_bottom(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_pop_bottom_destroyed)
{
    return (check_zone_pop_bottom(FT_TRUE));
}

static int32_t check_zone_remove_instance(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_remove_instance(0U, 41U, 1U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_remove_instance_uninitialised)
{
    return (check_zone_remove_instance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_remove_instance_destroyed)
{
    return (check_zone_remove_instance(FT_TRUE));
}

static int32_t check_zone_move_instance(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_move_instance(0U, 41U, 42U, 1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_move_instance_uninitialised)
{
    return (check_zone_move_instance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_move_instance_destroyed)
{
    return (check_zone_move_instance(FT_TRUE));
}

static int32_t check_zone_shuffle_external_rng(ft_bool destroyed)
{
    card_game_engine engine;
    uint64_t state = 123U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_shuffle(0U, 41U, &state);
        return ;
    }));
    FT_ASSERT_EQ(123U, state);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_shuffle_external_rng_uninitialised)
{
    return (check_zone_shuffle_external_rng(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_shuffle_external_rng_destroyed)
{
    return (check_zone_shuffle_external_rng(FT_TRUE));
}

static int32_t check_zone_shuffle_owned_rng(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.zone_shuffle(0U, 41U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_zone_shuffle_owned_rng_uninitialised)
{
    return (check_zone_shuffle_owned_rng(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_zone_shuffle_owned_rng_destroyed)
{
    return (check_zone_shuffle_owned_rng(FT_TRUE));
}

static int32_t check_get_zone_count(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_zone_count(0U, 41U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_zone_count_uninitialised)
{
    return (check_get_zone_count(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_zone_count_destroyed)
{
    return (check_get_zone_count(FT_TRUE));
}
