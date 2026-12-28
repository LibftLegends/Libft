#include "card_game_resources.hpp"
#include "../Core/Errno/errno_internal.hpp"
#include "../Memory/CMA/CMA.hpp"
#include <algorithm>

int32_t card_game_allowance_ledger::release_snapshot(
    card_game_allowance_snapshot *snapshot) noexcept
{
    if (snapshot == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (snapshot->allowances != ft_nullptr)
        cma_free(snapshot->allowances);
    ft_bzero(snapshot, sizeof(*snapshot));
    return (FT_ERR_SUCCESS);
}

int32_t card_game_allowance_ledger::get_snapshot(
    card_game_allowance_snapshot *snapshot) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::get_snapshot");
    card_game_action_allowance *allowances;
    card_game_action_allowance *old_allowances;

    if (snapshot == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    allowances = ft_nullptr;
    if (this->_count != 0U)
    {
        allowances = static_cast<card_game_action_allowance *>(cma_malloc(
            static_cast<ft_size_t>(this->_count)
                * sizeof(card_game_action_allowance)));
        if (allowances == ft_nullptr)
            return (FT_ERR_NO_MEMORY);
        ft_memcpy(allowances, this->_allowances,
            static_cast<ft_size_t>(this->_count)
                * sizeof(card_game_action_allowance));
    }
    old_allowances = snapshot->allowances;
    snapshot->count = this->_count;
    snapshot->next_id = this->_next_id;
    snapshot->allowances = allowances;
    if (old_allowances != ft_nullptr)
        cma_free(old_allowances);
    return (FT_ERR_SUCCESS);
}

int32_t card_game_allowance_ledger::clone_snapshot(
    const card_game_allowance_snapshot &source,
    card_game_allowance_snapshot *destination) noexcept
{
    card_game_action_allowance *allowances;
    card_game_action_allowance *old_allowances;

    if (destination == ft_nullptr
        || source.count > FT_CARD_GAME_MAX_ALLOWANCES
        || source.next_id == 0U
        || (source.count != 0U && source.allowances == ft_nullptr))
        return (FT_ERR_INVALID_ARGUMENT);
    if (destination == &source)
        return (FT_ERR_SUCCESS);
    allowances = ft_nullptr;
    if (source.count != 0U)
    {
        allowances = static_cast<card_game_action_allowance *>(cma_malloc(
                static_cast<ft_size_t>(source.count)
                    * sizeof(card_game_action_allowance)));
        if (allowances == ft_nullptr)
            return (FT_ERR_NO_MEMORY);
        ft_memcpy(allowances, source.allowances,
            static_cast<ft_size_t>(source.count)
                * sizeof(card_game_action_allowance));
    }
    old_allowances = destination->allowances;
    destination->count = source.count;
    destination->next_id = source.next_id;
    destination->allowances = allowances;
    if (old_allowances != ft_nullptr)
        cma_free(old_allowances);
    return (FT_ERR_SUCCESS);
}

static uint32_t card_game_allowance_duplicate_index(
    const card_game_action_allowance *allowances, uint32_t count) noexcept
{
    uint32_t index = 1U;
    while (index < count && allowances[index - 1U].allowance_id < allowances[index].allowance_id)
        ++index;
    if (index >= count)
        return (count);
    uint64_t keys[FT_CARD_GAME_MAX_ALLOWANCES];
    index = 0U;
    while (index < count)
    {
        keys[index] = (static_cast<uint64_t>(allowances[index].allowance_id) << 32U) | index;
        ++index;
    }
    std::sort(keys, keys + count);
    uint32_t duplicate = count;
    index = 1U;
    while (index < count)
    {
        if ((keys[index - 1U] >> 32U) == (keys[index] >> 32U))
            duplicate = std::min(duplicate, static_cast<uint32_t>(keys[index - 1U]));
        ++index;
    }
    return (duplicate);
}

int32_t card_game_allowance_ledger::apply_snapshot(
    const card_game_allowance_snapshot &snapshot) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::apply_snapshot");
    uint32_t index;
    uint32_t predicate_index;

    if (snapshot.count > FT_CARD_GAME_MAX_ALLOWANCES
        || snapshot.next_id == 0U
        || (snapshot.count != 0U && snapshot.allowances == ft_nullptr))
        return (FT_ERR_INVALID_ARGUMENT);
    const uint32_t duplicate = card_game_allowance_duplicate_index(snapshot.allowances, snapshot.count);
    ft_bool sequential = FT_TRUE;
    index = 0U;
    while (index < snapshot.count)
    {
        if (snapshot.allowances[index].allowance_id == 0U
            || snapshot.allowances[index].maximum_uses == 0U
            || snapshot.allowances[index].remaining_uses
                > snapshot.allowances[index].maximum_uses)
            return (FT_ERR_INVALID_ARGUMENT);
        if (snapshot.allowances[index].predicate_id != 0U
            && this->find_predicate(snapshot.allowances[index].predicate_id,
                &predicate_index) != FT_ERR_SUCCESS)
            return (FT_ERR_NOT_FOUND);
        if (index == duplicate)
            return (FT_ERR_INVALID_ARGUMENT);
        if (snapshot.allowances[index].allowance_id != index + 1U)
            sequential = FT_FALSE;
        index += 1U;
    }
    ft_memmove(this->_allowances, snapshot.allowances,
        static_cast<ft_size_t>(snapshot.count)
            * sizeof(card_game_action_allowance));
    this->_count = snapshot.count;
    this->_next_id = snapshot.next_id;
    this->_sequential_ids = sequential;
    return (FT_ERR_SUCCESS);
}

