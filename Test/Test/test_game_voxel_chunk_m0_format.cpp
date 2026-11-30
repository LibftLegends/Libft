#include "../../Modules/Game/game_voxel_chunk.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_game_voxel_chunk_biome_id_defaults_to_zero_and_is_settable)
{
    game_voxel_chunk value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(0U, value.get_biome_id());
    value.set_biome_id(4U);
    FT_ASSERT_EQ(4U, value.get_biome_id());
    return (1);
}

FT_TEST(test_game_voxel_chunk_player_override_replaces_and_restores)
{
    game_voxel_chunk value;
    game_voxel_block_override override_value;
    uint32_t block_id;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_generated_block(3, 4, 5, 7U));
    FT_ASSERT_EQ(FT_FALSE, value.is_block_player_modified(3, 4, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_block(3, 4, 5, 9U));
    FT_ASSERT_EQ(1U, value.get_player_override_count());
    FT_ASSERT_EQ(FT_TRUE, value.is_block_player_modified(3, 4, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_generated_block(3, 4, 5,
        &block_id));
    FT_ASSERT_EQ(7U, block_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_player_override(0U,
        &override_value));
    FT_ASSERT_EQ(7U, override_value.generated_block_id);
    FT_ASSERT_EQ(9U, override_value.current_block_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_block(3, 4, 5, 11U));
    FT_ASSERT_EQ(1U, value.get_player_override_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.read_block(3, 4, 5, &block_id));
    FT_ASSERT_EQ(11U, block_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_block(3, 4, 5, 7U));
    FT_ASSERT_EQ(0U, value.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, value.is_block_player_modified(3, 4, 5));
    return (1);
}

FT_TEST(test_game_voxel_chunk_same_block_write_preserves_revision_and_override)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_generated_block(3, 4, 5, 7U));
    chunk.clear_dirty();
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(3, 4, 5, 7U));
    FT_ASSERT_EQ(FT_TRUE, chunk.is_generation_protected());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(3, 4, 5, 9U));
    chunk.clear_dirty();
    cma_set_alloc_limit(1U);
    const int32_t repeated = chunk.write_block(3, 4, 5, 9U);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, repeated);
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(1U, chunk.get_revision());
    FT_ASSERT_EQ(1U, chunk.get_player_override_count());
    game_voxel_block_override edit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.get_player_override(0U, &edit));
    FT_ASSERT_EQ(7U, edit.generated_block_id);
    FT_ASSERT_EQ(9U, edit.current_block_id);
    return (1);
}

