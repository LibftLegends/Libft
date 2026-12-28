#include "card_game_turn_internal.hpp"
#include "../../Core/Errno/errno_internal.hpp"

int32_t card_game_engine::zone_push_top(uint32_t player_id,
    uint32_t zone_id, uint32_t card_id, uint32_t *instance_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_push_top");
    card_game_zone_entry entry;
    uint32_t type_id;
    uint32_t previous_instance_id;
    int32_t result;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || instance_id == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->find_card_type_id(card_id, &type_id) != FT_ERR_SUCCESS)
        return (FT_ERR_NOT_FOUND);
    result = this->validate_zone_card_copy_limit(player_id, zone_id,
        card_id);
    if (result != FT_ERR_SUCCESS)
        return (result);
    previous_instance_id = this->_next_deck_instance_id;
    result = this->allocate_deck_instance_id(instance_id);
    if (result != FT_ERR_SUCCESS)
        return (result);
    entry.instance_id = *instance_id;
    entry.card_id = card_id;
    result = this->_zone_store.insert_top(player_id, zone_id, entry, type_id);
    if (result != FT_ERR_SUCCESS)
    {
        this->_next_deck_instance_id = previous_instance_id;
        return (result);
    }
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::zone_push_bottom(uint32_t player_id,
    uint32_t zone_id, uint32_t card_id, uint32_t *instance_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_push_bottom");
    card_game_zone_entry entry;
    uint32_t type_id;
    uint32_t previous_instance_id;
    int32_t result;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || instance_id == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->find_card_type_id(card_id, &type_id) != FT_ERR_SUCCESS)
        return (FT_ERR_NOT_FOUND);
    result = this->validate_zone_card_copy_limit(player_id, zone_id,
        card_id);
    if (result != FT_ERR_SUCCESS)
        return (result);
    previous_instance_id = this->_next_deck_instance_id;
    result = this->allocate_deck_instance_id(instance_id);
    if (result != FT_ERR_SUCCESS)
        return (result);
    entry.instance_id = *instance_id;
    entry.card_id = card_id;
    result = this->_zone_store.insert_bottom(player_id, zone_id, entry,
        type_id);
    if (result != FT_ERR_SUCCESS)
    {
        this->_next_deck_instance_id = previous_instance_id;
        return (result);
    }
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::zone_insert_at(uint32_t player_id,
    uint32_t zone_id, uint32_t index, uint32_t card_id,
    uint32_t *instance_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_insert_at");
    card_game_zone_entry entry;
    uint32_t type_id;
    uint32_t previous_instance_id;
    int32_t result;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || instance_id == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->find_card_type_id(card_id, &type_id) != FT_ERR_SUCCESS)
        return (FT_ERR_NOT_FOUND);
    result = this->validate_zone_card_copy_limit(player_id, zone_id,
        card_id);
    if (result != FT_ERR_SUCCESS)
        return (result);
    previous_instance_id = this->_next_deck_instance_id;
    result = this->allocate_deck_instance_id(instance_id);
    if (result != FT_ERR_SUCCESS)
        return (result);
    entry.instance_id = *instance_id;
    entry.card_id = card_id;
    result = this->_zone_store.insert_at(player_id, zone_id, index, entry,
        type_id);
    if (result != FT_ERR_SUCCESS)
    {
        this->_next_deck_instance_id = previous_instance_id;
        return (result);
    }
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::zone_inspect(uint32_t player_id, uint32_t zone_id,
    uint32_t index, card_game_deck_card *card) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_inspect");
    card_game_zone_entry entry;
    int32_t result;

    if (card == ft_nullptr
        || player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->_zone_store.inspect(player_id, zone_id, index, &entry);
    if (result != FT_ERR_SUCCESS)
        return (result);
    card->instance_id = entry.instance_id;
    card->card_id = entry.card_id;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::zone_pop_top(uint32_t player_id, uint32_t zone_id,
    card_game_deck_card *card) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_pop_top");
    card_game_zone_entry entry;
    int32_t result;

    if (card == ft_nullptr
        || player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->_zone_store.pop_top(player_id, zone_id, &entry);
    if (result != FT_ERR_SUCCESS)
        return (result);
    card->instance_id = entry.instance_id;
    card->card_id = entry.card_id;
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::zone_pop_bottom(uint32_t player_id,
    uint32_t zone_id, card_game_deck_card *card) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_pop_bottom");
    card_game_zone_entry entry;
    int32_t result;

    if (card == ft_nullptr
        || player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->_zone_store.pop_bottom(player_id, zone_id, &entry);
    if (result != FT_ERR_SUCCESS)
        return (result);
    card->instance_id = entry.instance_id;
    card->card_id = entry.card_id;
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::zone_remove_instance(uint32_t player_id,
    uint32_t zone_id, uint32_t instance_id, card_game_deck_card *card) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_remove_instance");
    card_game_zone_entry entry;
    int32_t result;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || instance_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->_zone_store.remove(player_id, zone_id, instance_id,
        &entry);
    if (result != FT_ERR_SUCCESS)
        return (result);
    if (card != ft_nullptr)
    {
        card->instance_id = entry.instance_id;
        card->card_id = entry.card_id;
    }
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::zone_move_instance(uint32_t player_id,
    uint32_t source_zone_id, uint32_t destination_zone_id,
    uint32_t instance_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_move_instance");
    card_game_zone_entry card;
    uint32_t type_id;
    ft_bool source_owned = FT_FALSE;
    ft_bool destination_owned = FT_FALSE;
    uint32_t zone_index;
    int32_t result;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS
        || instance_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->_zone_store.inspect_instance(player_id, source_zone_id,
        instance_id, &card);
    if (result != FT_ERR_SUCCESS)
        return (result);
    if (this->find_card_type_id(card.card_id, &type_id) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_STATE);
    zone_index = 0U;
    while (zone_index < this->_zone_count)
    {
        if (this->_zones[zone_index].zone_id == source_zone_id)
            source_owned = this->_zones[zone_index].owner_scoped;
        if (this->_zones[zone_index].zone_id == destination_zone_id)
            destination_owned = this->_zones[zone_index].owner_scoped;
        ++zone_index;
    }
    if (destination_owned == FT_TRUE && source_owned != FT_TRUE)
    {
        result = this->validate_owned_card_copy_limit(player_id,
            card.card_id);
        if (result != FT_ERR_SUCCESS)
            return (result);
    }
    result = this->_zone_store.move_instance(player_id, source_zone_id,
        destination_zone_id, instance_id, type_id);
    if (result != FT_ERR_SUCCESS)
        return (result);
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::zone_shuffle(uint32_t player_id, uint32_t zone_id,
    uint64_t *random_state) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_shuffle");
    int32_t result;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->_zone_store.shuffle(player_id, zone_id, random_state);
    if (result != FT_ERR_SUCCESS)
        return (result);
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::zone_shuffle(uint32_t player_id,
    uint32_t zone_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::zone_shuffle");
    uint64_t original_random_state;
    int32_t result;

    if (player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    original_random_state = this->_random_state;
    result = this->_zone_store.shuffle(player_id, zone_id,
        &this->_random_state);
    if (result != FT_ERR_SUCCESS)
    {
        this->_random_state = original_random_state;
        return (result);
    }
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::get_zone_count(uint32_t player_id,
    uint32_t zone_id, uint32_t *count) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::get_zone_count");
    if (count == ft_nullptr
        || player_id >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    *count = this->_zone_store.size(player_id, zone_id);
    return (FT_ERR_SUCCESS);
}