ft_bool card_game_allowance_ledger::matches_snapshot(
    const card_game_allowance_snapshot &snapshot) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::matches_snapshot");
    if (this->_count != snapshot.count || this->_next_id != snapshot.next_id)
        return (FT_FALSE);
    return (this->_count == 0U || (snapshot.allowances != ft_nullptr
        && ft_memcmp(this->_allowances, snapshot.allowances,
            this->_count * sizeof(*this->_allowances)) == 0));
}

ft_bool card_game_allowance_ledger::snapshots_equal(
    const card_game_allowance_snapshot &first,
    const card_game_allowance_snapshot &second) noexcept
{
    if (first.count != second.count || first.next_id != second.next_id
        || (first.count != 0U
            && (first.allowances == ft_nullptr
                || second.allowances == ft_nullptr)))
        return (FT_FALSE);
    if (first.count != 0U
        && ft_memcmp(first.allowances, second.allowances,
            static_cast<ft_size_t>(first.count)
                * sizeof(card_game_action_allowance)) != 0)
        return (FT_FALSE);
    return (FT_TRUE);
}

card_game_allowance_ledger::card_game_allowance_ledger() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _sequential_ids(FT_TRUE), _count(0U),
      _next_id(1U), _allowances(), _predicate_count(0U), _predicates()
{
    return ;
}

card_game_allowance_ledger::~card_game_allowance_ledger() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t card_game_allowance_ledger::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state,
            "card_game_allowance_ledger::initialize",
            "called while object is already initialised");
    this->_count = 0U;
    this->_next_id = 1U;
    this->_sequential_ids = FT_TRUE;
    this->_predicate_count = 0U;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_allowance_ledger::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    this->_count = 0U;
    this->_next_id = 1U;
    this->_sequential_ids = FT_TRUE;
    this->_predicate_count = 0U;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_allowance_ledger::move(
    card_game_allowance_ledger &other) noexcept
{
    if (this == &other)
        return (FT_ERR_SUCCESS);
    errno_abort_if_uninitialised(other._initialised_state,
        "card_game_allowance_ledger::move");
    (void)this->destroy();
    this->_count = other._count;
    this->_next_id = other._next_id;
    this->_sequential_ids = other._sequential_ids;
    this->_predicate_count = other._predicate_count;
    ft_memcpy(this->_allowances, other._allowances,
        this->_count * sizeof(this->_allowances[0]));
    ft_memcpy(this->_predicates, other._predicates,
        this->_predicate_count * sizeof(this->_predicates[0]));
    this->_initialised_state = other._initialised_state;
    return (other.destroy());
}

