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
