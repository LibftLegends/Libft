#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_format.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t setup_format(card_game_format &owner, uint32_t id)
{
    static card_game_format_config config;

    ft_bzero(&config, sizeof(config));
    config.format_id = id;
    config.revision = 2U;
    config.profile_id = 3U;
    config.corpus_version = 11U;
    config.global_copy_limit = 6U;
    config.minimum_main_cards = 2U;
    config.maximum_main_cards = 4U;
    config.maximum_extra_cards = 1U;
    config.maximum_side_cards = 1U;
    config.legal_card_count = 2U;
    config.legal_cards[0].card_id = 10U;
    config.legal_cards[0].copy_limit = 6U;
    config.legal_cards[0].policy = CARD_GAME_FORMAT_CARD_LEGAL;
    config.legal_cards[1].card_id = 20U;
    config.legal_cards[1].copy_limit = 1U;
    config.legal_cards[1].policy = CARD_GAME_FORMAT_CARD_BANNED;
    config.exception_count = 1U;
    config.exceptions[0].exception_id = 90U;
    config.exceptions[0].card_id = 10U;
    config.exceptions[0].rule_id = 5U;
    config.exceptions[0].replacement_program_id = 12U;
    config.exceptions[0].priority = 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    return (1);
}

static card_game_deck format_deck()
{
    card_game_deck deck{};

    deck.profile_id = 3U;
    deck.format_id = 7U;
    deck.corpus_version = 11U;
    deck.zone_count = 1U;
    deck.zones[0].zone_id = CARD_GAME_DECK_ZONE_MAIN;
    deck.zones[0].entry_count = 1U;
    deck.zones[0].entries[0] = {10U, 0U, 2U};
    return (deck);
}

static int32_t check_format(const card_game_format &owner, uint32_t id,
    const card_game_format_hash &expected)
{
    static card_game_format_config config;
    card_game_format_hash actual{};
    uint32_t limit = 0U;

    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_config(&config));
    FT_ASSERT_EQ(id, config.format_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_hash(&actual));
    FT_ASSERT_EQ(0, ft_memcmp(expected.bytes, actual.bytes, sizeof(actual.bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_card_legal(10U, &limit));
    FT_ASSERT_EQ(6U, limit);
    return (1);
}

FT_TEST(test_card_game_format_duplicate_initialize)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    const auto *storage = owner._config;
    card_game_format_hash hash{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_hash(&hash));
    static card_game_format_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_config(&config));
    config.format_id = 8U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(config);
        return ;
    }));
    FT_ASSERT(owner._config == storage);
    FT_ASSERT_EQ(1, check_format(owner, 7U, hash));
    return (1);
}

FT_TEST(test_card_game_format_destroy_twice)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._config == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_format_destroy_fresh)
{
    card_game_format owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._config == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_format_reinitialize_after_destroy)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, setup_format(owner, 9U));
    static card_game_format_config output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_config(&output));
    FT_ASSERT_EQ(9U, output.format_id);
    return (1);
}

FT_TEST(test_card_game_format_move_self)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    const auto *storage = owner._config;
    card_game_format_hash hash{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_hash(&hash));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(owner._config == storage);
    FT_ASSERT_EQ(1, check_format(owner, 7U, hash));
    return (1);
}

FT_TEST(test_card_game_format_move_fresh_source)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    const auto *storage = owner._config;
    card_game_format_hash hash{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_hash(&hash));
    card_game_format source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT(owner._config == storage);
    FT_ASSERT_EQ(1, check_format(owner, 7U, hash));
    return (1);
}

FT_TEST(test_card_game_format_move_live_into_fresh)
{
    card_game_format owner;
    card_game_format source;
    FT_ASSERT_EQ(1, setup_format(source, 9U));
    const auto *storage = source._config;
    card_game_format_hash hash{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_hash(&hash));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._config == ft_nullptr);
    FT_ASSERT(owner._config == storage);
    FT_ASSERT_EQ(1, check_format(owner, 9U, hash));
    return (1);
}

