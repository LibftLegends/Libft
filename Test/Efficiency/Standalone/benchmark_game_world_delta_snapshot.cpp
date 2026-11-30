#include "../../../Modules/Game/game_world_delta.hpp"
#include "../../../Modules/Game/game_voxel_chunk.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

static int32_t measure_snapshot(uint32_t edits, ft_bool cold_output, ft_bool grow_output,
    ft_bool raw_chunk)
{
    constexpr uint32_t PASSES = 256U;
    constexpr uint32_t CHUNK_BLOCKS = GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_HEIGHT
        * GAME_VOXEL_CHUNK_DEPTH;
    game_voxel_chunk chunk;
    ft_byte_buffer buffer;
    if (chunk.initialize() != FT_ERR_SUCCESS || buffer.initialize() != FT_ERR_SUCCESS)
        return (1);
    const auto encode = [&]() -> int32_t
    {
        if (raw_chunk)
            return (chunk.serialize(buffer));
        return (game_world_delta_snapshot_serialize(chunk, buffer));
    };
    uint32_t edit = 0U;
    while (edit < edits)
    {
        const uint32_t coordinate = (edit * 1549U) % CHUNK_BLOCKS;
        if (chunk.write_block(coordinate & 15U, coordinate >> 8U,
                (coordinate >> 4U) & 15U, 2U + edit % 5U) != FT_ERR_SUCCESS)
            return (1);
        ++edit;
    }
    ft_size_t starting_capacity = 0U;
    if (grow_output)
    {
        if (encode() != FT_ERR_SUCCESS)
            return (1);
        starting_capacity = buffer.size() - 1U;
    }
    uint32_t pass = 0U;
    ft_size_t allocations_before = 0U;
    ft_size_t allocations_after = 0U;
    if (cma_get_stats(&allocations_before, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    const auto start = std::chrono::steady_clock::now();
    while (pass < PASSES)
    {
        if ((cold_output || grow_output) && (buffer.destroy() != FT_ERR_SUCCESS
            || buffer.initialize(starting_capacity, FT_FALSE) != FT_ERR_SUCCESS))
            return (1);
        if (buffer.clear() != FT_ERR_SUCCESS || encode() != FT_ERR_SUCCESS)
            return (1);
        ++pass;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    if (cma_get_stats(&allocations_after, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    game_voxel_chunk restored;
    if (restored.initialize() != FT_ERR_SUCCESS)
        return (1);
    pass = 0U;
    const auto decode_start = std::chrono::steady_clock::now();
    while (pass < PASSES)
    {
        if (buffer.reset_read_position() != FT_ERR_SUCCESS)
            return (1);
        int32_t decode_result;
        if (raw_chunk)
            decode_result = restored.deserialize(buffer);
        else
            decode_result = game_world_delta_snapshot_deserialize(restored, buffer);
        if (decode_result != FT_ERR_SUCCESS)
            return (1);
        ++pass;
    }
    const double decode_elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - decode_start).count();
    const uint8_t *wire = buffer.data();
    const ft_size_t size = buffer.size();
    if (buffer.read_position() != size || restored.get_revision() != chunk.get_revision()
        || restored.get_player_override_count() != edits)
        return (1);
    uint64_t checksum = 0U;
    ft_size_t index = 0U;
    while (index < size)
    {
        checksum = checksum * 31U + wire[index];
        ++index;
    }
    std::printf("edits %" PRIu32 " encode %.2f us/frame decode %.2f us/frame bytes=%" PRIu64
        " checksum=%" PRIu64 " allocations=%" FT_PRIu64 "\n",
        edits, elapsed / PASSES, decode_elapsed / PASSES, static_cast<uint64_t>(size), checksum,
        allocations_after - allocations_before);
    return (0);
}

int main(int argument_count, char **arguments)
{
    ft_bool cold_output = FT_FALSE;
    ft_bool grow_output = FT_FALSE;
    ft_bool raw_chunk = FT_FALSE;
    int32_t index = 1;
    while (index < argument_count)
    {
        const char *argument = arguments[index++];
        if (ft_strcmp(argument, "--cold") == 0)
            cold_output = FT_TRUE;
        else if (ft_strcmp(argument, "--grow") == 0)
            grow_output = FT_TRUE;
        else if (ft_strcmp(argument, "--chunk") == 0)
            raw_chunk = FT_TRUE;
        else
            return (1);
    }
    if (cold_output && grow_output)
        return (1);
    if (raw_chunk && measure_snapshot(0U, cold_output, grow_output, raw_chunk) != 0)
        return (1);
    if (measure_snapshot(2U, cold_output, grow_output, raw_chunk) != 0
        || measure_snapshot(4096U, cold_output, grow_output, raw_chunk) != 0)
        return (1);
    return (0);
}
