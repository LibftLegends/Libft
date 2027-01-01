#include "persistence.hpp"

static ft_bool valid_journal(const ft_world_journal &journal) noexcept
{
    return (journal.entries && journal.count <= journal.capacity
        && journal.capacity <= (UINT64_MAX - 24) / 24);
}

int32_t world_read(const ft_world_journal &journal, uint64_t object,
    uint64_t property, uint64_t &value) noexcept
{
    if (!valid_journal(journal) || !object)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < journal.count)
    {
        const ft_world_edit &entry = journal.entries[index++];
        if (entry.object == object && entry.property == property)
        {
            value = entry.value;
            return (FT_ERR_SUCCESS);
        }
    }
    return (FT_ERR_NOT_FOUND);
}

int32_t world_write(ft_world_journal &journal, ft_world_edit edit) noexcept
{
    if (!valid_journal(journal) || !edit.object)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < journal.count)
    {
        ft_world_edit &entry = journal.entries[index++];
        if (entry.object == edit.object && entry.property == edit.property)
        {
            entry.value = edit.value;
            return (FT_ERR_SUCCESS);
        }
    }
    if (journal.count == journal.capacity)
        return (FT_ERR_FULL);
    journal.entries[journal.count++] = edit;
    return (FT_ERR_SUCCESS);
}

static void encode(uint8_t *bytes, uint64_t value) noexcept
{
    uint32_t shift = 0;
    while (shift < 64)
    {
        *bytes++ = static_cast<uint8_t>(value >> shift);
        shift += 8;
    }
    return ;
}

static uint64_t decode(const uint8_t *bytes) noexcept
{
    uint64_t value = 0;
    uint32_t shift = 0;
    while (shift < 64)
    {
        value |= static_cast<uint64_t>(*bytes++) << shift;
        shift += 8;
    }
    return (value);
}

static uint64_t checksum(const uint8_t *bytes, ft_size_t length) noexcept
{
    uint64_t result = 14695981039346656037ULL;
    while (length)
    {
        result = (result ^ *bytes++) * 1099511628211ULL;
        length--;
    }
    return (result);
}

int32_t world_snapshot(const ft_world_journal &journal, uint8_t *buffer,
    ft_size_t capacity, ft_size_t &written) noexcept
{
    if (!valid_journal(journal) || !buffer)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t length = 24 + 24 * journal.count;
    if (length > capacity)
        return (FT_ERR_FULL);
    encode(buffer, 0x01444c524f57ULL);
    encode(buffer + 8, journal.count);
    ft_size_t index = 0;
    while (index < journal.count)
    {
        uint8_t *target = buffer + 16 + index * 24;
        const ft_world_edit &entry = journal.entries[index++];
        encode(target, entry.object);
        encode(target + 8, entry.property);
        encode(target + 16, entry.value);
    }
    encode(buffer + length - 8, checksum(buffer, length - 8));
    written = length;
    return (FT_ERR_SUCCESS);
}

int32_t world_restore(ft_world_journal &journal, const uint8_t *buffer,
    ft_size_t length, ft_world_edit *scratch, ft_size_t capacity) noexcept
{
    if (!valid_journal(journal) || !buffer || !scratch || scratch == journal.entries
        || length < 24 || decode(buffer) != 0x01444c524f57ULL
        || (length - 24) % 24 || decode(buffer + 8) != (length - 24) / 24)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t count = decode(buffer + 8);
    if (count > journal.capacity || count > capacity)
        return (FT_ERR_FULL);
    if (decode(buffer + length - 8) != checksum(buffer, length - 8))
        return (FT_ERR_IO);
    ft_world_journal staged{scratch, count, 0};
    while (staged.count < count)
    {
        const uint8_t *source = buffer + 16 + staged.count * 24;
        ft_size_t previous = staged.count;
        if (world_write(staged, {decode(source), decode(source + 8),
                decode(source + 16)}) != FT_ERR_SUCCESS || staged.count == previous)
            return (FT_ERR_INVALID_ARGUMENT);
    }
    ft_size_t index = 0;
    while (index < count)
    {
        journal.entries[index] = scratch[index];
        index++;
    }
    journal.count = count;
    return (FT_ERR_SUCCESS);
}
