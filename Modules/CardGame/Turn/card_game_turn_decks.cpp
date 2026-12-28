#include "card_game_turn_internal.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../Card/rng.hpp"

int32_t card_game_engine::deck_push_top_instance(uint32_t player_id,
    uint32_t instance_id, uint32_t card_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_push_top_instance");
    return (this->deck_insert_instance_at(player_id, 0U, instance_id, card_id));
}

int32_t card_game_engine::deck_push_bottom_instance(uint32_t player_id,
    uint32_t instance_id, uint32_t card_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_push_bottom_instance");
    if (player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    return (this->deck_insert_instance_at(player_id, this->_decks[player_id].size(),
        instance_id, card_id));
}

int32_t card_game_engine::deck_insert_instance_at(uint32_t player_id,
    uint32_t index, uint32_t instance_id, uint32_t card_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_insert_instance_at");
    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || instance_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->is_card_registered(card_id) == FT_FALSE)
        return (FT_ERR_NOT_FOUND);
    if (this->deck_instance_exists(instance_id) != FT_FALSE)
        return (FT_ERR_ALREADY_EXISTS);
    return (this->deck_insert_unique_instance(player_id, index, {instance_id, card_id}));
}

int32_t card_game_engine::deck_insert_unique_instance(uint32_t player_id,
    uint32_t index, const card_game_zone_entry &entry) noexcept
{
    int32_t insert_error = this->validate_owned_card_copy_limit(player_id, entry.card_id);
    if (insert_error != FT_ERR_SUCCESS)
        return (insert_error);
    insert_error = this->_decks[player_id].insert_entry_at(index, entry);
    if (insert_error != FT_ERR_SUCCESS)
        return (insert_error);
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::deck_push_top(uint32_t player_id,
    uint32_t card_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_push_top");
    return (this->deck_insert_at(player_id, 0U, card_id));
}

int32_t card_game_engine::deck_push_bottom(uint32_t player_id,
    uint32_t card_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_push_bottom");
    if (player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    return (this->deck_insert_at(player_id, this->_decks[player_id].size(), card_id));
}

int32_t card_game_engine::deck_insert_at(uint32_t player_id, uint32_t index,
    uint32_t card_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_insert_at");
    uint32_t instance_id;
    uint32_t previous_instance_id;
    int32_t result;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    previous_instance_id = this->_next_deck_instance_id;
    result = this->allocate_deck_instance_id(&instance_id);
    if (result == FT_ERR_SUCCESS)
        result = this->deck_insert_unique_instance(player_id, index, {instance_id, card_id});
    if (result != FT_ERR_SUCCESS)
        this->_next_deck_instance_id = previous_instance_id;
    return (result);
}

int32_t card_game_engine::deck_peek_top(uint32_t player_id,
    uint32_t *card_id) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_peek_top");
    card_game_deck_card card;
    int32_t inspect_error;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || card_id == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    inspect_error = this->deck_inspect(player_id, 0U, &card);
    if (inspect_error != FT_ERR_SUCCESS)
        return (inspect_error);
    *card_id = card.card_id;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::deck_peek_bottom(uint32_t player_id,
    uint32_t *card_id) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_peek_bottom");
    card_game_deck_card card;
    uint32_t count;
    int32_t inspect_error;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || card_id == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    count = this->_decks[player_id].size();
    if (count == 0U)
        return (FT_ERR_EMPTY);
    inspect_error = this->deck_inspect(player_id, count - 1U, &card);
    if (inspect_error != FT_ERR_SUCCESS)
        return (inspect_error);
    *card_id = card.card_id;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::deck_draw_top(uint32_t player_id,
    uint32_t *card_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_draw_top");
    card_game_zone_entry entry;
    int32_t draw_error;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || card_id == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    draw_error = this->_decks[player_id].pop_top_entry(&entry);
    if (draw_error != FT_ERR_SUCCESS)
        return (draw_error);
    if (card_id != ft_nullptr)
        *card_id = entry.card_id;
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::deck_draw_bottom(uint32_t player_id,
    uint32_t *card_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_draw_bottom");
    card_game_zone_entry entry;
    int32_t draw_error;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || card_id == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    draw_error = this->_decks[player_id].pop_bottom_entry(&entry);
    if (draw_error != FT_ERR_SUCCESS)
        return (draw_error);
    if (card_id != ft_nullptr)
        *card_id = entry.card_id;
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::deck_draw_top(uint32_t player_id,
    card_game_deck_card *card) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_draw_top");
    card_game_zone_entry entry;
    int32_t draw_error;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || card == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    draw_error = this->_decks[player_id].pop_top_entry(&entry);
    if (draw_error != FT_ERR_SUCCESS)
        return (draw_error);
    card->instance_id = entry.instance_id;
    card->card_id = entry.card_id;
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::deck_remove(uint32_t player_id,
    uint32_t card_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_remove");
    uint32_t index;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    card_game_ordered_zone &deck = this->_decks[player_id];
    const int32_t result = deck.find_card_definition(card_id, &index);
    if (result != FT_ERR_SUCCESS)
        return (result);
    deck.erase_at(index);
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::deck_inspect(uint32_t player_id, uint32_t index,
    card_game_deck_card *card) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_inspect");
    card_game_zone_entry entry;
    int32_t get_error;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || card == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    get_error = this->_decks[player_id].get_entry(index, &entry);
    if (get_error != FT_ERR_SUCCESS)
        return (get_error);
    card->instance_id = entry.instance_id;
    card->card_id = entry.card_id;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::deck_get_instance(uint32_t player_id,
    uint32_t instance_id, card_game_deck_card *card) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_get_instance");
    uint32_t index;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || card == ft_nullptr || instance_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    const int32_t result = this->_decks[player_id].find_card(instance_id, &index);
    if (result != FT_ERR_SUCCESS)
        return (result);
    return (this->deck_inspect(player_id, index, card));
}

int32_t card_game_engine::deck_draw_instance(uint32_t player_id,
    uint32_t instance_id, card_game_deck_card *card) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::deck_draw_instance");
    card_game_zone_entry entry;
    int32_t remove_error;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || card == ft_nullptr || instance_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    remove_error = this->_decks[player_id].remove_entry(instance_id, &entry);
    if (remove_error != FT_ERR_SUCCESS)
        return (remove_error);
    card->instance_id = entry.instance_id;
    card->card_id = entry.card_id;
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::shuffle_deck(uint32_t player_id,
    uint64_t *random_state) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::shuffle_deck");
    int32_t shuffle_error;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    shuffle_error = this->_decks[player_id].shuffle(random_state);
    if (shuffle_error != FT_ERR_SUCCESS)
        return (shuffle_error);
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::shuffle_deck(uint32_t player_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::shuffle_deck");
    uint64_t original_random_state;
    int32_t result;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    original_random_state = this->_random_state;
    result = this->_decks[player_id].shuffle(&this->_random_state);
    if (result != FT_ERR_SUCCESS)
    {
        this->_random_state = original_random_state;
        return (result);
    }
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::set_random_seed(uint64_t seed) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::set_random_seed");
    if (seed == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->_random_state = seed;
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::get_random_state(uint64_t *state) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::get_random_state");
    if (state == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    *state = this->_random_state;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::random_bounded(uint32_t bound,
    uint32_t *value_out) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::random_bounded");
    uint64_t candidate_state;
    uint64_t random_value;
    uint64_t limit;

    if (bound == 0U || value_out == ft_nullptr
        || this->_random_state == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_state_sequence == UINT64_MAX)
        return (FT_ERR_FULL);
    candidate_state = this->_random_state;
    /* xorshift* emits every nonzero uint64_t once per period. Reject the
     * incomplete tail of that 1..UINT64_MAX domain before reducing. */
    limit = (UINT64_MAX / bound) * bound;
    do
    {
        random_value = card_game_random_next(&candidate_state);
    }
    while (random_value == 0U || random_value > limit);
    this->_random_state = candidate_state;
    *value_out = static_cast<uint32_t>((random_value - 1U) % bound);
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}
