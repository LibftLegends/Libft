#include "../../../Modules/Game/game_voxel_chunk.hpp"
#include <array>
#include <chrono>
#include <cstdio>

static constexpr uint32_t SAMPLE_BLOCKS = 2048U;

template <typename Reader>
static int32_t measure_block_reads(const char *fixture, const char *operation,
    const std::array<uint32_t, SAMPLE_BLOCKS> &expected, Reader read)
{
    constexpr uint32_t PASSES = 65536U;
    uint64_t checksum = 0U;
    const auto start = std::chrono::steady_clock::now();
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
    {
        const uint32_t index = (pass * 167U) % SAMPLE_BLOCKS;
        uint32_t block_id = 0U;
        if (!read(index, block_id))
            return (1);
        checksum = checksum * 31U + block_id;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    uint64_t reference = 0U;
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
        reference = reference * 31U + expected[(pass * 167U) % SAMPLE_BLOCKS];
    if (checksum != reference)
        return (1);
    std::printf("%s-%s ns=%.3f checksum=%" FT_PRIu64 "\n",
        fixture, operation, elapsed / PASSES, checksum);
    return (0);
}

static int32_t measure_chunk(const char *fixture, uint32_t override_count, ft_bool restore)
{
    game_voxel_chunk chunk;
    if (chunk.initialize() != FT_ERR_SUCCESS)
        return (1);
    std::array<uint32_t, SAMPLE_BLOCKS> generated{};
    std::array<uint32_t, SAMPLE_BLOCKS> modified{};
    for (uint32_t index = 0U; index < SAMPLE_BLOCKS; ++index)
    {
        if (index % 4U != 0U)
            generated[index] = 1U + index % 6U;
        if (chunk.write_generated_block(index % 16U, index / 256U, (index / 16U) % 16U,
                generated[index]) != FT_ERR_SUCCESS)
            return (1);
    }
    auto live = generated;
    for (uint32_t change = 0U; change < override_count; ++change)
    {
        const uint32_t index = (change * 23U) % SAMPLE_BLOCKS;
        if (chunk.write_block(index % 16U, index / 256U, (index / 16U) % 16U, 88U)
            != FT_ERR_SUCCESS)
            return (1);
        live[index] = 88U;
        modified[index] = 1U;
    }
    if (restore)
    {
        for (uint32_t change = 0U; change < override_count; ++change)
        {
            const uint32_t index = (change * 23U) % SAMPLE_BLOCKS;
            if (chunk.write_block(index % 16U, index / 256U, (index / 16U) % 16U,
                    generated[index]) != FT_ERR_SUCCESS)
                return (1);
        }
        live = generated;
        modified.fill(0U);
    }

    if (measure_block_reads(fixture, "current", live, [&](uint32_t index, uint32_t &result)
        {
            return (chunk.read_block(index % 16U, index / 256U,
                (index / 16U) % 16U, &result) == FT_ERR_SUCCESS);
        }) != 0
        || measure_block_reads(fixture, "generated", generated, [&](uint32_t index, uint32_t &result)
        {
            return (chunk.get_generated_block(index % 16U, index / 256U,
                (index / 16U) % 16U, &result) == FT_ERR_SUCCESS);
        }) != 0)
        return (1);
    return (measure_block_reads(fixture, "modified", modified, [&](uint32_t index, uint32_t &result)
        {
            result = chunk.is_block_player_modified(index % 16U, index / 256U, (index / 16U) % 16U);
            return (FT_TRUE);
        }));
}

int main()
{
    if (measure_chunk("generated", 0U, FT_FALSE) != 0
        || measure_chunk("linear", 40U, FT_FALSE) != 0
        || measure_chunk("indexed", 512U, FT_FALSE) != 0)
        return (1);
    return (measure_chunk("restored", 512U, FT_TRUE));
}