FT_TEST(test_game_voxel_chunk_generation_preserves_player_override)
{
    game_voxel_chunk value;
    game_voxel_block_override override_value;
    uint32_t block_id;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_generated_block(1, 2, 3, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_block(1, 2, 3, 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_generated_block(1, 2, 3, 6U));
    FT_ASSERT_EQ(1U, value.get_player_override_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(8U, block_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_generated_block(1, 2, 3,
        &block_id));
    FT_ASSERT_EQ(6U, block_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_player_override(0U,
        &override_value));
    FT_ASSERT_EQ(6U, override_value.generated_block_id);
    FT_ASSERT_EQ(8U, override_value.current_block_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_generated_block(1, 2, 3, 8U));
    FT_ASSERT_EQ(0U, value.get_player_override_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(8U, block_id);
    return (1);
}

FT_TEST(test_game_voxel_chunk_serialization_round_trips_overrides)
{
    game_voxel_chunk value;
    game_voxel_chunk restored_value;
    game_voxel_block_override override_value;
    ft_byte_buffer buffer;
    uint32_t block_id;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored_value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    value.set_biome_id(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_generated_block(6, 70, 4, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_block(6, 70, 4, 12U));
    FT_ASSERT_EQ(1U, value.get_revision());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.serialize(buffer));
    ft_byte_buffer fixed;
    constexpr uint32_t PREFIX = 0x12345678U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixed.initialize(buffer.size() + sizeof(PREFIX), FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixed.append_u32_le(PREFIX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixed.set_read_position(2U));
    const uint8_t *fixed_storage = fixed.data();
    cma_set_alloc_limit(1U);
    const int32_t fixed_status = value.serialize(fixed);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixed_status);
    FT_ASSERT_EQ(fixed_storage, fixed.data());
    FT_ASSERT_EQ(2U, fixed.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(fixed.data() + sizeof(PREFIX), buffer.data(), buffer.size()));
    FT_ASSERT_EQ(FT_ERR_FULL, value.serialize(fixed));
    FT_ASSERT_EQ(buffer.size() + sizeof(PREFIX), fixed.size());
    FT_ASSERT_EQ(2U, fixed.read_position());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixed.reset_read_position());
    uint32_t prefix = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixed.read_u32_le(&prefix));
    FT_ASSERT_EQ(PREFIX, prefix);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored_value.deserialize(buffer));
    FT_ASSERT_EQ(2U, restored_value.get_biome_id());
    FT_ASSERT_EQ(1U, restored_value.get_revision());
    FT_ASSERT_EQ(1U, restored_value.get_player_override_count());
    FT_ASSERT_EQ(FT_TRUE, restored_value.is_block_player_modified(6, 70, 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored_value.read_block(6, 70, 4,
        &block_id));
    FT_ASSERT_EQ(12U, block_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored_value.get_player_override(0U,
        &override_value));
    FT_ASSERT_EQ(10U, override_value.generated_block_id);
    FT_ASSERT_EQ(12U, override_value.current_block_id);
    return (1);
}

FT_TEST(test_game_voxel_chunk_revision_changes_only_for_player_changes)
{
    game_voxel_chunk value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(0U, value.get_revision());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_generated_block(0, 0, 0, 1U));
    FT_ASSERT_EQ(0U, value.get_revision());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_block(0, 0, 0, 2U));
    FT_ASSERT_EQ(1U, value.get_revision());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.write_block(0, 0, 0, 1U));
    FT_ASSERT_EQ(2U, value.get_revision());
    return (1);
}

FT_TEST(test_game_voxel_chunk_override_batches_preserve_format)
{
    game_voxel_chunk source;
    game_voxel_chunk restored;
    ft_byte_buffer buffer;
    ft_byte_buffer duplicate;
    uint32_t index;
    uint32_t block_id;
    ft_size_t tail_offset;
    constexpr uint32_t OVERRIDE_COUNT = 70U;
    constexpr uint32_t RECORD_BYTES = 10U;
    const uint8_t first_record[RECORD_BYTES] = {
        0U, 0U, 0U, 0U, 0U, 0U, 0x04U, 0x03U, 0x02U, 0x01U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, duplicate.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.initialize());
    index = 0U;
    while (index < OVERRIDE_COUNT)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_block(
            static_cast<int32_t>(index % GAME_VOXEL_CHUNK_WIDTH), 0,
            static_cast<int32_t>(index / GAME_VOXEL_CHUNK_WIDTH), 0x01020304U));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize(buffer));
    tail_offset = buffer.size() - OVERRIDE_COUNT * RECORD_BYTES;
    index = 0U;
    while (index < RECORD_BYTES)
    {
        FT_ASSERT_EQ(first_record[index], buffer.data()[tail_offset + index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.deserialize(buffer));
    FT_ASSERT_EQ(OVERRIDE_COUNT, restored.get_player_override_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.read_block(5, 0, 4, &block_id));
    FT_ASSERT_EQ(0x01020304U, block_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, duplicate.append(buffer.data(),
        buffer.size() - RECORD_BYTES));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, duplicate.append(first_record, RECORD_BYTES));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, restored.deserialize(duplicate));
    FT_ASSERT_EQ(OVERRIDE_COUNT, restored.get_player_override_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.read_block(5, 0, 4, &block_id));
    FT_ASSERT_EQ(0x01020304U, block_id);
    return (1);
}

