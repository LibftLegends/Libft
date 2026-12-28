#include "card_game_turn_internal.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include <algorithm>

int32_t card_game_engine::find_host_intent_definition(uint32_t type_id,
    uint32_t version,
    const card_game_host_intent_definition **definition) const noexcept
{
    uint32_t index;

    if (definition == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    index = 0U;
    while (index < this->_host_intent_type_count)
    {
        if (this->_host_intent_types[index].type_id == type_id
            && this->_host_intent_types[index].version == version)
        {
            *definition = &this->_host_intent_types[index];
            return (FT_ERR_SUCCESS);
        }
        index += 1U;
    }
    return (FT_ERR_NOT_FOUND);
}

int32_t card_game_engine::validate_host_intent(
    const card_game_host_intent &intent) const noexcept
{
    const card_game_host_intent_definition *definition;
    uint32_t index;
    int32_t error_code;

    if (intent.type_id == 0U || intent.version == 0U
        || intent.field_count > FT_CARD_GAME_MAX_HOST_INTENT_FIELDS)
        return (FT_ERR_INVALID_ARGUMENT);
    error_code = this->find_host_intent_definition(intent.type_id,
        intent.version, &definition);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    if (intent.field_count != definition->field_count)
        return (FT_ERR_INVALID_ARGUMENT);
    index = 0U;
    while (index < intent.field_count)
    {
        if (intent.fields[index].type != definition->field_types[index])
            return (FT_ERR_INVALID_ARGUMENT);
        if (intent.fields[index].type == CARD_GAME_HOST_INTENT_U32
            && intent.fields[index].value > UINT32_MAX)
            return (FT_ERR_OUT_OF_RANGE);
        if (intent.fields[index].type == CARD_GAME_HOST_INTENT_I32)
        {
            int32_t signed_value;
            uint64_t canonical_value;

            signed_value = static_cast<int32_t>(
                static_cast<uint32_t>(intent.fields[index].value));
            canonical_value = static_cast<uint64_t>(
                static_cast<int64_t>(signed_value));
            if (canonical_value != intent.fields[index].value)
                return (FT_ERR_OUT_OF_RANGE);
        }
        if (intent.fields[index].type == CARD_GAME_HOST_INTENT_BOOL
            && intent.fields[index].value > 1U)
            return (FT_ERR_OUT_OF_RANGE);
        if (intent.fields[index].type != CARD_GAME_HOST_INTENT_U32
            && intent.fields[index].type != CARD_GAME_HOST_INTENT_I32
            && intent.fields[index].type != CARD_GAME_HOST_INTENT_U64
            && intent.fields[index].type != CARD_GAME_HOST_INTENT_I64
            && intent.fields[index].type != CARD_GAME_HOST_INTENT_BOOL)
            return (FT_ERR_INVALID_ARGUMENT);
        index += 1U;
    }
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::register_host_intent_type(
    const card_game_host_intent_definition &definition) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::register_host_intent_type");
    const card_game_host_intent_definition *existing_definition;
    card_game_host_intent_definition normalized_definition;
    uint32_t index;

    if (this->_player_count != 0U || definition.type_id == 0U
        || definition.version == 0U
        || definition.field_count > FT_CARD_GAME_MAX_HOST_INTENT_FIELDS)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_host_intent_type_count >= FT_CARD_GAME_MAX_HOST_INTENT_TYPES)
        return (FT_ERR_FULL);
    index = 0U;
    while (index < definition.field_count)
    {
        if (definition.field_types[index] != CARD_GAME_HOST_INTENT_U32
            && definition.field_types[index] != CARD_GAME_HOST_INTENT_I32
            && definition.field_types[index] != CARD_GAME_HOST_INTENT_U64
            && definition.field_types[index] != CARD_GAME_HOST_INTENT_I64
            && definition.field_types[index] != CARD_GAME_HOST_INTENT_BOOL)
            return (FT_ERR_INVALID_ARGUMENT);
        index += 1U;
    }
    if (this->find_host_intent_definition(definition.type_id,
            definition.version, &existing_definition) == FT_ERR_SUCCESS)
        return (FT_ERR_ALREADY_EXISTS);
    ft_bzero(&normalized_definition, sizeof(normalized_definition));
    normalized_definition.type_id = definition.type_id;
    normalized_definition.version = definition.version;
    normalized_definition.field_count = definition.field_count;
    index = 0U;
    while (index < definition.field_count)
    {
        normalized_definition.field_types[index]
            = definition.field_types[index];
        index += 1U;
    }
    this->_host_intent_types[this->_host_intent_type_count]
        = normalized_definition;
    this->_host_intent_type_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::configure_draw_policy(
    const card_game_draw_policy &policy) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::configure_draw_policy");
    const card_game_host_intent_definition *definition;
    card_game_zone_store_definition zone;
    int32_t result;

    if (this->_player_count != 0U || policy.discard_zone_id == 0U
        || policy.burned_zone_id == 0U
        || (policy.reshuffle_discard != FT_TRUE
            && policy.reshuffle_discard != FT_FALSE)
        || policy.discard_zone_id == policy.burned_zone_id
        || policy.empty_draw_event_type_id == 0U
        || policy.empty_draw_event_version == 0U
        || policy.overflow_event_type_id == 0U
        || policy.overflow_event_version == 0U
        || (policy.empty_draw_event_type_id == policy.overflow_event_type_id
            && policy.empty_draw_event_version
                == policy.overflow_event_version))
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->_zone_store.get_zone(policy.burned_zone_id, &zone);
    if (result != FT_ERR_SUCCESS || zone.owner_scoped != FT_TRUE
        || zone.capacity == 0U || zone.allowed_card_type_mask == 0U)
        return (FT_ERR_CONFIGURATION);
    result = this->_zone_store.get_zone(policy.discard_zone_id, &zone);
    if (result != FT_ERR_SUCCESS || zone.owner_scoped != FT_TRUE
        || zone.capacity == 0U || zone.allowed_card_type_mask == 0U)
        return (FT_ERR_CONFIGURATION);
    result = this->find_host_intent_definition(
        policy.empty_draw_event_type_id,
        policy.empty_draw_event_version, &definition);
    if (result != FT_ERR_SUCCESS || definition->field_count != 2U
        || definition->field_types[0] != CARD_GAME_HOST_INTENT_U32
        || definition->field_types[1] != CARD_GAME_HOST_INTENT_U32)
        return (FT_ERR_CONFIGURATION);
    result = this->find_host_intent_definition(
        policy.overflow_event_type_id,
        policy.overflow_event_version, &definition);
    if (result != FT_ERR_SUCCESS || definition->field_count != 2U
        || definition->field_types[0] != CARD_GAME_HOST_INTENT_U32
        || definition->field_types[1] != CARD_GAME_HOST_INTENT_U32)
        return (FT_ERR_CONFIGURATION);
    this->_draw_policy = policy;
    this->_draw_policy_configured = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::get_pending_host_intent_count(
    uint32_t *count) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::get_pending_host_intent_count");
    if (count == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    *count = this->_host_intent_record_count;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::get_next_host_intent_sequence(
    uint64_t *sequence) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::get_next_host_intent_sequence");
    if (sequence == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    *sequence = this->_next_host_intent_sequence;
    return (FT_ERR_SUCCESS);
}

uint32_t card_game_engine::host_intent_record_index(uint32_t index) const noexcept
{
    return ((this->_host_intent_record_head + index)
        & (this->_host_intent_record_capacity - 1U));
}

uint32_t card_game_engine::host_intent_first_range_count() const noexcept
{
    const uint32_t tail_space = this->_host_intent_record_capacity
        - this->_host_intent_record_head;
    if (this->_host_intent_record_count < tail_space)
        return (this->_host_intent_record_count);
    return (tail_space);
}

int32_t card_game_engine::inspect_pending_host_intent(uint32_t index,
    card_game_host_intent_record *record) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::inspect_pending_host_intent");
    if (record == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (index >= this->_host_intent_record_count)
        return (FT_ERR_NOT_FOUND);
    *record = this->_host_intent_records[this->host_intent_record_index(index)];
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::peek_pending_host_intent(
    card_game_host_intent_record *record) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::peek_pending_host_intent");
    if (record == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_host_intent_record_count == 0U)
        return (FT_ERR_NOT_FOUND);
    *record = this->_host_intent_records[this->_host_intent_record_head];
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::acknowledge_host_intent(uint64_t sequence) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::acknowledge_host_intent");
    if (this->_host_intent_record_count == 0U)
        return (FT_ERR_NOT_FOUND);
    if (this->_host_intent_records[this->_host_intent_record_head].sequence
        != sequence)
        return (FT_ERR_INVALID_STATE);
    if (this->_state_sequence == UINT64_MAX)
        return (FT_ERR_FULL);
    this->_host_intent_record_count -= 1U;
    this->_host_intent_record_head = this->host_intent_record_index(1U);
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::reserve_host_intent_records(
    uint32_t required_count) noexcept
{
    static_assert(FT_CARD_GAME_HOST_INTENT_INITIAL_CAPACITY != 0U
        && (FT_CARD_GAME_HOST_INTENT_INITIAL_CAPACITY
            & (FT_CARD_GAME_HOST_INTENT_INITIAL_CAPACITY - 1U)) == 0U);
    static_assert(FT_CARD_GAME_MAX_OPERATIONS >= FT_CARD_GAME_HOST_INTENT_INITIAL_CAPACITY
        && (FT_CARD_GAME_MAX_OPERATIONS & (FT_CARD_GAME_MAX_OPERATIONS - 1U)) == 0U);
    card_game_host_intent_record *records;
    uint32_t capacity;

    if (required_count > FT_CARD_GAME_MAX_OPERATIONS)
        return (FT_ERR_FULL);
    if (required_count <= this->_host_intent_record_capacity)
        return (FT_ERR_SUCCESS);
    capacity = this->_host_intent_record_capacity;
    if (capacity == 0U)
        capacity = FT_CARD_GAME_HOST_INTENT_INITIAL_CAPACITY;
    while (capacity < required_count)
    {
        if (capacity >= FT_CARD_GAME_MAX_OPERATIONS / 2U)
        {
            capacity = FT_CARD_GAME_MAX_OPERATIONS;
            break ;
        }
        capacity *= 2U;
    }
    records = static_cast<card_game_host_intent_record *>(cma_malloc(
        static_cast<ft_size_t>(capacity)
            * sizeof(card_game_host_intent_record)));
    if (records == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    const uint32_t first_count = this->host_intent_first_range_count();
    if (first_count != 0U)
        ft_memcpy(records, this->_host_intent_records + this->_host_intent_record_head,
            static_cast<ft_size_t>(first_count) * sizeof(*records));
    ft_memcpy(records + first_count, this->_host_intent_records,
        static_cast<ft_size_t>(this->_host_intent_record_count - first_count)
            * sizeof(*records));
    if (this->_host_intent_records != ft_nullptr)
        cma_free(this->_host_intent_records);
    this->_host_intent_records = records;
    this->_host_intent_record_capacity = capacity;
    this->_host_intent_record_head = 0U;
    return (FT_ERR_SUCCESS);
}

void card_game_engine::store_host_intent(const card_game_host_intent &intent) noexcept
{
    const uint32_t index = this->host_intent_record_index(this->_host_intent_record_count);
    card_game_host_intent_record &record = this->_host_intent_records[index];
    record.sequence = this->_next_host_intent_sequence;
    record.action_request_id = this->_active_action_request_id;
    record.intent = intent;
    this->_host_intent_record_count += 1U;
    this->_next_host_intent_sequence += 1U;
    return ;
}

int32_t card_game_engine::emit_event(uint32_t event_type,
    uint32_t source_instance, uint32_t target_instance) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::emit_event");
    int32_t grow_error;

    if (event_type == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_event_count >= FT_CARD_GAME_MAX_EVENTS)
        return (FT_ERR_FULL);
    if (this->_event_count == this->_event_capacity)
    {
        grow_error = this->grow_events();
        if (grow_error != FT_ERR_SUCCESS)
            return (grow_error);
    }
    this->_events[this->_event_count].sequence = this->_event_sequence;
    this->_events[this->_event_count].event_type = event_type;
    this->_events[this->_event_count].source_instance = source_instance;
    this->_events[this->_event_count].target_instance = target_instance;
    this->_event_count += 1U;
    this->_event_sequence += 1U;
    this->_state_sequence += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::grow_events() noexcept
{
    card_game_event *events;
    uint32_t capacity;

    if (this->_event_capacity >= FT_CARD_GAME_MAX_EVENTS)
        return (FT_ERR_FULL);
    capacity = this->_event_capacity * 2U;
    if (capacity < this->_event_capacity
        || capacity > FT_CARD_GAME_MAX_EVENTS)
        capacity = FT_CARD_GAME_MAX_EVENTS;
    events = static_cast<card_game_event *>(cma_malloc(
        static_cast<ft_size_t>(capacity) * sizeof(card_game_event)));
    if (events == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    if (this->_event_count != 0U)
        ft_memcpy(events, this->_events,
            static_cast<ft_size_t>(this->_event_count)
                * sizeof(card_game_event));
    if (this->_events != ft_nullptr)
        cma_free(this->_events);
    this->_events = events;
    this->_event_capacity = capacity;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::apply_operation(
    const card_game_operation &operation) noexcept
{
    if (operation.type == CARD_GAME_OPERATION_DRAW_CARDS)
    {
        if (operation.amount <= 0
            || operation.amount > static_cast<int32_t>(
                FT_CARD_GAME_MAX_DRAW_COUNT))
            return (FT_ERR_INVALID_ARGUMENT);
        return (this->resolve_draw_command(operation.player_id,
            static_cast<uint32_t>(operation.amount), 0U));
    }
    if (operation.type == CARD_GAME_OPERATION_REQUIRE_DISCARD)
    {
        if (operation.player_id >= this->_player_count
            || operation.player_id != this->_active_player
            || operation.amount <= 0
            || operation.amount > static_cast<int32_t>(
                FT_CARD_GAME_MAX_REQUIRED_DISCARD_COUNT))
            return (FT_ERR_INVALID_ARGUMENT);
        if (this->_pending_discard_count != 0U
            || this->_draw_policy_configured != FT_TRUE
            || this->_draw_policy.discard_zone_id == 0U)
            return (FT_ERR_CONFIGURATION);
        if (this->_hand_count[operation.player_id] == 0U)
            return (FT_ERR_SUCCESS);
        if (this->_state_sequence == UINT64_MAX)
            return (FT_ERR_FULL);
        this->_pending_discard_player_id = operation.player_id;
        this->_pending_discard_count = static_cast<uint32_t>(operation.amount);
        if (this->_pending_discard_count > this->_hand_count[operation.player_id])
            this->_pending_discard_count = this->_hand_count[operation.player_id];
        this->_pending_discard_zone_id = this->_draw_policy.discard_zone_id;
        this->_state_sequence += 1U;
        return (FT_ERR_SUCCESS);
    }
    if (operation.type == CARD_GAME_OPERATION_HEALTH)
        return (this->modify_player_health(operation.player_id,
            operation.amount));
    if (operation.type == CARD_GAME_OPERATION_MANA)
    {
        if (operation.player_id >= FT_CARD_GAME_MAX_PLAYERS)
            return (FT_ERR_INVALID_ARGUMENT);
        if (operation.amount < 0)
        {
            int64_t absolute_amount = -static_cast<int64_t>(operation.amount);

            if (this->_mana[operation.player_id]
                < static_cast<uint32_t>(absolute_amount))
                return (FT_ERR_OUT_OF_RANGE);
        }
        return (this->set_player_mana(operation.player_id,
            this->_mana[operation.player_id] + operation.amount));
    }
    if (operation.type == CARD_GAME_OPERATION_EMIT_EVENT)
        return (this->emit_event(operation.event_type,
            operation.source_instance, operation.target_instance));
    if (operation.type == CARD_GAME_OPERATION_DAMAGE_INSTANCE
        || operation.type == CARD_GAME_OPERATION_HEAL_INSTANCE)
    {
        if (operation.player_id >= this->_player_count
            || operation.target_instance >= this->_board_count[operation.player_id]
            || operation.amount <= 0)
            return (FT_ERR_INVALID_ARGUMENT);
        if (operation.type == CARD_GAME_OPERATION_DAMAGE_INSTANCE)
        {
            if (this->_instances[operation.player_id][operation.target_instance]
                    .damage_taken > INT32_MAX - operation.amount)
                this->_instances[operation.player_id]
                    [operation.target_instance].damage_taken = INT32_MAX;
            else
                this->_instances[operation.player_id]
                    [operation.target_instance].damage_taken += operation.amount;
        }
        else if (operation.amount
            >= this->_instances[operation.player_id][operation.target_instance]
                .damage_taken)
            this->_instances[operation.player_id]
                [operation.target_instance].damage_taken = 0;
        else
            this->_instances[operation.player_id]
                [operation.target_instance].damage_taken -= operation.amount;
        this->_state_sequence += 1U;
        return (FT_ERR_SUCCESS);
    }
    if (operation.type == CARD_GAME_OPERATION_MODIFY_INSTANCE_STATS)
    {
        uint32_t modifier_id;

        if (operation.player_id >= this->_player_count
            || operation.target_instance >= this->_board_count[operation.player_id]
            || (operation.duration != CARD_GAME_MODIFIER_PERMANENT
                && operation.duration != CARD_GAME_MODIFIER_UNTIL_END_TURN))
            return (FT_ERR_INVALID_ARGUMENT);
        return (this->add_card_modifier(operation.player_id,
            operation.target_instance, operation.attack_delta,
            operation.health_delta, operation.duration,
            operation.source_effect_id, &modifier_id));
    }
    return (FT_ERR_INVALID_ARGUMENT);
}

uint32_t card_game_engine::find_event_effect_position(uint32_t event_type) const noexcept
{
    const uint16_t *begin = this->_event_effect_order;
    const uint16_t *end = begin + this->_event_effect_count;
    const uint16_t *position = std::lower_bound(begin, end, event_type,
        [this](uint16_t effect_id, uint32_t type)
        {
            return (this->_effect_event_types[effect_id] < type);
        });
    if (position == end || this->_effect_event_types[*position] != event_type)
        return (this->_event_effect_count);
    return (static_cast<uint32_t>(position - begin));
}

int32_t card_game_engine::resolve_events() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::resolve_events");
    if (this->_event_effect_count == 0U)
    {
        this->_event_count = 0U;
        return (FT_ERR_SUCCESS);
    }
    uint32_t event_index = 0U;
    while (event_index < this->_event_count
        && this->find_event_effect_position(this->_events[event_index].event_type)
            == this->_event_effect_count)
        event_index += 1U;
    if (event_index == this->_event_count)
    {
        this->_event_count = 0U;
        return (FT_ERR_SUCCESS);
    }

    card_game_operation_buffer operations;
    card_game_operation_buffer pending_host_intents;
    ft_bool has_pending_intents = FT_FALSE;
    card_game_effect_context context;
    card_game_operation operation;
    int32_t error_code;
    int32_t snapshot_error;
    int32_t restore_error;
    card_game_snapshot before_state;
    uint32_t operation_index;
    card_game_usage_limit usage_limit;
    ft_bool usage_limit_bound;
    int32_t usage_error;

    error_code = operations.initialize();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    snapshot_error = this->get_snapshot(&before_state);
    if (snapshot_error != FT_ERR_SUCCESS)
        return (snapshot_error);
    while (event_index < this->_event_count)
    {
        context.event_type = this->_events[event_index].event_type;
        uint32_t effect_position = this->find_event_effect_position(context.event_type);
        if (effect_position == this->_event_effect_count)
        {
            event_index += 1U;
            continue ;
        }
        context.source_instance = this->_events[event_index].source_instance;
        context.target_instance = this->_events[event_index].target_instance;
        context.active_player = this->_active_player;
        context.turn_number = this->_turn_number;
        context.action_request_id = this->_active_action_request_id;
        ft_memcpy(context.play_payload, this->_active_play_payload,
            FT_CARD_GAME_COMMAND_PAYLOAD_BYTES);
        uint64_t processed_effects[(FT_CARD_GAME_MAX_EFFECTS + 63U) / 64U]{};
        uint32_t processed_effect_count = 0U;
        uint64_t revision = this->_event_effect_revision;
        while (processed_effect_count < this->_effect_count)
        {
            if (revision != this->_event_effect_revision)
            {
                effect_position = this->find_event_effect_position(context.event_type);
                revision = this->_event_effect_revision;
            }
            if (effect_position == this->_event_effect_count)
                break ;
            const uint32_t selected_effect_index = this->_event_effect_order[effect_position];
            if (this->_effect_event_types[selected_effect_index] != context.event_type)
                break ;
            effect_position += 1U;
            uint64_t &processed_word = processed_effects[selected_effect_index / 64U];
            const uint64_t processed_bit = UINT64_C(1) << (selected_effect_index % 64U);
            if ((processed_word & processed_bit) != 0U)
                continue ;
            processed_word |= processed_bit;
            processed_effect_count += 1U;
            {
                usage_limit_bound = FT_FALSE;
                if (this->_effect_usage_limit_ids[selected_effect_index] != 0U)
                {
                    usage_error = this->_usage_limits.get(
                        this->_effect_usage_limit_ids[selected_effect_index],
                        &usage_limit);
                    if (usage_error != FT_ERR_SUCCESS)
                    {
                        restore_error = this->apply_snapshot_internal(before_state);
                        if (restore_error != FT_ERR_SUCCESS)
                            return (restore_error);
                        return (usage_error);
                    }
                    usage_limit_bound = FT_TRUE;
                    usage_error = this->_usage_limits.can_consume(
                        usage_limit.limit_id, 1U, context.turn_number);
                    if (usage_error != FT_ERR_SUCCESS)
                    {
                        restore_error = this->apply_snapshot_internal(before_state);
                        if (restore_error != FT_ERR_SUCCESS)
                            return (restore_error);
                        return (usage_error);
                    }
                    if (usage_limit.attempt_policy
                        == CARD_GAME_USAGE_ON_ATTEMPT)
                    {
                        usage_error = this->_usage_limits.consume(
                            usage_limit.limit_id, 1U, context.turn_number);
                        if (usage_error != FT_ERR_SUCCESS)
                            return (usage_error);
                    }
                }
                error_code = operations.clear();
                if (error_code != FT_ERR_SUCCESS)
                    return (error_code);
                error_code = this->_effect_callbacks[selected_effect_index](
                    *this, context, operations,
                    this->_effect_user_data[selected_effect_index]);
                if (error_code != FT_ERR_SUCCESS)
                {
                    restore_error = this->apply_snapshot_internal(before_state);
                    if (restore_error != FT_ERR_SUCCESS)
                        return (restore_error);
                    if (usage_limit_bound == FT_TRUE
                        && usage_limit.attempt_policy
                            == CARD_GAME_USAGE_ON_ATTEMPT)
                    {
                        usage_error = this->_usage_limits.consume(
                            usage_limit.limit_id, 1U, context.turn_number);
                        if (usage_error != FT_ERR_SUCCESS)
                            return (usage_error);
                    }
                    return (error_code);
                }
                if (usage_limit_bound == FT_TRUE
                    && usage_limit.attempt_policy
                        == CARD_GAME_USAGE_ON_ACTIVATION)
                {
                    usage_error = this->_usage_limits.consume(
                        usage_limit.limit_id, 1U, context.turn_number);
                    if (usage_error != FT_ERR_SUCCESS)
                    {
                    restore_error = this->apply_snapshot_internal(before_state);
                        if (restore_error != FT_ERR_SUCCESS)
                            return (restore_error);
                        return (usage_error);
                    }
                }
                operation_index = 0U;
                while (operation_index < operations.size())
                {
                    if (operations.get(operation_index, &operation)
                        != FT_ERR_SUCCESS)
                    {
                        restore_error = this->apply_snapshot_internal(before_state);
                        if (restore_error != FT_ERR_SUCCESS)
                            return (restore_error);
                        if (usage_limit_bound == FT_TRUE
                            && usage_limit.attempt_policy
                                == CARD_GAME_USAGE_ON_ATTEMPT)
                        {
                            usage_error = this->_usage_limits.consume(
                                usage_limit.limit_id, 1U,
                                context.turn_number);
                            if (usage_error != FT_ERR_SUCCESS)
                                return (usage_error);
                        }
                        return (FT_ERR_INVALID_STATE);
                    }
                    if (operation.type == CARD_GAME_OPERATION_HOST_INTENT)
                    {
                        error_code = this->validate_host_intent(
                            operation.host_intent);
                        if (error_code == FT_ERR_SUCCESS
                            && has_pending_intents == FT_FALSE)
                        {
                            error_code = pending_host_intents.initialize();
                            if (error_code == FT_ERR_SUCCESS)
                                has_pending_intents = FT_TRUE;
                        }
                        if (error_code == FT_ERR_SUCCESS)
                            error_code = pending_host_intents.append(
                                operation);
                    }
                    else
                        error_code = this->apply_operation(operation);
                    if (error_code != FT_ERR_SUCCESS)
                    {
                        restore_error = this->apply_snapshot_internal(before_state);
                        if (restore_error != FT_ERR_SUCCESS)
                            return (restore_error);
                        if (usage_limit_bound == FT_TRUE
                            && usage_limit.attempt_policy
                                == CARD_GAME_USAGE_ON_ATTEMPT)
                        {
                            usage_error = this->_usage_limits.consume(
                                usage_limit.limit_id, 1U,
                                context.turn_number);
                            if (usage_error != FT_ERR_SUCCESS)
                                return (usage_error);
                        }
                        return (error_code);
                    }
                    operation_index += 1U;
                }
                if (usage_limit_bound == FT_TRUE
                    && usage_limit.attempt_policy
                        == CARD_GAME_USAGE_ON_RESOLUTION)
                {
                    usage_error = this->_usage_limits.consume(
                        usage_limit.limit_id, 1U, context.turn_number);
                    if (usage_error != FT_ERR_SUCCESS)
                    {
                        restore_error = this->apply_snapshot_internal(before_state);
                        if (restore_error != FT_ERR_SUCCESS)
                            return (restore_error);
                        return (usage_error);
                    }
                }
            }
        }
        event_index += 1U;
    }
    if (has_pending_intents == FT_TRUE)
    {
        uint32_t required_count;

        if (pending_host_intents.size() > UINT32_MAX
                - this->_host_intent_record_count
            || pending_host_intents.size() > UINT64_MAX
                - this->_next_host_intent_sequence)
        {
            restore_error = this->apply_snapshot_internal(before_state);
            if (restore_error != FT_ERR_SUCCESS)
                return (restore_error);
            return (FT_ERR_FULL);
        }
        required_count = this->_host_intent_record_count
            + pending_host_intents.size();
        error_code = this->reserve_host_intent_records(required_count);
        if (error_code != FT_ERR_SUCCESS)
        {
            restore_error = this->apply_snapshot_internal(before_state);
            if (restore_error != FT_ERR_SUCCESS)
                return (restore_error);
            return (error_code);
        }
        operation_index = 0U;
        while (operation_index < pending_host_intents.size())
        {
            if (pending_host_intents.get(operation_index, &operation)
                != FT_ERR_SUCCESS)
            {
                restore_error = this->apply_snapshot_internal(before_state);
                if (restore_error != FT_ERR_SUCCESS)
                    return (restore_error);
                return (FT_ERR_INVALID_STATE);
            }
            this->store_host_intent(operation.host_intent);
            operation_index += 1U;
        }
    }
    this->_event_count = 0U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_engine::advance_phase() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_engine::advance_phase");
    if (this->_phase_count == 0U)
        return (FT_ERR_INVALID_STATE);
    uint32_t current_index = 0U;
    while (current_index < this->_phase_count
        && this->_phases[current_index].phase_id != this->_current_phase_id)
        ++current_index;
    if (current_index == this->_phase_count)
        return (FT_ERR_PERMISSION_DENIED);
    const card_game_phase_definition &current = this->_phases[current_index];
    if (current.allowed_command_mask != 0U
        && (current.allowed_command_mask & CARD_GAME_COMMAND_ADVANCE_PHASE) == 0U)
        return (FT_ERR_PERMISSION_DENIED);
    uint32_t next_index = 0U;
    while (next_index < this->_phase_count
        && this->_phases[next_index].phase_id != current.next_phase_id)
        ++next_index;
    if (next_index == this->_phase_count)
        return (FT_ERR_NOT_FOUND);
    const card_game_phase_definition &next = this->_phases[next_index];
    if (current.exit_event_type == 0U && next.entry_event_type == 0U
        && (this->_event_count == 0U || this->_event_effect_count == 0U))
    {
        this->_current_phase_id = next.phase_id;
        this->_event_count = 0U;
        return (FT_ERR_SUCCESS);
    }
    card_game_snapshot before_state;
    int32_t result = this->get_snapshot(&before_state);
    if (result != FT_ERR_SUCCESS)
        return (result);
    if (current.exit_event_type != 0U)
        result = this->emit_event(current.exit_event_type, 0U, 0U);
    if (result == FT_ERR_SUCCESS)
    {
        this->_current_phase_id = next.phase_id;
        if (next.entry_event_type != 0U)
            result = this->emit_event(next.entry_event_type, 0U, 0U);
    }
    if (result == FT_ERR_SUCCESS)
        result = this->resolve_events();
    if (result == FT_ERR_SUCCESS)
        return (FT_ERR_SUCCESS);
    const int32_t restore_error = this->apply_snapshot_internal(before_state);
    if (restore_error != FT_ERR_SUCCESS)
        return (restore_error);
    return (result);
}
