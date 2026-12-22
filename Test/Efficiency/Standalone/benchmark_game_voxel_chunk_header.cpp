#include "../../../Modules/Game/game_voxel_chunk.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <chrono>
#include <cstdio>

static int32_t measure_header(game_voxel_chunk &loaded, ft_byte_buffer &payload,
    const char *fixture, int32_t expected_status, ft_size_t input_offset)
{
    constexpr uint32_t PASSES = 4096U;
    ft_size_t allocations_before = 0U;
    ft_size_t allocations_after = 0U;
    uint32_t pass = 0U;
    if (cma_get_stats(&allocations_before, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    const uint8_t *bytes = payload.data() + input_offset;
    const ft_size_t size = payload.size() - input_offset;
    const auto started = std::chrono::steady_clock::now();
    while (pass < PASSES)
    {
        if (loaded.deserialize_view(bytes, size) != expected_status)
            return (1);
        ++pass;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - started).count() / PASSES;
    if (cma_get_stats(&allocations_after, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    std::printf("%s us=%.3f allocations=%" FT_PRIu64 "\n", fixture, elapsed,
        allocations_after - allocations_before);
    return (0);
}

int main()
{
    game_voxel_chunk source;
    game_voxel_chunk loaded;
    ft_byte_buffer payload;
    if (source.initialize() != FT_ERR_SUCCESS || loaded.initialize() != FT_ERR_SUCCESS
        || payload.initialize() != FT_ERR_SUCCESS || payload.append_u8(42U) != FT_ERR_SUCCESS
        || source.serialize(payload) != FT_ERR_SUCCESS)
        return (1);
    if (measure_header(loaded, payload, "valid", FT_ERR_SUCCESS, 1U) != 0)
        return (2);
    uint8_t invalid_prefix[8]{};
    if (payload.clear() != FT_ERR_SUCCESS || payload.append_u8(42U) != FT_ERR_SUCCESS
        || payload.append(invalid_prefix, sizeof(invalid_prefix)) != FT_ERR_SUCCESS)
        return (6);
    return (measure_header(loaded, payload, "invalid-prefix", FT_ERR_INVALID_ARGUMENT, 1U));
}