int32_t card_game_allowance_ledger::find(uint32_t allowance_id,
    uint32_t *index) const noexcept
{
    uint32_t current_index;

    if (index == ft_nullptr || allowance_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_sequential_ids == FT_TRUE)
    {
        if (allowance_id > this->_count)
            return (FT_ERR_NOT_FOUND);
        *index = allowance_id - 1U;
        return (FT_ERR_SUCCESS);
    }
    current_index = 0U;
    while (current_index < this->_count)
    {
        if (this->_allowances[current_index].allowance_id == allowance_id)
        {
            *index = current_index;
            return (FT_ERR_SUCCESS);
        }
        current_index += 1U;
    }
    return (FT_ERR_NOT_FOUND);
}

int32_t card_game_allowance_ledger::find_predicate(uint32_t predicate_id,
    uint32_t *index) const noexcept
{
    if (index == ft_nullptr || predicate_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    const card_game_allowance_predicate_record *end = this->_predicates + this->_predicate_count;
    const card_game_allowance_predicate_record *found = std::lower_bound(
        this->_predicates, end, predicate_id,
        [](const card_game_allowance_predicate_record &entry, uint32_t id)
        {
            return (entry.predicate_id < id);
        });
    *index = static_cast<uint32_t>(found - this->_predicates);
    if (found == end || found->predicate_id != predicate_id)
        return (FT_ERR_NOT_FOUND);
    return (FT_ERR_SUCCESS);
}

ft_bool card_game_allowance_ledger::matches(
    const card_game_action_allowance &allowance, uint32_t owner_id,
    uint32_t action_id, uint32_t action_tags, uint64_t epoch) const noexcept
{
    if (allowance.owner_id != owner_id || allowance.action_id != action_id
        || allowance.remaining_uses == 0U
        || (allowance.action_tags & action_tags) != allowance.action_tags)
        return (FT_FALSE);
    if (allowance.expiry_epoch != 0U && allowance.expiry_epoch <= epoch)
        return (FT_FALSE);
    if (allowance.predicate_id != 0U)
    {
        uint32_t predicate_index;

        if (this->find_predicate(allowance.predicate_id, &predicate_index)
            != FT_ERR_SUCCESS)
            return (FT_FALSE);
        if (this->_predicates[predicate_index].predicate(action_id, action_tags,
            allowance.predicate_context_id,
            this->_predicates[predicate_index].user_data) == FT_FALSE)
            return (FT_FALSE);
    }
    return (FT_TRUE);
}

int32_t card_game_allowance_ledger::register_predicate(
    uint32_t predicate_id, card_game_allowance_predicate predicate,
    void *user_data) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::register_predicate");
    uint32_t index;

    if (predicate_id == 0U || predicate == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->find_predicate(predicate_id, &index) == FT_ERR_SUCCESS)
        return (FT_ERR_ALREADY_EXISTS);
    if (this->_predicate_count >= FT_CARD_GAME_MAX_ALLOWANCE_PREDICATES)
        return (FT_ERR_FULL);
    if (index < this->_predicate_count)
        ft_memmove(this->_predicates + index + 1U, this->_predicates + index,
            (this->_predicate_count - index) * sizeof(this->_predicates[0]));
    this->_predicates[index].predicate_id = predicate_id;
    this->_predicates[index].predicate = predicate;
    this->_predicates[index].user_data = user_data;
    this->_predicate_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_allowance_ledger::grant(uint32_t owner_id,
    uint32_t action_id, uint32_t action_tags, uint32_t uses,
    uint64_t expiry_epoch, uint32_t source_instance, uint32_t source_effect_id,
    uint32_t predicate_id, uint32_t predicate_context_id,
    uint32_t *allowance_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::grant");
    if (allowance_id == ft_nullptr || action_id == 0U || uses == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_count >= FT_CARD_GAME_MAX_ALLOWANCES)
        return (FT_ERR_FULL);
    if (predicate_id != 0U)
    {
        uint32_t predicate_index;

        if (this->find_predicate(predicate_id, &predicate_index)
            != FT_ERR_SUCCESS)
            return (FT_ERR_NOT_FOUND);
    }
    if (this->_next_id != this->_count + 1U)
        this->_sequential_ids = FT_FALSE;
    this->_allowances[this->_count].allowance_id = this->_next_id;
    this->_allowances[this->_count].owner_id = owner_id;
    this->_allowances[this->_count].action_id = action_id;
    this->_allowances[this->_count].action_tags = action_tags;
    this->_allowances[this->_count].remaining_uses = uses;
    this->_allowances[this->_count].maximum_uses = uses;
    this->_allowances[this->_count].expiry_epoch = expiry_epoch;
    this->_allowances[this->_count].source_instance = source_instance;
    this->_allowances[this->_count].source_effect_id = source_effect_id;
    this->_allowances[this->_count].predicate_id = predicate_id;
    this->_allowances[this->_count].predicate_context_id = predicate_context_id;
    *allowance_id = this->_next_id;
    this->_next_id += 1U;
    this->_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_allowance_ledger::get(uint32_t allowance_id,
    card_game_action_allowance *allowance) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::get");
    uint32_t index;
    int32_t result;

    if (allowance == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->find(allowance_id, &index);
    if (result != FT_ERR_SUCCESS)
        return (result);
    *allowance = this->_allowances[index];
    return (FT_ERR_SUCCESS);
}

int32_t card_game_allowance_ledger::count_eligible(uint32_t owner_id,
    uint32_t action_id, uint32_t action_tags, uint64_t epoch,
    uint32_t *count) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::count_eligible");
    uint32_t index;

    if (count == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    *count = 0U;
    index = 0U;
    while (index < this->_count)
    {
        if (this->matches(this->_allowances[index], owner_id, action_id,
            action_tags, epoch) != FT_FALSE)
            *count += 1U;
        index += 1U;
    }
    return (FT_ERR_SUCCESS);
}

int32_t card_game_allowance_ledger::consume(uint32_t allowance_id,
    uint32_t owner_id, uint32_t action_id, uint32_t action_tags,
    uint64_t epoch) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::consume");
    uint32_t index;
    int32_t result;

    result = this->find(allowance_id, &index);
    if (result != FT_ERR_SUCCESS)
        return (result);
    if (this->matches(this->_allowances[index], owner_id, action_id,
        action_tags, epoch) == FT_FALSE)
        return (FT_ERR_PERMISSION_DENIED);
    this->_allowances[index].remaining_uses -= 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_allowance_ledger::consume_first(uint32_t owner_id,
    uint32_t action_id, uint32_t action_tags, uint64_t epoch,
    uint32_t *allowance_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::consume_first");
    uint32_t index;

    if (allowance_id == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    index = 0U;
    while (index < this->_count)
    {
        if (this->matches(this->_allowances[index], owner_id, action_id,
            action_tags, epoch) != FT_FALSE)
        {
            this->_allowances[index].remaining_uses -= 1U;
            *allowance_id = this->_allowances[index].allowance_id;
            return (FT_ERR_SUCCESS);
        }
        index += 1U;
    }
    return (FT_ERR_PERMISSION_DENIED);
}

int32_t card_game_allowance_ledger::reset_epoch(uint64_t epoch) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::reset_epoch");
    uint32_t index;

    index = 0U;
    while (index < this->_count)
    {
        if (this->_allowances[index].expiry_epoch != 0U
            && this->_allowances[index].expiry_epoch <= epoch)
        {
            this->_allowances[index] = this->_allowances[this->_count - 1U];
            this->_count -= 1U;
            this->_sequential_ids = FT_FALSE;
            continue ;
        }
        this->_allowances[index].remaining_uses =
            this->_allowances[index].maximum_uses;
        index += 1U;
    }
    return (FT_ERR_SUCCESS);
}

uint32_t card_game_allowance_ledger::size() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_allowance_ledger::size");
    return (this->_count);
}
