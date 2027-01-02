#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Persistence/persistence.hpp"

FT_TEST(test_engine_persistence_additional_boundaries)
{
    uint64_t value = 0;
    ft_size_t length = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_read({},0,0,value));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_snapshot({},nullptr,0,length));
    ft_world_edit edits[2] = {{8,1,2},{8,1,3}};
    ft_world_journal source{edits,2,2};
    uint8_t bytes[72]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(source,bytes,72,length));
    ft_world_edit scratch[2]{};
    source.count = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(source,bytes,length,scratch,2));
    FT_ASSERT_EQ(1U, source.count);
    return (1);
}

FT_TEST(test_engine_persistence_upsert)
{
    ft_world_edit entries[1]{};
    ft_world_journal journal{entries, 1, 0};
    uint64_t value = 8;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, world_read(journal, 1, 0, value));
    FT_ASSERT_EQ(8U, value);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_write(journal, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_write(journal, {1, 0, 5}));
    FT_ASSERT_EQ(FT_ERR_FULL, world_write(journal, {1, 1, 7}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_write(journal, {1, 0, UINT64_MAX}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_read(journal, 1, 0, value));
    FT_ASSERT_EQ(UINT64_MAX, value);
    FT_ASSERT_EQ(1U, journal.count);
    return (1);
}

FT_TEST(test_engine_persistence_atomic_restore)
{
    ft_world_edit entries[2]{}, scratch[2]{};
    ft_world_journal journal{entries, 2, 0};
    uint8_t bytes[72]{};
    ft_size_t length = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_write(journal, {9, 3, 10}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_write(journal, {8, 3, UINT64_MAX}));
    FT_ASSERT_EQ(FT_ERR_FULL, world_snapshot(journal, bytes, 71, length));
    FT_ASSERT_EQ(0U, length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, bytes, 72, length));
    FT_ASSERT_EQ(72U, length);
    journal.count = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_write(journal, {2, 2, 2}));
    ft_size_t index = 0;
    while (index < length)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(journal, bytes, index, scratch, 2));
        bytes[index] ^= 1;
        FT_ASSERT_EQ(1, world_restore(journal, bytes, length, scratch, 2) != FT_ERR_SUCCESS);
        bytes[index] ^= 1;
        FT_ASSERT_EQ(1U, journal.count);
        FT_ASSERT_EQ(2U, entries[0].object);
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_FULL, world_restore(journal, bytes, length, scratch, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(journal, bytes, length, entries, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_restore(journal, bytes, length, scratch, 2));
    FT_ASSERT_EQ(2U, journal.count);
    FT_ASSERT_EQ(9U, entries[0].object);
    FT_ASSERT_EQ(UINT64_MAX, entries[1].value);
    journal.count = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, bytes, 72, length));
    journal.count = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_restore(journal, bytes, length, scratch, 2));
    FT_ASSERT_EQ(0U, journal.count);
    return (1);
}

FT_TEST(test_engine_persistence_restore_key_order)
{
    ft_world_edit entries[5] = {{UINT64_MAX, 0, 7}, {4, UINT64_MAX, 9},
        {4, 0, 3}, {1, 0, 5}, {UINT64_MAX, 0, 8}};
    ft_world_edit scratch[6]{};
    ft_world_journal journal{entries, 5, 5};
    uint8_t bytes[144]{};
    ft_size_t length = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, bytes, sizeof(bytes), length));
    entries[0] = {11, 12, 13};
    journal.count = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(journal, bytes, length, scratch, 5));
    FT_ASSERT_EQ(11U, entries[0].object);
    FT_ASSERT_EQ(1U, journal.count);
    journal.count = 5;
    entries[0].object = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, bytes, sizeof(bytes), length));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(journal, bytes, length, scratch, 5));
    entries[0] = {UINT64_MAX, UINT64_MAX, 7};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, bytes, sizeof(bytes), length));
    journal.count = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_restore(journal, bytes, length, scratch, 5));
    uint8_t restored[144]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, restored, sizeof(restored), length));
    ft_size_t index = 0;
    while (index < sizeof(bytes))
    {
        FT_ASSERT_EQ(bytes[index], restored[index]);
        index++;
    }
    return (1);
}

FT_TEST(test_engine_persistence_restore_overlap)
{
    ft_world_edit entries[6] = {{3, 5, 7}, {4, 6, 8}};
    ft_world_edit scratch[4]{};
    ft_world_journal journal{entries, 4, 2};
    uint8_t bytes[72]{};
    ft_size_t length = 0;
    uint8_t *alias = reinterpret_cast<uint8_t *>(entries + 1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_snapshot(journal, alias, 72, length));
    FT_ASSERT_EQ(0U, length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, bytes, 72, length));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(journal, bytes, length, entries + 1, 2));
    FT_ASSERT_EQ(4U, entries[1].object);
    alias = reinterpret_cast<uint8_t *>(scratch);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, alias, 72, length));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(journal, alias, length, scratch + 1, 2));
    ft_world_journal other{scratch + 1, 2, 0};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(other, alias, length, entries, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_restore(journal, bytes, length, entries + 4, 2));
    FT_ASSERT_EQ(8U, entries[1].value);
    return (1);
}

