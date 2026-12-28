#include "card_game_turn_internal.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include <algorithm>

static uint32_t card_game_card_bucket(uint32_t card_id,
    const card_game_card_definition *cards, const uint32_t *buckets,
    uint32_t bucket_mask) noexcept
{
    uint32_t hash = card_id;

    hash ^= hash >> 16U;
    hash *= 0x7FEB352DU;
    hash ^= hash >> 15U;
    hash *= 0x846CA68BU;
    hash ^= hash >> 16U;
    uint32_t bucket = hash & bucket_mask;
    while (buckets[bucket] != 0U && cards[buckets[bucket] - 1U].card_id != card_id)
        bucket = (bucket + 1U) & bucket_mask;
    return (bucket);
}

uint32_t card_game_engine::find_card_index(uint32_t card_id) const noexcept
{
    if (this->_card_count == 0U || this->_card_capacity == 0U)
        return (UINT32_MAX);
    const uint32_t *buckets = this->_card_type_ids + this->_card_capacity;
    uint32_t bucket = card_game_card_bucket(card_id, this->_cards, buckets,
        this->_card_capacity * 2U - 1U);
    if (buckets[bucket] == 0U)
        return (UINT32_MAX);
    return (buckets[bucket] - 1U);
}

int32_t card_game_engine::find_card(uint32_t card_id,
    card_game_card_definition **definition) noexcept
{
    if (definition == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const uint32_t index = this->find_card_index(card_id);
    if (index == UINT32_MAX)
        return (FT_ERR_NOT_FOUND);
    *definition = &this->_cards[index];
    return (FT_ERR_SUCCESS);
}

ft_bool card_game_engine::is_card_registered(uint32_t card_id) const noexcept
{
    return (this->find_card_index(card_id) != UINT32_MAX);
}

int32_t card_game_engine::find_card_type_id(uint32_t card_id,
    uint32_t *type_id) const noexcept
{
    if (type_id == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const uint32_t index = this->find_card_index(card_id);
    if (index == UINT32_MAX)
        return (FT_ERR_NOT_FOUND);
    *type_id = this->_card_type_ids[index];
    return (FT_ERR_SUCCESS);
}

uint32_t card_game_engine::get_board_capacity() const noexcept
{
    uint32_t index;
    uint32_t capacity;

    capacity = this->_rules.max_board_spaces;
    index = 0U;
    while (index < this->_zone_count)
    {
        if (this->_zones[index].zone_id == CARD_GAME_BOARD_ZONE_ID
            && this->_zones[index].capacity < capacity)
            capacity = this->_zones[index].capacity;
        index += 1U;
    }
    return (capacity);
}

int32_t card_game_engine::register_card_internal(
    const card_game_card_definition &definition, uint32_t type_id) noexcept
{
    if (this->_initialised_state != 2U || definition.card_id == 0U
        || type_id >= FT_CARD_GAME_MAX_CARD_TYPES
        || (definition.effect_id != CARD_GAME_NO_EFFECT
            && definition.effect_id >= this->_effect_count))
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t *buckets = this->_card_type_ids + this->_card_capacity;
    uint32_t bucket = card_game_card_bucket(definition.card_id, this->_cards,
        buckets, this->_card_capacity * 2U - 1U);
    if (buckets[bucket] != 0U)
        return (FT_ERR_ALREADY_EXISTS);
    if (this->_card_count >= FT_CARD_GAME_MAX_CARD_DEFINITIONS)
        return (FT_ERR_FULL);
    if (this->_card_count == this->_card_capacity)
    {
        int32_t grow_error = this->resize_card_definitions(this->_card_capacity * 2U);

        if (grow_error != FT_ERR_SUCCESS)
            return (grow_error);
        buckets = this->_card_type_ids + this->_card_capacity;
        bucket = card_game_card_bucket(definition.card_id, this->_cards,
            buckets, this->_card_capacity * 2U - 1U);
    }
    this->_cards[this->_card_count] = definition;
    this->_card_type_ids[this->_card_count] = type_id;
    this->_card_count += 1U;
    buckets[bucket] = this->_card_count;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::resize_card_definitions(uint32_t capacity) noexcept
{
    static_assert(FT_CARD_GAME_CARD_DEFINITION_INITIAL_CAPACITY != 0U
        && (FT_CARD_GAME_CARD_DEFINITION_INITIAL_CAPACITY
            & (FT_CARD_GAME_CARD_DEFINITION_INITIAL_CAPACITY - 1U)) == 0U);
    static_assert(FT_CARD_GAME_MAX_CARD_DEFINITIONS >= FT_CARD_GAME_CARD_DEFINITION_INITIAL_CAPACITY
        && (FT_CARD_GAME_MAX_CARD_DEFINITIONS
            & (FT_CARD_GAME_MAX_CARD_DEFINITIONS - 1U)) == 0U);
    card_game_card_definition *cards;
    uint32_t *card_type_ids;

    cards = static_cast<card_game_card_definition *>(cma_malloc(
        static_cast<ft_size_t>(capacity) * sizeof(card_game_card_definition)));
    if (cards == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    card_type_ids = static_cast<uint32_t *>(cma_malloc(
        static_cast<ft_size_t>(capacity) * 3U * sizeof(uint32_t)));
    if (card_type_ids == ft_nullptr)
    {
        cma_free(cards);
        return (FT_ERR_NO_MEMORY);
    }
    if (this->_card_count != 0U)
    {
        ft_memcpy(cards, this->_cards,
            static_cast<ft_size_t>(this->_card_count)
                * sizeof(card_game_card_definition));
        ft_memcpy(card_type_ids, this->_card_type_ids,
            static_cast<ft_size_t>(this->_card_count) * sizeof(uint32_t));
    }
    uint32_t *buckets = card_type_ids + capacity;
    const uint32_t bucket_mask = capacity * 2U - 1U;
    ft_bzero(buckets, static_cast<ft_size_t>(capacity) * 2U * sizeof(*buckets));
    uint32_t index = 0U;
    while (index < this->_card_count)
    {
        const uint32_t bucket = card_game_card_bucket(cards[index].card_id,
            cards, buckets, bucket_mask);
        buckets[bucket] = index + 1U;
        index += 1U;
    }
    if (this->_cards != ft_nullptr)
        cma_free(this->_cards);
    if (this->_card_type_ids != ft_nullptr)
        cma_free(this->_card_type_ids);
    this->_cards = cards;
    this->_card_type_ids = card_type_ids;
    this->_card_capacity = capacity;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::register_card(
    const card_game_card_definition &definition) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_card");
    return (this->register_card_internal(definition,
        static_cast<uint32_t>(definition.type)));
}

int32_t card_game_engine::register_card_with_type(
    const card_game_card_definition &definition, uint32_t type_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_card_with_type");
    card_game_card_type_definition loaded_type;

    if (type_id < 4U || type_id >= FT_CARD_GAME_MAX_CARD_TYPES)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->get_card_type(type_id, &loaded_type) != FT_ERR_SUCCESS)
        return (FT_ERR_NOT_FOUND);
    return (this->register_card_internal(definition, type_id));
}

int32_t card_game_engine::register_card_type(
    const card_game_card_type_definition &type) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_card_type");
    uint32_t index;

    if (type.type_id < 4U
        || type.type_id >= FT_CARD_GAME_MAX_CARD_TYPES
        || type.allowed_zone_mask == 0U
        || type.max_copies_per_player == 0U
        || this->_card_type_count >= FT_CARD_GAME_MAX_CARD_TYPES)
        return (FT_ERR_INVALID_ARGUMENT);
    index = 0U;
    while (index < this->_card_type_count)
    {
        if (this->_card_types[index].type_id == type.type_id)
            return (FT_ERR_ALREADY_EXISTS);
        index += 1U;
    }
    this->_card_types[this->_card_type_count] = type;
    this->_card_type_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::get_card_type(uint32_t type_id,
    card_game_card_type_definition *type) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::get_card_type");
    uint32_t index;

    if (type == ft_nullptr
        || type_id < 4U || type_id >= FT_CARD_GAME_MAX_CARD_TYPES)
        return (FT_ERR_INVALID_ARGUMENT);
    index = 0U;
    while (index < this->_card_type_count)
    {
        if (this->_card_types[index].type_id == type_id)
        {
            *type = this->_card_types[index];
            return (FT_ERR_SUCCESS);
        }
        index += 1U;
    }
    return (FT_ERR_NOT_FOUND);
}

uint32_t card_game_engine::get_phase_command_mask() const noexcept
{
    if (this->_phase_count == 0U)
        return (UINT32_MAX);
    uint32_t index = 0U;
    while (index < this->_phase_count)
    {
        const card_game_phase_definition &phase = this->_phases[index];
        if (phase.phase_id == this->_current_phase_id)
        {
            if (phase.allowed_command_mask == 0U)
                return (UINT32_MAX);
            return (phase.allowed_command_mask);
        }
        ++index;
    }
    return (0U);
}

ft_bool card_game_engine::is_command_allowed(uint32_t command_mask) const noexcept
{
    return ((this->get_phase_command_mask() & command_mask) != 0U);
}

int32_t card_game_engine::register_effect(card_game_effect_function effect,
    uint32_t *effect_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_effect");
    if (effect == ft_nullptr
        || effect_id == ft_nullptr || this->_effect_count
            >= FT_CARD_GAME_MAX_EFFECTS)
        return (FT_ERR_INVALID_ARGUMENT);
    *effect_id = this->_effect_count;
    this->_effects[this->_effect_count] = effect;
    this->_effect_callbacks[this->_effect_count] = ft_nullptr;
    this->_effect_user_data[this->_effect_count] = ft_nullptr;
    this->_effect_event_types[this->_effect_count] = 0U;
    this->_effect_priorities[this->_effect_count] = 0U;
    this->_effect_usage_limit_ids[this->_effect_count] = 0U;
    this->_effect_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::register_effect_callback(
    card_game_effect_callback callback, void *user_data, uint32_t event_type,
    uint32_t *effect_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_effect_callback");
    return (this->register_effect_callback_with_priority(callback, user_data,
        event_type, 0U, effect_id));
}

int32_t card_game_engine::register_effect_callback_with_priority(
    card_game_effect_callback callback, void *user_data, uint32_t event_type,
    uint32_t priority, uint32_t *effect_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_effect_callback_with_priority");
    return (this->register_effect_callback_with_usage_limit(callback,
        user_data, event_type, priority, 0U, effect_id));
}

int32_t card_game_engine::register_effect_callback_with_usage_limit(
    card_game_effect_callback callback, void *user_data, uint32_t event_type,
    uint32_t priority, uint32_t usage_limit_id, uint32_t *effect_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_effect_callback_with_usage_limit");
    card_game_usage_limit usage_limit;

    if (callback == ft_nullptr
        || effect_id == ft_nullptr || this->_effect_count
            >= FT_CARD_GAME_MAX_EFFECTS)
        return (FT_ERR_INVALID_ARGUMENT);
    if (usage_limit_id != 0U
        && this->_usage_limits.get(usage_limit_id, &usage_limit)
            != FT_ERR_SUCCESS)
        return (FT_ERR_NOT_FOUND);
    *effect_id = this->_effect_count;
    this->_effects[this->_effect_count] = ft_nullptr;
    this->_effect_callbacks[this->_effect_count] = callback;
    this->_effect_user_data[this->_effect_count] = user_data;
    this->_effect_event_types[this->_effect_count] = event_type;
    this->_effect_priorities[this->_effect_count] = priority;
    this->_effect_usage_limit_ids[this->_effect_count] = usage_limit_id;
    static_assert(FT_CARD_GAME_MAX_EFFECTS <= UINT16_MAX + 1U);
    const uint16_t new_effect = static_cast<uint16_t>(this->_effect_count);
    uint16_t *end = this->_event_effect_order + this->_event_effect_count;
    uint16_t *position = std::upper_bound(this->_event_effect_order, end,
        new_effect, [this](uint16_t first, uint16_t second)
        {
            if (this->_effect_event_types[first] != this->_effect_event_types[second])
                return (this->_effect_event_types[first] < this->_effect_event_types[second]);
            return (this->_effect_priorities[first] < this->_effect_priorities[second]);
        });
    ft_memmove(position + 1U, position,
        static_cast<ft_size_t>(end - position) * sizeof(*position));
    *position = new_effect;
    this->_event_effect_count += 1U;
    this->_event_effect_revision += 1U;
    this->_effect_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::unregister_effect_callback(uint32_t effect_id,
    card_game_effect_callback expected_callback,
    void *expected_user_data) noexcept
{
    if (this->_initialised_state != 2U)
        return (FT_ERR_SUCCESS);
    if (expected_callback == ft_nullptr || effect_id >= this->_effect_count)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_effect_callbacks[effect_id] == ft_nullptr
        && this->_effects[effect_id] != ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    if (this->_effect_callbacks[effect_id] == ft_nullptr)
        return (FT_ERR_SUCCESS);
    if (this->_effect_callbacks[effect_id] != expected_callback
        || this->_effect_user_data[effect_id] != expected_user_data)
        return (FT_ERR_PERMISSION_DENIED);
    uint16_t *end = this->_event_effect_order + this->_event_effect_count;
    uint16_t *position = std::find(this->_event_effect_order, end,
        static_cast<uint16_t>(effect_id));
    if (position == end)
        return (FT_ERR_INVALID_STATE);
    ft_memmove(position, position + 1U,
        static_cast<ft_size_t>(end - position - 1U) * sizeof(*position));
    this->_event_effect_count -= 1U;
    this->_event_effect_revision += 1U;
    this->_effect_callbacks[effect_id] = ft_nullptr;
    this->_effect_user_data[effect_id] = ft_nullptr;
    this->_effect_event_types[effect_id] = 0U;
    this->_effect_priorities[effect_id] = 0U;
    this->_effect_usage_limit_ids[effect_id] = 0U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::register_phase(
    const card_game_phase_definition &phase) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_phase");
    uint32_t index;

    if (phase.phase_id == 0U
        || this->_phase_count >= FT_CARD_GAME_MAX_PHASES)
        return (FT_ERR_INVALID_ARGUMENT);
    index = 0U;
    while (index < this->_phase_count)
    {
        if (this->_phases[index].phase_id == phase.phase_id)
            return (FT_ERR_ALREADY_EXISTS);
        index += 1U;
    }
    this->_phases[this->_phase_count] = phase;
    this->_phase_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::register_zone(
    const card_game_zone_definition &zone) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_zone");
    uint32_t index;
    card_game_zone_store_definition store_definition;
    int32_t result;

    if (zone.zone_id == 0U
        || zone.capacity == 0U || zone.capacity > FT_CARD_GAME_MAX_CARDS
        || zone.allowed_card_type_mask == 0U
        || this->_zone_count >= FT_CARD_GAME_MAX_ZONES)
        return (FT_ERR_INVALID_ARGUMENT);
    index = 0U;
    while (index < this->_zone_count)
    {
        if (this->_zones[index].zone_id == zone.zone_id)
            return (FT_ERR_ALREADY_EXISTS);
        index += 1U;
    }
    store_definition.zone_id = zone.zone_id;
    store_definition.capacity = zone.capacity;
    store_definition.allowed_card_type_mask = zone.allowed_card_type_mask;
    store_definition.owner_scoped = zone.owner_scoped;
    result = this->_zone_store.register_zone(store_definition);
    if (result != FT_ERR_SUCCESS)
        return (result);
    this->_zones[this->_zone_count] = zone;
    this->_zone_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::get_zone(uint32_t zone_id,
    card_game_zone_definition *zone) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::get_zone");
    uint32_t index;

    if (zone == ft_nullptr
        || zone_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    index = 0U;
    while (index < this->_zone_count)
    {
        if (this->_zones[index].zone_id == zone_id)
        {
            *zone = this->_zones[index];
            return (FT_ERR_SUCCESS);
        }
        index += 1U;
    }
    return (FT_ERR_NOT_FOUND);
}

int32_t card_game_engine::register_start_override(
    const card_game_start_override &override_rule) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_start_override");
    if (this->_player_count != 0U
        || override_rule.source_id == 0U
        || override_rule.field > CARD_GAME_START_FIRST_PLAYER
        || override_rule.operation > CARD_GAME_START_OVERRIDE_ADD
        || this->_start_override_count >= FT_CARD_GAME_MAX_START_OVERRIDES)
        return (FT_ERR_INVALID_ARGUMENT);
    if (override_rule.field == CARD_GAME_START_FIRST_PLAYER
        && (override_rule.player_id != CARD_GAME_START_ALL_PLAYERS
            || override_rule.operation != CARD_GAME_START_OVERRIDE_SET))
        return (FT_ERR_INVALID_ARGUMENT);
    if (override_rule.operation == CARD_GAME_START_OVERRIDE_ADD
        && override_rule.field >= CARD_GAME_START_OPENING_HAND)
        return (FT_ERR_INVALID_ARGUMENT);
    if (override_rule.field == CARD_GAME_START_FIRST_PLAYER
        && override_rule.value >= FT_CARD_GAME_MAX_PLAYERS)
        return (FT_ERR_INVALID_ARGUMENT);
    this->_start_overrides[this->_start_override_count] = override_rule;
    this->_start_override_count += 1U;
    return (FT_ERR_SUCCESS);
}

