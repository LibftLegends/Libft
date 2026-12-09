#include "../../../Modules/Game/game_voxel_chunk.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

static int32_t measure_decode(uint32_t sections, uint32_t palette_size, ft_bool bounded)
{
    constexpr uint32_t PASSES = 256U;
    constexpr uint32_t CHUNK_BLOCKS = GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_DEPTH
        * GAME_VOXEL_CHUNK_HEIGHT;
    game_voxel_chunk source;
    game_voxel_chunk decoded;
    ft_byte_buffer buffer;
    if (source.initialize() != FT_ERR_SUCCESS || decoded.initialize() != FT_ERR_SUCCESS
        || buffer.initialize() != FT_ERR_SUCCESS)
        return (1);
    uint32_t section = 0U;
    while (section < sections)
    {
        uint32_t index = 0U;
        while (index < GAME_VOXEL_SECTION_BLOCKS)
        {
            const uint32_t block_id = (index / 3U + index / 17U) % palette_size;
            const int32_t local_x = static_cast<int32_t>(index % GAME_VOXEL_CHUNK_WIDTH);
            const int32_t local_z = static_cast<int32_t>((index / GAME_VOXEL_CHUNK_WIDTH)
                % GAME_VOXEL_CHUNK_DEPTH);
            const int32_t local_y = static_cast<int32_t>(section * GAME_VOXEL_SECTION_EDGE
                + index / (GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_DEPTH));
            if (source.write_generated_block(local_x, local_y, local_z, block_id) != FT_ERR_SUCCESS)
                return (1);
            ++index;
        }
        if (static_cast<uint32_t>(source.get_section(static_cast<uint8_t>(section)).get_palette_size()) != palette_size)
            return (1);
        ++section;
    }
    if (source.serialize(buffer) != FT_ERR_SUCCESS)
        return (1);
    const ft_size_t wire_size = buffer.size();
#ifdef LIBFT_TEST_BUILD
    const uint8_t *wire = buffer.data();
#endif
    uint32_t pass = 0U;
    const auto started = std::chrono::steady_clock::now();
    while (pass < PASSES)
    {
#ifdef LIBFT_TEST_BUILD
        if (bounded)
        {
            if (decoded.deserialize_view(wire, wire_size) != FT_ERR_SUCCESS)
                return (1);
        }
        else
#endif
        if (buffer.reset_read_position() != FT_ERR_SUCCESS
            || decoded.deserialize(buffer) != FT_ERR_SUCCESS)
            return (1);
        ++pass;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - started).count() / PASSES;
    if (!bounded && buffer.read_position() != wire_size)
        return (1);
    uint32_t expected[CHUNK_BLOCKS];
    uint32_t actual[CHUNK_BLOCKS];
    if (source.copy_blocks(expected, CHUNK_BLOCKS) != FT_ERR_SUCCESS
        || decoded.copy_blocks(actual, CHUNK_BLOCKS) != FT_ERR_SUCCESS)
        return (1);
    uint64_t checksum = 0U;
    uint32_t cell = 0U;
    while (cell < CHUNK_BLOCKS)
    {
        if (actual[cell] != expected[cell])
            return (1);
        checksum = checksum * 31U + actual[cell];
        ++cell;
    }
    std::printf("sections=%" PRIu32 " palette=%" PRIu32 " us=%.3f checksum=%" PRIu64 "\n",
        sections, palette_size, elapsed, checksum);
    return (0);
}

int main(int argument_count, char **arguments)
{
    ft_bool bounded = FT_FALSE;
    if (argument_count != 1)
    {
#ifdef LIBFT_TEST_BUILD
        if (argument_count != 2 || ft_strcmp(arguments[1], "--bounded") != 0)
            return (1);
        bounded = FT_TRUE;
#else
        (void)arguments;
        return (1);
#endif
    }
    if (measure_decode(0U, 2U, bounded) != 0 || measure_decode(1U, 2U, bounded) != 0
        || measure_decode(8U, 16U, bounded) != 0 || measure_decode(16U, 16U, bounded) != 0)
        return (1);
    return (measure_decode(8U, 256U, bounded));
}