FT_TEST(test_game_voxel_chunk_override_membership_survives_growth_copy_and_load)
{
    game_voxel_chunk source;
    game_voxel_chunk copied;
    game_voxel_chunk restored;
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    uint32_t index = 0U;
    while (index < 300U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_block(index % 16U, index / 256U,
            (index / 16U) % 16U, 42U));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied.initialize(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied.serialize(bytes));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.deserialize(bytes));
    FT_ASSERT_EQ(FT_TRUE, restored.is_block_player_modified(11, 1, 2));
    FT_ASSERT_EQ(FT_FALSE, restored.is_block_player_modified(12, 1, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.write_block(0, 0, 0, GAME_VOXEL_AIR_BLOCK));
    FT_ASSERT_EQ(FT_FALSE, restored.is_block_player_modified(0, 0, 0));
    FT_ASSERT_EQ(FT_TRUE, restored.is_block_player_modified(1, 0, 0));
    game_voxel_block_override first;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.get_player_override(0U, &first));
    FT_ASSERT_EQ(1U, first.local_index);
    index = 7U;
    while (index < 300U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.write_block(index % 16U, index / 256U,
            (index / 16U) % 16U, GAME_VOXEL_AIR_BLOCK));
        index += 7U;
    }
    index = 0U;
    while (index < 300U)
    {
        const ft_bool expected = (index % 7U != 0U);
        FT_ASSERT_EQ(expected, restored.is_block_player_modified(index % 16U, index / 256U,
            (index / 16U) % 16U));
        ++index;
    }
    while (index < 620U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.write_block(index % 16U, index / 256U,
            (index / 16U) % 16U, 42U));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.clear());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.serialize(bytes));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied.deserialize(bytes));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied.get_player_override(0U, &first));
    FT_ASSERT_EQ(1U, first.local_index);
    const uint32_t last_index = copied.get_player_override_count() - 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied.get_player_override(last_index, &first));
    FT_ASSERT_EQ(619U, first.local_index);
    FT_ASSERT_EQ(FT_FALSE, copied.is_block_player_modified(7, 0, 0));
    return (1);
}

FT_TEST(test_game_voxel_chunk_compaction_preserves_indices_and_order)
{
    uint32_t removed = 16U;
    while (removed <= 64U)
    {
        game_voxel_chunk chunk;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
        uint32_t index = 0U;
        while (index < 256U)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(index % 16U, 0, index / 16U, 42U));
            ++index;
        }
        index = 0U;
        while (index < removed)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(index % 16U, 0,
                    index / 16U, GAME_VOXEL_AIR_BLOCK));
            ++index;
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
        const int32_t result = chunk.write_block(0, 0, 0, 87U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
        FT_ASSERT_EQ(257U - removed, chunk.get_player_override_count());
        game_voxel_block_override entry;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.get_player_override(256U - removed, &entry));
        FT_ASSERT_EQ(0U, entry.local_index);
        FT_ASSERT_EQ(87U, entry.current_block_id);
        FT_ASSERT_EQ(FT_FALSE, chunk.is_block_player_modified(1, 0, 0));
        index = removed;
        while (index < 256U)
        {
            FT_ASSERT_EQ(FT_TRUE, chunk.is_block_player_modified(index % 16U, 0, index / 16U));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.get_player_override(index - removed, &entry));
            FT_ASSERT_EQ(index, entry.local_index);
            ++index;
        }
        removed *= 4U;
    }
    return (1);
}

