#include "test_card_game_engine_guard_fixture.hpp"

static int32_t check_deck_push_top(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_push_top(0U, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_push_top_uninitialised)
{
    return (check_deck_push_top(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_push_top_destroyed)
{
    return (check_deck_push_top(FT_TRUE));
}

static int32_t check_deck_push_bottom(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_push_bottom(0U, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_push_bottom_uninitialised)
{
    return (check_deck_push_bottom(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_push_bottom_destroyed)
{
    return (check_deck_push_bottom(FT_TRUE));
}

static int32_t check_deck_insert_at(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_insert_at(0U, 0U, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_insert_at_uninitialised)
{
    return (check_deck_insert_at(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_insert_at_destroyed)
{
    return (check_deck_insert_at(FT_TRUE));
}

static int32_t check_deck_push_top_instance(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_push_top_instance(0U, 77U, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_push_top_instance_uninitialised)
{
    return (check_deck_push_top_instance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_push_top_instance_destroyed)
{
    return (check_deck_push_top_instance(FT_TRUE));
}

static int32_t check_deck_push_bottom_instance(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_push_bottom_instance(0U, 77U, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_push_bottom_instance_uninitialised)
{
    return (check_deck_push_bottom_instance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_push_bottom_instance_destroyed)
{
    return (check_deck_push_bottom_instance(FT_TRUE));
}

static int32_t check_deck_insert_instance_at(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_insert_instance_at(0U, 0U, 77U, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_insert_instance_at_uninitialised)
{
    return (check_deck_insert_instance_at(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_insert_instance_at_destroyed)
{
    return (check_deck_insert_instance_at(FT_TRUE));
}

static int32_t check_deck_inspect(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_inspect(0U, 0U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_inspect_uninitialised)
{
    return (check_deck_inspect(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_inspect_destroyed)
{
    return (check_deck_inspect(FT_TRUE));
}

static int32_t check_deck_get_instance(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_get_instance(0U, 1U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_get_instance_uninitialised)
{
    return (check_deck_get_instance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_get_instance_destroyed)
{
    return (check_deck_get_instance(FT_TRUE));
}

static int32_t check_deck_draw_instance(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_draw_instance(0U, 1U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_draw_instance_uninitialised)
{
    return (check_deck_draw_instance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_draw_instance_destroyed)
{
    return (check_deck_draw_instance(FT_TRUE));
}

static int32_t check_deck_peek_top(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_peek_top(0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_peek_top_uninitialised)
{
    return (check_deck_peek_top(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_peek_top_destroyed)
{
    return (check_deck_peek_top(FT_TRUE));
}

static int32_t check_deck_peek_bottom(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_peek_bottom(0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_peek_bottom_uninitialised)
{
    return (check_deck_peek_bottom(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_peek_bottom_destroyed)
{
    return (check_deck_peek_bottom(FT_TRUE));
}

static int32_t check_deck_draw_top_id_output(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_draw_top(0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_draw_top_id_output_uninitialised)
{
    return (check_deck_draw_top_id_output(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_draw_top_id_output_destroyed)
{
    return (check_deck_draw_top_id_output(FT_TRUE));
}

static int32_t check_deck_draw_top_card_output(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_draw_top(0U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_draw_top_card_output_uninitialised)
{
    return (check_deck_draw_top_card_output(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_draw_top_card_output_destroyed)
{
    return (check_deck_draw_top_card_output(FT_TRUE));
}

static int32_t check_deck_draw_bottom(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_draw_bottom(0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_draw_bottom_uninitialised)
{
    return (check_deck_draw_bottom(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_draw_bottom_destroyed)
{
    return (check_deck_draw_bottom(FT_TRUE));
}

static int32_t check_deck_remove(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.deck_remove(0U, 91U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_deck_remove_uninitialised)
{
    return (check_deck_remove(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_deck_remove_destroyed)
{
    return (check_deck_remove(FT_TRUE));
}

static int32_t check_shuffle_deck_external_rng(ft_bool destroyed)
{
    card_game_engine engine;
    uint64_t state = 123U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.shuffle_deck(0U, &state);
        return ;
    }));
    FT_ASSERT_EQ(123U, state);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_shuffle_deck_external_rng_uninitialised)
{
    return (check_shuffle_deck_external_rng(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_shuffle_deck_external_rng_destroyed)
{
    return (check_shuffle_deck_external_rng(FT_TRUE));
}

static int32_t check_shuffle_deck_owned_rng(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.shuffle_deck(0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_shuffle_deck_owned_rng_uninitialised)
{
    return (check_shuffle_deck_owned_rng(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_shuffle_deck_owned_rng_destroyed)
{
    return (check_shuffle_deck_owned_rng(FT_TRUE));
}
