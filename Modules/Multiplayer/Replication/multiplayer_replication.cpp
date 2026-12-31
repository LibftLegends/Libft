#include "replication.hpp"

static void write_word(uint8_t *bytes, uint64_t value) noexcept
{
    uint32_t shift = 0U;
    while (shift < 64U)
    {
        *bytes++ = static_cast<uint8_t>(value >> shift);
        shift += 8U;
    }
    return ;
}

static uint64_t read_word(const uint8_t *bytes) noexcept
{
    uint64_t value = 0U;
    uint32_t shift = 0U;
    while (shift < 64U)
    {
        value |= static_cast<uint64_t>(*bytes++) << shift;
        shift += 8U;
    }
    return (value);
}

int32_t replica_encode(const ft_replica *baseline, const ft_replica &snapshot,
    uint8_t *bytes, ft_size_t capacity, ft_size_t &written) noexcept
{
    if (!bytes || !snapshot.id || !snapshot.tick)
        return (FT_ERR_INVALID_ARGUMENT);
    uint64_t previous = 0U;
    if (baseline)
    {
        if (baseline->id != snapshot.id || !baseline->tick || baseline->tick >= snapshot.tick)
            return (FT_ERR_INVALID_STATE);
        previous = baseline->tick;
    }
    uint64_t mask = 0U;
    ft_size_t size = 32U;
    uint32_t field = 0U;
    while (field < 64U)
    {
        if (!baseline || baseline->fields[field] != snapshot.fields[field])
        {
            mask |= 1ULL << field;
            size += 8U;
        }
        ++field;
    }
    if (capacity < size)
        return (FT_ERR_OUT_OF_RANGE);
    write_word(bytes, snapshot.id);
    write_word(bytes + 8U, previous);
    write_word(bytes + 16U, snapshot.tick);
    write_word(bytes + 24U, mask);
    field = 0U;
    ft_size_t offset = 32U;
    while (field < 64U)
    {
        if (mask & (1ULL << field))
        {
            write_word(bytes + offset, snapshot.fields[field]);
            offset += 8U;
        }
        ++field;
    }
    written = size;
    return (FT_ERR_SUCCESS);
}

int32_t replica_apply(ft_replica &state, const uint8_t *bytes, ft_size_t length) noexcept
{
    if (!bytes || length < 32U || length > 544U || length % 8U)
        return (FT_ERR_INVALID_ARGUMENT);
    const uint64_t id = read_word(bytes);
    const uint64_t previous = read_word(bytes + 8U);
    const uint64_t tick = read_word(bytes + 16U);
    const uint64_t mask = read_word(bytes + 24U);
    if (!id || !tick || (!previous && mask != UINT64_MAX))
        return (FT_ERR_INVALID_ARGUMENT);
    if ((state.id && state.id != id) || tick <= state.tick
        || (previous && (previous != state.tick || id != state.id)))
        return (FT_ERR_INVALID_STATE);
    ft_replica next = state;
    next.id = id;
    next.tick = tick;
    ft_size_t offset = 32U;
    uint32_t field = 0U;
    while (field < 64U)
    {
        if (mask & (1ULL << field))
        {
            if (offset >= length)
                return (FT_ERR_INVALID_ARGUMENT);
            next.fields[field] = read_word(bytes + offset);
            offset += 8U;
        }
        ++field;
    }
    if (offset != length)
        return (FT_ERR_INVALID_ARGUMENT);
    state = next;
    return (FT_ERR_SUCCESS);
}
