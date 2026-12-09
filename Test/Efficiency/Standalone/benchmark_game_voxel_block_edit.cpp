#include "../../../Modules/Game/game_voxel_chunk.hpp"
#include <chrono>
#include <cstdio>

static int32_t setup_overrides(game_voxel_chunk &chunk, uint32_t count)
{
    if (chunk.initialize() != FT_ERR_SUCCESS)
        return (1);
    for (uint32_t index = 0U; index < count; ++index)
    {
        if (chunk.write_block(index % 16U, index / 256U, (index / 16U) % 16U, 42U)
            != FT_ERR_SUCCESS)
            return (1);
    }
    return (0);
}

static int32_t measure_repeated_edit(const char *fixture, uint32_t count, ft_bool changes)
{
    constexpr uint32_t PASSES = 32768U;
    game_voxel_chunk chunk;
    if (setup_overrides(chunk, count) != 0)
        return (1);
    const auto start = std::chrono::steady_clock::now();
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
    {
        const uint32_t index = pass % count;
        const uint32_t block_id = changes ? 43U + (pass / count) % 2U : 42U;
        if (chunk.write_block(index % 16U, index / 256U, (index / 16U) % 16U, block_id)
            != FT_ERR_SUCCESS)
            return (1);
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    const uint64_t expected_revision = count + (changes ? PASSES : 0U);
    if (chunk.get_player_override_count() != count || chunk.get_revision() != expected_revision)
        return (1);
    uint64_t checksum = 0U;
    for (uint32_t index = 0U; index < count; ++index)
    {
        game_voxel_block_override edit;
        if (chunk.get_player_override(index, &edit) != FT_ERR_SUCCESS)
            return (1);
        checksum = checksum * 31U + edit.local_index + edit.current_block_id;
    }
    std::printf("%s ns=%.3f revision=%" FT_PRIu64 " checksum=%" FT_PRIu64 "\n",
        fixture, elapsed / PASSES, expected_revision, checksum);
    return (0);
}

static int32_t measure_generated_edit(const char *fixture, uint32_t override_count,
    ft_bool changes)
{
    constexpr uint32_t PASSES = 32768U;
    constexpr int32_t Y = 48;
    game_voxel_chunk chunk;
    if (setup_overrides(chunk, override_count) != 0)
        return (1);
    for (int32_t x = 0; x < GAME_VOXEL_CHUNK_WIDTH; ++x)
    {
        if (chunk.write_generated_block(x, Y, 0, 7U) != FT_ERR_SUCCESS)
            return (1);
    }
    const auto start = std::chrono::steady_clock::now();
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
    {
        const int32_t x = static_cast<int32_t>((pass / 2U) % 16U);
        const uint32_t block_id = changes && pass % 2U == 0U ? GAME_VOXEL_AIR_BLOCK : 7U;
        if (chunk.write_block(x, Y, 0, block_id) != FT_ERR_SUCCESS)
            return (1);
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    const uint64_t expected_revision = override_count + (changes ? PASSES : 0U);
    if (chunk.get_player_override_count() != override_count || chunk.get_revision() != expected_revision)
        return (1);
    uint64_t checksum = 0U;
    for (int32_t x = 0; x < GAME_VOXEL_CHUNK_WIDTH; ++x)
    {
        uint32_t block_id = 0U;
        if (chunk.read_block(x, Y, 0, &block_id) != FT_ERR_SUCCESS || block_id != 7U)
            return (1);
        checksum = checksum * 31U + block_id;
    }
    std::printf("%s ns=%.3f revision=%" FT_PRIu64 " checksum=%" FT_PRIu64 "\n",
        fixture, elapsed / PASSES, expected_revision, checksum);
    return (0);
}

int main()
{
    if (measure_repeated_edit("repeat-linear", 192U, FT_FALSE) != 0
        || measure_repeated_edit("repeat-indexed", 4096U, FT_FALSE) != 0
        || measure_repeated_edit("rewrite-linear", 192U, FT_TRUE) != 0
        || measure_repeated_edit("rewrite-indexed", 4096U, FT_TRUE) != 0
        || measure_generated_edit("repeat-pristine", 0U, FT_FALSE) != 0
        || measure_generated_edit("repeat-generated", 192U, FT_FALSE) != 0)
        return (1);
    return (measure_generated_edit("break-restore", 192U, FT_TRUE));
}