FT_TEST(test_game_voxel_chunk_migrates_version_four_history)
{
    game_voxel_chunk source_chunk;
    game_voxel_chunk restored_chunk;
    ft_byte_buffer serialized;
    ft_byte_buffer legacy;
    const uint8_t *serialized_data;
    ft_size_t legacy_prefix_size;
    uint32_t block_id;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_chunk.write_generated_block(
        3, 4, 5, 77U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, serialized.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_chunk.serialize(serialized));
    legacy_prefix_size = serialized.size() - 12U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, serialized.view(0U, serialized.size(),
        &serialized_data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, legacy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, legacy.append(serialized_data, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, legacy.append_u32_le(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, legacy.append(serialized_data + 8U,
        legacy_prefix_size - 8U));
    uint8_t old_journal[48]{};
    old_journal[0] = 1U;
    old_journal[47] = 2U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, legacy.append_u32_le(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, legacy.append(old_journal, sizeof(old_journal)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, legacy.append_u32_le(0x11223344U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored_chunk.deserialize(legacy));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored_chunk.read_block(3, 4, 5,
        &block_id));
    FT_ASSERT_EQ(77U, block_id);
    FT_ASSERT_EQ(0U, restored_chunk.get_player_override_count());
    FT_ASSERT_EQ(0U, restored_chunk.get_revision());
    uint32_t following_value = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, legacy.read_u32_le(&following_value));
    FT_ASSERT_EQ(0x11223344U, following_value);
    return (1);
}

FT_TEST(test_game_voxel_chunk_deserialize_failure_preserves_destination)
{
    game_voxel_chunk destination_chunk;
    game_voxel_chunk source_chunk;
    ft_byte_buffer serialized;
    ft_byte_buffer truncated;
    const uint8_t *serialized_data;
    uint32_t block_id;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_chunk.write_block(
        1, 2, 3, 91U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_chunk.write_generated_block(
        4, 5, 6, 92U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, serialized.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_chunk.serialize(serialized));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, serialized.view(0U,
        serialized.size() - 1U, &serialized_data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, truncated.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, truncated.append(serialized_data,
        serialized.size() - 1U));
    FT_ASSERT_NEQ(FT_ERR_SUCCESS, destination_chunk.deserialize(truncated));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_chunk.read_block(1, 2, 3,
        &block_id));
    FT_ASSERT_EQ(91U, block_id);
    return (1);
}

FT_TEST(test_game_voxel_chunk_bounded_header_validates_before_allocation)
{
    constexpr ft_size_t PREFIX_BYTES = 8U;
    constexpr ft_size_t HEADER_BYTES = PREFIX_BYTES + 30U;
    game_voxel_chunk destination;
    game_voxel_chunk source;
    ft_byte_buffer payload;
    uint8_t invalid_metadata[HEADER_BYTES]{};
    uint8_t invalid_prefix[PREFIX_BYTES]{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    destination.set_biome_id(89U);
    const t_pt_rwlock *destination_lock = destination._access_lock;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize(payload));
    const uint8_t *bytes = payload.data();
    const ft_size_t size = payload.size();
    FT_ASSERT(size >= HEADER_BYTES);
    ft_memcpy(invalid_metadata, bytes, HEADER_BYTES);
    invalid_metadata[PREFIX_BYTES + 1U] = 2U;

    cma_set_alloc_limit(1U);
    const int32_t bad_magic = destination.deserialize_view(invalid_prefix, PREFIX_BYTES);
    const int32_t short_prefix = destination.deserialize_view(bytes, PREFIX_BYTES - 1U);
    const int32_t short_metadata = destination.deserialize_view(bytes, HEADER_BYTES - 1U);
    const int32_t bad_flag = destination.deserialize_view(invalid_metadata, HEADER_BYTES);
    const int32_t cannot_allocate = destination.deserialize_view(bytes, size);
    cma_set_alloc_limit(0U);

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bad_magic);
    FT_ASSERT_EQ(FT_ERR_IO, short_prefix);
    FT_ASSERT_EQ(FT_ERR_IO, short_metadata);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bad_flag);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cannot_allocate);
    FT_ASSERT_EQ(89U, destination.get_biome_id());
    FT_ASSERT_EQ(destination_lock, destination._access_lock);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.deserialize_view(bytes, size));
    FT_ASSERT_EQ(source.get_biome_id(), destination.get_biome_id());
    FT_ASSERT_EQ(destination_lock, destination._access_lock);
    return (1);
}