FT_TEST(test_card_game_format_move_live_into_live)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_format source;
    FT_ASSERT_EQ(1, setup_format(source, 9U));
    const auto *storage = source._config;
    card_game_format_hash hash{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_hash(&hash));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._config == ft_nullptr);
    FT_ASSERT(owner._config == storage);
    FT_ASSERT_EQ(1, check_format(owner, 9U, hash));
    return (1);
}

FT_TEST(test_card_game_format_move_live_into_destroyed)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_format source;
    FT_ASSERT_EQ(1, setup_format(source, 9U));
    const auto *storage = source._config;
    card_game_format_hash hash{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_hash(&hash));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._config == ft_nullptr);
    FT_ASSERT(owner._config == storage);
    FT_ASSERT_EQ(1, check_format(owner, 9U, hash));
    return (1);
}

FT_TEST(test_card_game_format_move_destroyed_into_fresh)
{
    card_game_format owner;
    card_game_format source;
    FT_ASSERT_EQ(1, setup_format(source, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._config == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._config == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_format_move_destroyed_into_live)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_format source;
    FT_ASSERT_EQ(1, setup_format(source, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._config == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._config == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_format_move_destroyed_into_destroyed)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_format source;
    FT_ASSERT_EQ(1, setup_format(source, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._config == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._config == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_format_get_config_null)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_config(ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_format_get_config_fresh)
{
    card_game_format owner;
    static card_game_format_config output{};

    output.format_id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_config(&output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output.format_id);
    return (1);
}

FT_TEST(test_card_game_format_get_config_destroyed)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    static card_game_format_config output{};

    output.format_id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_config(&output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output.format_id);
    return (1);
}

FT_TEST(test_card_game_format_get_hash_null)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_hash(ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_format_get_hash_fresh)
{
    card_game_format owner;
    card_game_format_hash output{};

    output.bytes[0] = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_hash(&output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output.bytes[0]);
    return (1);
}

FT_TEST(test_card_game_format_get_hash_destroyed)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_format_hash output{};

    output.bytes[0] = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_hash(&output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output.bytes[0]);
    return (1);
}

FT_TEST(test_card_game_format_is_card_legal_null)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.is_card_legal(10U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_format_is_card_legal_fresh)
{
    card_game_format owner;
    uint32_t output{};

    output = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_card_legal(10U, &output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output);
    return (1);
}

FT_TEST(test_card_game_format_is_card_legal_destroyed)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t output{};

    output = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_card_legal(10U, &output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output);
    return (1);
}

FT_TEST(test_card_game_format_get_exception_null)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_exception(10U, 5U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_format_get_exception_fresh)
{
    card_game_format owner;
    card_game_format_exception output{};

    output.exception_id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_exception(10U, 5U, &output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output.exception_id);
    return (1);
}

FT_TEST(test_card_game_format_get_exception_destroyed)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_format_exception output{};

    output.exception_id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_exception(10U, 5U, &output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output.exception_id);
    return (1);
}

FT_TEST(test_card_game_format_validate_deck_null)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.validate_deck(format_deck(), ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_format_validate_deck_fresh)
{
    card_game_format owner;
    card_game_format_diagnostic output{};

    output.card_id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.validate_deck(format_deck(), &output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output.card_id);
    return (1);
}

FT_TEST(test_card_game_format_validate_deck_destroyed)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_format_diagnostic output{};

    output.card_id = 73U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.validate_deck(format_deck(), &output);
        return ;
    }));
    FT_ASSERT_EQ(73U, output.card_id);
    return (1);
}

FT_TEST(test_card_game_format_validate_wrong_profile)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_deck deck = format_deck();
    card_game_format_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.validate_deck(deck, &diagnostic));
    ++deck.profile_id;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, owner.validate_deck(deck, &diagnostic));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, diagnostic.error_code);
    return (1);
}

FT_TEST(test_card_game_format_validate_wrong_corpus)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_deck deck = format_deck();
    card_game_format_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.validate_deck(deck, &diagnostic));
    ++deck.corpus_version;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, owner.validate_deck(deck, &diagnostic));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, diagnostic.error_code);
    return (1);
}

