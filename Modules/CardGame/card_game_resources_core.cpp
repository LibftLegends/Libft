#include "card_game_resources.hpp"
#include "../Core/Errno/errno_internal.hpp"
#include "../Memory/CMA/CMA.hpp"

card_game_resource_ledger::card_game_resource_ledger() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _pool_count(0U),
      _unit_count(0U), _next_unit_id(1U), _pools(), _units()
{
    return ;
}

card_game_resource_ledger::~card_game_resource_ledger() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t card_game_resource_ledger::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state,
            "card_game_resource_ledger::initialize",
            "called while object is already initialised");
    this->_pool_count = 0U;
    this->_unit_count = 0U;
    this->_next_unit_id = 1U;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_resource_ledger::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    this->_pool_count = 0U;
    this->_unit_count = 0U;
    this->_next_unit_id = 1U;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_resource_ledger::move(
    card_game_resource_ledger &other) noexcept
{
    if (this == &other)
        return (FT_ERR_SUCCESS);
    errno_abort_if_uninitialised(other._initialised_state,
        "card_game_resource_ledger::move");
    (void)this->destroy();
    this->_pool_count = other._pool_count;
    this->_unit_count = other._unit_count;
    this->_next_unit_id = other._next_unit_id;
    ft_memcpy(this->_pools, other._pools,
        this->_pool_count * sizeof(*this->_pools));
    ft_memcpy(this->_units, other._units,
        this->_unit_count * sizeof(*this->_units));
    this->_initialised_state = other._initialised_state;
    return (other.destroy());
}

int32_t card_game_resource_ledger::find_pool(uint32_t owner_id,
    uint32_t resource_type_id, uint32_t *index) const noexcept
{
    uint32_t current_index;

    if (index == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    current_index = 0U;
    while (current_index < this->_pool_count)
    {
        if (this->_pools[current_index].owner_id == owner_id
            && this->_pools[current_index].resource_type_id == resource_type_id)
        {
            *index = current_index;
            return (FT_ERR_SUCCESS);
        }
        current_index += 1U;
    }
    return (FT_ERR_NOT_FOUND);
}

int32_t card_game_resource_ledger::find_unit(uint32_t unit_id,
    uint32_t *index) const noexcept
{
    uint32_t current_index;

    if (index == ft_nullptr || unit_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (unit_id <= this->_unit_count && this->_units[unit_id - 1U].unit_id == unit_id)
    {
        *index = unit_id - 1U;
        return (FT_ERR_SUCCESS);
    }
    current_index = 0U;
    while (current_index < this->_unit_count)
    {
        if (this->_units[current_index].unit_id == unit_id)
        {
            *index = current_index;
            return (FT_ERR_SUCCESS);
        }
        current_index += 1U;
    }
    return (FT_ERR_NOT_FOUND);
}

ft_bool card_game_resource_ledger::unit_matches(
    const card_game_resource_unit &unit,
    const card_game_resource_requirement &requirement) const noexcept
{
    if (requirement.resource_type_id != 0U
        && unit.resource_type_id != requirement.resource_type_id)
        return (FT_FALSE);
    if ((unit.tags & requirement.required_tags) != requirement.required_tags)
        return (FT_FALSE);
    if ((unit.tags & requirement.forbidden_tags) != 0U)
        return (FT_FALSE);
    return (FT_TRUE);
}

int32_t card_game_resource_ledger::register_pool(uint32_t owner_id,
    uint32_t resource_type_id, uint32_t maximum_amount,
    uint32_t *pool_id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_resource_ledger::register_pool");
    uint32_t index;

    if (pool_id == ft_nullptr || resource_type_id == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->find_pool(owner_id, resource_type_id, &index) == FT_ERR_SUCCESS)
        return (FT_ERR_ALREADY_EXISTS);
    if (this->_pool_count >= FT_CARD_GAME_MAX_RESOURCE_POOLS)
        return (FT_ERR_FULL);
    index = this->_pool_count;
    this->_pools[index].pool_id = index + 1U;
    this->_pools[index].owner_id = owner_id;
    this->_pools[index].resource_type_id = resource_type_id;
    this->_pools[index].maximum_amount = maximum_amount;
    this->_pools[index].current_amount = 0U;
    this->_pools[index].locked_amount = 0U;
    this->_pools[index].temporary_amount = 0U;
    this->_pool_count += 1U;
    *pool_id = index + 1U;
    return (FT_ERR_SUCCESS);
}

int32_t card_game_resource_ledger::get_pool(uint32_t owner_id,
    uint32_t resource_type_id, card_game_resource_pool *pool) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_resource_ledger::get_pool");
    uint32_t index;
    int32_t result;

    if (pool == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->find_pool(owner_id, resource_type_id, &index);
    if (result != FT_ERR_SUCCESS)
        return (result);
    *pool = this->_pools[index];
    return (FT_ERR_SUCCESS);
}

int32_t card_game_resource_ledger::get_unit(uint32_t unit_id,
    card_game_resource_unit *unit) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_resource_ledger::get_unit");
    uint32_t index;
    int32_t result;

    if (unit == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    result = this->find_unit(unit_id, &index);
    if (result != FT_ERR_SUCCESS)
        return (result);
    *unit = this->_units[index];
    return (FT_ERR_SUCCESS);
}

int32_t card_game_resource_ledger::set_maximum(uint32_t owner_id,
    uint32_t resource_type_id, uint32_t maximum_amount) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "card_game_resource_ledger::set_maximum");
    uint32_t index;
    int32_t result;

    result = this->find_pool(owner_id, resource_type_id, &index);
    if (result != FT_ERR_SUCCESS)
        return (result);
    if (maximum_amount < this->_pools[index].current_amount
        - this->_pools[index].temporary_amount)
        return (FT_ERR_INVALID_ARGUMENT);
    this->_pools[index].maximum_amount = maximum_amount;
    return (FT_ERR_SUCCESS);
}

