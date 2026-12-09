#include "../../../Modules/Voxel/voxel_api.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

static int32_t measure_selection(const char *fixture, const voxel_generation_config &config)
{
    constexpr uint64_t SEED = UINT64_C(0x2a92198858);
    constexpr uint32_t SAMPLES = 131072U;
    uint64_t checksum = 0U;
    uint32_t index = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (index < SAMPLES)
    {
        const int32_t world_x = static_cast<int32_t>(index % 512U) * 19 - 4864;
        const int32_t world_z = static_cast<int32_t>(index / 512U) * 23 - 2944;
        const uint32_t biome = voxel_select_biome(config, SEED, world_x, world_z);
        checksum = checksum * 31U + biome;
        ++index;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("%s %.3f ns/sample checksum=%" PRIu64 "\n", fixture,
        elapsed / SAMPLES, checksum);
    return (0);
}

int main()
{
    voxel_generation_config config;
    if (config.initialize() != FT_ERR_SUCCESS
        || measure_selection("default", config) != 0
        || config.set_biome_size_control_enabled(FT_FALSE) != FT_ERR_SUCCESS)
        return (1);
    if (measure_selection("size-control-off", config) != 0
        || config.set_biome_size_control_enabled(FT_TRUE) != FT_ERR_SUCCESS
        || config.set_biome_size_range(64, 480) != FT_ERR_SUCCESS)
        return (1);
    if (measure_selection("shared-range", config) != 0
        || config.set_biome_size_range_for_biome(0U, 16, 48) != FT_ERR_SUCCESS
        || config.set_biome_size_range_for_biome(4U, 513, 1025) != FT_ERR_SUCCESS)
        return (1);
    if (measure_selection("per-biome-ranges", config) != 0
        || config.set_biome_count(1U) != FT_ERR_SUCCESS
        || measure_selection("single-biome", config) != 0
        || config.set_biome_size_control_enabled(FT_FALSE) != FT_ERR_SUCCESS)
        return (1);
    return (measure_selection("single-biome-size-control-off", config));
}