FT_TEST(test_card_game_format_validate_duplicate_zone)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_deck deck = format_deck();
    card_game_format_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.validate_deck(deck, &diagnostic));
    deck.zone_count = 2U;
    deck.zones[1] = deck.zones[0];
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.validate_deck(deck, &diagnostic));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, diagnostic.error_code);
    FT_ASSERT_EQ(CARD_GAME_DECK_ZONE_MAIN, diagnostic.zone_id);
    return (1);
}

FT_TEST(test_card_game_format_validate_duplicate_card)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_deck deck = format_deck();
    card_game_format_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.validate_deck(deck, &diagnostic));
    deck.zones[0].entry_count = 2U;
    deck.zones[0].entries[1] = deck.zones[0].entries[0];
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.validate_deck(deck, &diagnostic));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, diagnostic.error_code);
    FT_ASSERT_EQ(CARD_GAME_DECK_ZONE_MAIN, diagnostic.zone_id);
    FT_ASSERT_EQ(10U, diagnostic.card_id);
    return (1);
}

FT_TEST(test_card_game_format_validate_banned_card)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_deck deck = format_deck();
    card_game_format_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.validate_deck(deck, &diagnostic));
    deck.zones[0].entries[0].definition_id = 20U;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, owner.validate_deck(deck, &diagnostic));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, diagnostic.error_code);
    FT_ASSERT_EQ(CARD_GAME_DECK_ZONE_MAIN, diagnostic.zone_id);
    FT_ASSERT_EQ(20U, diagnostic.card_id);
    return (1);
}

FT_TEST(test_card_game_format_validate_main_below_minimum)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_deck deck = format_deck();
    card_game_format_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.validate_deck(deck, &diagnostic));
    deck.zones[0].entries[0].quantity = 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.validate_deck(deck, &diagnostic));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, diagnostic.error_code);
    FT_ASSERT_EQ(CARD_GAME_DECK_ZONE_MAIN, diagnostic.zone_id);
    FT_ASSERT_EQ(1U, diagnostic.observed_count);
    return (1);
}

FT_TEST(test_card_game_format_validate_main_above_maximum)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_deck deck = format_deck();
    card_game_format_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.validate_deck(deck, &diagnostic));
    deck.zones[0].entries[0].quantity = 5U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.validate_deck(deck, &diagnostic));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, diagnostic.error_code);
    FT_ASSERT_EQ(CARD_GAME_DECK_ZONE_MAIN, diagnostic.zone_id);
    FT_ASSERT_EQ(5U, diagnostic.observed_count);
    return (1);
}

FT_TEST(test_card_game_format_validate_extra_above_maximum)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_deck deck = format_deck();
    card_game_format_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.validate_deck(deck, &diagnostic));
    deck.zone_count = 2U;
    deck.zones[1] = deck.zones[0];
    deck.zones[1].zone_id = CARD_GAME_DECK_ZONE_EXTRA;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.validate_deck(deck, &diagnostic));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, diagnostic.error_code);
    FT_ASSERT_EQ(CARD_GAME_DECK_ZONE_EXTRA, diagnostic.zone_id);
    FT_ASSERT_EQ(2U, diagnostic.observed_count);
    return (1);
}

FT_TEST(test_card_game_format_validate_side_above_maximum)
{
    card_game_format owner;

    FT_ASSERT_EQ(1, setup_format(owner, 7U));
    card_game_deck deck = format_deck();
    card_game_format_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.validate_deck(deck, &diagnostic));
    deck.zone_count = 2U;
    deck.zones[1] = deck.zones[0];
    deck.zones[1].zone_id = CARD_GAME_DECK_ZONE_SIDE;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.validate_deck(deck, &diagnostic));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, diagnostic.error_code);
    FT_ASSERT_EQ(CARD_GAME_DECK_ZONE_SIDE, diagnostic.zone_id);
    FT_ASSERT_EQ(2U, diagnostic.observed_count);
    return (1);
}

#endif
