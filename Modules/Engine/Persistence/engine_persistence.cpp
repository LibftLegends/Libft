#include "persistence.hpp"
#include <algorithm>

static ft_bool overlaps(const void *first, ft_size_t first_size,
    const void *second, ft_size_t second_size) noexcept
{
    if (!first_size || !second_size)
        return (FT_FALSE);
    uintptr_t left = reinterpret_cast<uintptr_t>(first);
    uintptr_t right = reinterpret_cast<uintptr_t>(second);
    if (left < right)
        return (right - left < first_size);
    return (left - right < second_size);
}

static ft_bool valid_storage(const ft_world_journal &journal, const ft_edit_link *links) noexcept
{
    if (!journal.entries || journal.count > journal.capacity
        || journal.capacity > (UINT64_MAX - 24) / 24)
        return (FT_FALSE);
    const ft_size_t entries_size = journal.capacity * sizeof(ft_world_edit);
    const ft_size_t links_size = journal.capacity * sizeof(ft_edit_link);
    if (overlaps(&journal, sizeof(journal), journal.entries, entries_size))
        return (FT_FALSE);
    return (!links || (!overlaps(links, links_size, journal.entries, entries_size)
            && !overlaps(links, links_size, &journal, sizeof(journal))));
}

static ft_bool overlaps_journal(const ft_world_journal &journal,
    const void *data, ft_size_t size) noexcept
{
    return (overlaps(data, size, &journal, sizeof(journal))
        || overlaps(data, size, journal.entries, journal.capacity * sizeof(ft_world_edit))
        || (journal.links && overlaps(data, size, journal.links,
                journal.capacity * sizeof(ft_edit_link))));
}

static ft_size_t edit_bucket(const ft_world_journal &journal,
    uint64_t object, uint64_t property) noexcept
{
    uint64_t key = object ^ (property * 0x9e3779b97f4a7c15ULL);
    key = (key ^ (key >> 30)) * 0xbf58476d1ce4e5b9ULL;
    return ((key ^ (key >> 27)) % journal.capacity);
}

static ft_size_t find_edit(const ft_world_journal &journal,
    uint64_t object, uint64_t property) noexcept
{
    ft_size_t index = 0;
    if (journal.links && journal.count)
        index = journal.links[edit_bucket(journal, object, property)].head;
    while (index < journal.count)
    {
        const ft_world_edit &entry = journal.entries[index];
        if (entry.object == object && entry.property == property)
            return (index);
        if (journal.links)
            index = journal.links[index].next;
        else
            index++;
    }
    return (journal.count);
}

static void link_edit(ft_world_journal &journal, ft_size_t index) noexcept
{
    const ft_world_edit &entry = journal.entries[index];
    ft_edit_link &bucket = journal.links[edit_bucket(journal, entry.object, entry.property)];
    journal.links[index].next = bucket.head;
    bucket.head = index;
    return ;
}

int32_t world_index(ft_world_journal &journal, ft_edit_link *links,
    ft_size_t capacity) noexcept
{
    if (!valid_storage(journal, links) || (!links && capacity))
        return (FT_ERR_INVALID_ARGUMENT);
    if (links && capacity < journal.capacity)
        return (FT_ERR_FULL);
    journal.links = links;
    if (!links)
        return (FT_ERR_SUCCESS);
    ft_size_t index = 0;
    while (index < journal.capacity)
        links[index++].head = journal.capacity;
    index = 0;
    while (index < journal.count)
        link_edit(journal, index++);
    return (FT_ERR_SUCCESS);
}

int32_t world_read(const ft_world_journal &journal, uint64_t object,
    uint64_t property, uint64_t &value) noexcept
{
    if (!valid_storage(journal, journal.links) || !object
        || overlaps_journal(journal, &value, sizeof(value)))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = find_edit(journal, object, property);
    if (index == journal.count)
        return (FT_ERR_NOT_FOUND);
    value = journal.entries[index].value;
    return (FT_ERR_SUCCESS);
}

int32_t world_write(ft_world_journal &journal, ft_world_edit edit) noexcept
{
    if (!valid_storage(journal, journal.links) || !edit.object)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = find_edit(journal, edit.object, edit.property);
    if (index == journal.count)
    {
        if (index == journal.capacity)
            return (FT_ERR_FULL);
        journal.entries[index] = edit;
        if (journal.links)
            link_edit(journal, index);
        journal.count++;
    }
    else
        journal.entries[index].value = edit.value;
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

static ft_bool edit_before(const ft_world_edit &left, const ft_world_edit &right) noexcept
{
    if (left.object != right.object)
        return (left.object < right.object);
    return (left.property < right.property);
}

int32_t world_snapshot(const ft_world_journal &journal, uint8_t *buffer,
    ft_size_t capacity, ft_size_t &written) noexcept
{
    if (!valid_storage(journal, journal.links) || !buffer)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t length = 24 + 24 * journal.count;
    if (length > capacity)
        return (FT_ERR_FULL);
    if (overlaps_journal(journal, buffer, length)
        || overlaps_journal(journal, &written, sizeof(written))
        || overlaps(buffer, length, &written, sizeof(written)))
        return (FT_ERR_INVALID_ARGUMENT);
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
    if (!valid_storage(journal, journal.links) || !buffer || !scratch || scratch == journal.entries
        || length < 24 || decode(buffer) != 0x01444c524f57ULL
        || (length - 24) % 24 || decode(buffer + 8) != (length - 24) / 24)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t count = decode(buffer + 8);
    if (count > journal.capacity || count > capacity)
        return (FT_ERR_FULL);
    const ft_size_t scratch_size = count * sizeof(ft_world_edit);
    if (overlaps_journal(journal, buffer, length)
        || overlaps_journal(journal, scratch, scratch_size)
        || overlaps(buffer, length, scratch, scratch_size))
        return (FT_ERR_INVALID_ARGUMENT);
    if (decode(buffer + length - 8) != checksum(buffer, length - 8))
        return (FT_ERR_IO);
    ft_size_t index = 0;
    while (index < count)
    {
        const uint8_t *source = buffer + 16 + index * 24;
        uint64_t object = decode(source);
        if (!object)
            return (FT_ERR_INVALID_ARGUMENT);
        scratch[index] = {object, decode(source + 8), index};
        index++;
    }
    std::sort(scratch, scratch + count, edit_before);
    index = 1;
    while (index < count)
    {
        if (!edit_before(scratch[index - 1], scratch[index]))
            return (FT_ERR_INVALID_ARGUMENT);
        index++;
    }
    // The value field holds the original position until all keys are valid.
    index = 0;
    while (index < count)
    {
        const ft_world_edit &key = scratch[index++];
        ft_size_t position = key.value;
        journal.entries[position] = {key.object, key.property, decode(buffer + 32 + position * 24)};
    }
    journal.count = count;
    if (journal.links)
        return (world_index(journal, journal.links, journal.capacity));
    return (FT_ERR_SUCCESS);
}