FT_TEST(test_engine_persistence_index)
{
    ft_world_edit entries[4] = {{1, 0, 7}};
    ft_world_edit scratch[4]{};
    ft_world_journal journal{entries, 4, 1};
    ft_edit_link links[4]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_index(journal, links, 4));
    FT_ASSERT_EQ(FT_ERR_FULL, world_index(journal, links, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_write(journal, {1, 1, 12}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_write(journal, {1, 0, 14}));
    FT_ASSERT_EQ(2U, journal.count);
    uint8_t bytes[72]{};
    ft_size_t length = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, bytes, 72, length));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_write(journal, {2, 2, 18}));
    bytes[20] ^= 1;
    FT_ASSERT_EQ(FT_ERR_IO, world_restore(journal, bytes, length, scratch, 4));
    uint64_t value = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_read(journal, 2, 2, value));
    FT_ASSERT_EQ(18U, value);
    bytes[20] ^= 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_restore(journal, bytes, length, scratch, 4));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, world_read(journal, 2, 2, value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_read(journal, 1, 0, value));
    FT_ASSERT_EQ(14U, value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_read(journal, 1, 1, value));
    FT_ASSERT_EQ(12U, value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_index(journal, nullptr, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_read(journal, 1, 1, value));
    return (1);
}

FT_TEST(test_engine_persistence_output_alias)
{
    ft_world_edit entries[2] = {{7, 2, 19}};
    ft_edit_link links[2]{};
    ft_world_journal journal{entries, 2, 1};
    ft_size_t words[6]{};
    uint8_t *bytes = reinterpret_cast<uint8_t *>(words);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_index(journal, links, 2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_snapshot(journal, bytes,
            sizeof(words), journal.count));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_snapshot(journal, bytes,
            sizeof(words), words[5]));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_snapshot(journal, bytes,
            sizeof(words), entries[1].object));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_snapshot(journal, bytes,
            sizeof(words), links[0].head));
    FT_ASSERT_EQ(0U, words[0]);
    FT_ASSERT_EQ(0U, words[5]);
    FT_ASSERT_EQ(1U, journal.count);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_read(journal, 7, 2, entries[0].object));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_read(journal, 7, 2, journal.capacity));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_read(journal, 7, 2, links[1].next));
    uint64_t value = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_read(journal, 7, 2, value));
    FT_ASSERT_EQ(19U, value);
    return (1);
}

FT_TEST(test_engine_persistence_invalid_index_rollback)
{
    ft_world_edit entries[2] = {{7, 2, 19}};
    ft_world_edit scratch[2]{};
    ft_world_journal journal{entries, 2, 1};
    uint8_t bytes[48]{};
    ft_size_t length = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, bytes, sizeof(bytes), length));
    entries[0] = {23, 8, 1};
    journal.count = 0;
    journal.links = reinterpret_cast<ft_edit_link *>(entries);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(journal, bytes, length, scratch, 2));
    FT_ASSERT_EQ(0U, journal.count);
    FT_ASSERT_EQ(23U, entries[0].object);
    FT_ASSERT_EQ(8U, entries[0].property);
    FT_ASSERT_EQ(1U, entries[0].value);
    journal.links = nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_restore(journal, bytes, length, scratch, 2));
    FT_ASSERT_EQ(1U, journal.count);
    FT_ASSERT_EQ(7U, entries[0].object);
    return (1);
}

FT_TEST(test_engine_persistence_journal_storage)
{
    ft_world_edit entry{1, 0, 9};
    ft_world_journal journal{&entry, 1, 0};
    ft_size_t length = 0;
    uint8_t *metadata = reinterpret_cast<uint8_t *>(&journal);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_snapshot(journal, metadata,
            sizeof(journal), length));
    FT_ASSERT_EQ(0U, length);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_index(journal,
            reinterpret_cast<ft_edit_link *>(&journal), 1));
    FT_ASSERT(journal.links == nullptr);
    journal.count = 1;
    ft_size_t words[7]{};
    uint8_t *bytes = reinterpret_cast<uint8_t *>(words);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_snapshot(journal, bytes, sizeof(words), words[6]));
    FT_ASSERT_EQ(48U, words[6]);
    entry.value = 11;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, world_restore(journal, bytes, words[6],
            reinterpret_cast<ft_world_edit *>(&journal), 1));
    FT_ASSERT_EQ(11U, entry.value);
    FT_ASSERT_EQ(1U, journal.count);
    ft_world_edit scratch{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world_restore(journal, bytes, words[6], &scratch, 1));
    FT_ASSERT_EQ(9U, entry.value);
    return (1);
}
