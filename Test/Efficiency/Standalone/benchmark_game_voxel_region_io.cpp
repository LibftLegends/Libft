#include "../../../Modules/Game/game_voxel_region.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/File/file_utils.hpp"
#include "../../../Modules/Filesystem/filesystem.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

static int32_t measure_region(uint32_t chunks, uint32_t sections, ft_bool load_only)
{
    uint32_t iterations = 64U;
    if (chunks >= 128U)
        iterations = 12U;
    if (chunks == GAME_VOXEL_REGION_CHUNK_COUNT)
        iterations = 4U;
    ft_string directory;
    if (directory.initialize() != FT_ERR_SUCCESS
        || filesystem_temp_path("libft_voxel_region_io", ft_nullptr, &directory) != FT_ERR_SUCCESS
        || file_create_directory(directory.c_str(), 0700) != FT_ERR_SUCCESS)
        return (1);
    game_voxel_region source;
    game_voxel_region loaded;
    int32_t status = source.initialize(0, 0, directory.c_str());
    if (status == FT_ERR_SUCCESS)
        status = loaded.initialize(0, 0, directory.c_str());
    uint32_t index = 0U;
    while (index < chunks && status == FT_ERR_SUCCESS)
    {
        const int32_t world_x = static_cast<int32_t>(index % GAME_VOXEL_REGION_CHUNKS_X)
            * GAME_VOXEL_CHUNK_WIDTH;
        const int32_t world_z = static_cast<int32_t>(index / GAME_VOXEL_REGION_CHUNKS_X)
            * GAME_VOXEL_CHUNK_DEPTH;
        uint32_t section = 0U;
        while (section < sections && status == FT_ERR_SUCCESS)
        {
            status = source.write_block(world_x, section * GAME_VOXEL_SECTION_EDGE,
                world_z, index + 1U);
            ++section;
        }
        ++index;
    }
    if (load_only && status == FT_ERR_SUCCESS)
        status = source.save_region();
    double save_time = 0.0;
    double load_time = 0.0;
    uint64_t checksum = 0U;
    ft_size_t save_allocations = 0U;
    ft_size_t load_allocations = 0U;
    index = 0U;
    while (index < iterations && status == FT_ERR_SUCCESS)
    {
        ft_size_t allocation_before;
        ft_size_t allocation_after;
        ft_size_t frees;
        ft_size_t current;
        ft_size_t peak;
        status = cma_get_extended_stats(&allocation_before, &frees, &current, &peak);
        if (status != FT_ERR_SUCCESS)
            break ;
        allocation_after = allocation_before;
        if (!load_only)
        {
            const auto start = std::chrono::steady_clock::now();
            status = source.save_region();
            const auto saved = std::chrono::steady_clock::now();
            if (status != FT_ERR_SUCCESS)
                break ;
            status = cma_get_extended_stats(&allocation_after, &frees, &current, &peak);
            if (status != FT_ERR_SUCCESS)
                break ;
            save_allocations += allocation_after - allocation_before;
            save_time += std::chrono::duration<double, std::micro>(saved - start).count();
        }
        const auto load_start = std::chrono::steady_clock::now();
        status = loaded.load_region(0, 0);
        const auto end = std::chrono::steady_clock::now();
        if (status != FT_ERR_SUCCESS)
            break ;
        ft_size_t load_allocation_after;
        status = cma_get_extended_stats(&load_allocation_after, &frees, &current, &peak);
        if (status != FT_ERR_SUCCESS)
            break ;
        load_allocations += load_allocation_after - allocation_after;
        load_time += std::chrono::duration<double, std::micro>(end - load_start).count();
        uint32_t slot = 0U;
        while (slot < chunks && status == FT_ERR_SUCCESS)
        {
            const int32_t world_x = static_cast<int32_t>(slot % GAME_VOXEL_REGION_CHUNKS_X)
                * GAME_VOXEL_CHUNK_WIDTH;
            const int32_t world_z = static_cast<int32_t>(slot / GAME_VOXEL_REGION_CHUNKS_X)
                * GAME_VOXEL_CHUNK_DEPTH;
            uint32_t section = 0U;
            while (section < sections && status == FT_ERR_SUCCESS)
            {
                uint32_t value = 0U;
                status = loaded.read_block(world_x, section * GAME_VOXEL_SECTION_EDGE,
                    world_z, &value);
                if (status == FT_ERR_SUCCESS && value != slot + 1U)
                    status = FT_ERR_IO;
                checksum += value;
                ++section;
            }
            ++slot;
        }
        ++index;
    }
    const int32_t cleanup_status = file_delete_recursive(directory.c_str());
    if (cleanup_status != FT_ERR_SUCCESS || status != FT_ERR_SUCCESS)
    {
        std::fprintf(stderr, "region %u chunks %u sections iteration %u status %d cleanup %d\n",
            chunks, sections, index, status, cleanup_status);
        return (1);
    }
    std::printf("region %u chunks %u sections save %.2f us/op load %.2f us/op, "
        "save allocations %.2f/op, load allocations %.2f/op, checksum %" PRIu64 "\n",
        chunks, sections, save_time / iterations, load_time / iterations,
        static_cast<double>(save_allocations) / iterations,
        static_cast<double>(load_allocations) / iterations, checksum);
    return (0);
}

static int32_t measure_chunk_copy(const char *fixture, uint32_t edits, ft_bool terrain)
{
    constexpr uint32_t ITERATIONS = 512U;
    game_voxel_region region;
    game_voxel_chunk chunk;
    if (region.initialize() != FT_ERR_SUCCESS || chunk.initialize() != FT_ERR_SUCCESS)
        return (1);
    int32_t height = 0;
    while (terrain && height < GAME_VOXEL_SECTION_EDGE * 4)
    {
        int32_t column = 0;
        while (column < GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_DEPTH)
        {
            if (chunk.write_generated_block(column % GAME_VOXEL_CHUNK_WIDTH, height,
                    column / GAME_VOXEL_CHUNK_WIDTH,
                    1U + static_cast<uint32_t>((height + column / 11) % 7)) != FT_ERR_SUCCESS)
                return (1);
            ++column;
        }
        ++height;
    }
    uint32_t index = 0U;
    while (index < edits)
    {
        const uint32_t plane = GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_DEPTH;
        const uint32_t position = (index * 1549U) % (plane * GAME_VOXEL_CHUNK_HEIGHT);
        if (chunk.write_block(position % GAME_VOXEL_CHUNK_WIDTH, position / plane,
                (position % plane) / GAME_VOXEL_CHUNK_WIDTH, 42U) != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    if (region.save_chunk(0, 0, chunk) != FT_ERR_SUCCESS)
        return (1);
    ft_size_t allocations_before = 0U;
    ft_size_t allocations_after = 0U;
    if (cma_get_stats(&allocations_before, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    index = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (region.save_chunk(0, 0, chunk) != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const auto end = std::chrono::steady_clock::now();
    if (cma_get_stats(&allocations_after, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    game_voxel_chunk *saved = ft_nullptr;
    ft_byte_buffer expected;
    ft_byte_buffer actual;
    if (region.load_chunk(0, 0, &saved) != FT_ERR_SUCCESS
        || expected.initialize() != FT_ERR_SUCCESS || actual.initialize() != FT_ERR_SUCCESS
        || chunk.serialize(expected) != FT_ERR_SUCCESS || saved->serialize(actual) != FT_ERR_SUCCESS
        || actual.size() != expected.size()
        || ft_memcmp(actual.data(), expected.data(), actual.size()) != 0)
        return (1);
    uint64_t checksum = 14695981039346656037ULL;
    ft_size_t offset = 0U;
    while (offset < actual.size())
    {
        checksum = (checksum ^ actual.data()[offset]) * 1099511628211ULL;
        ++offset;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
    std::printf("%s edits=%u copy=%.3f allocations=%.3f checksum=%" PRIu64 "\n",
        fixture, edits, elapsed / ITERATIONS,
        static_cast<double>(allocations_after - allocations_before) / ITERATIONS, checksum);
    return (0);
}

static int32_t measure_region_coordinates()
{
    constexpr int32_t START = -GAME_VOXEL_REGION_BLOCK_WIDTH;
    constexpr int32_t HEIGHT = 64;
    constexpr uint32_t ITERATIONS = 262144U;
    game_voxel_region region;
    if (region.initialize(START, START, ".") != FT_ERR_SUCCESS)
        return (1);
    int32_t local_x = 0;
    while (local_x < GAME_VOXEL_CHUNK_WIDTH)
    {
        if (region.write_generated_block(START + local_x, HEIGHT, START, 2U) != FT_ERR_SUCCESS)
            return (1);
        ++local_x;
    }
    const auto measure = [&](const char *fixture, auto operation) -> int32_t
    {
        uint32_t index = 0U;
        const auto start = std::chrono::steady_clock::now();
        while (index < ITERATIONS)
        {
            const int32_t world_x = START + static_cast<int32_t>(index % GAME_VOXEL_CHUNK_WIDTH);
            if (operation(world_x, index) != FT_TRUE)
                return (1);
            ++index;
        }
        const double elapsed = std::chrono::duration<double, std::nano>(
            std::chrono::steady_clock::now() - start).count();
        std::printf("%s %.2f ns/op\n", fixture, elapsed / ITERATIONS);
        return (0);
    };
    if (measure("existing-read", [&](int32_t world_x, uint32_t) -> ft_bool
        {
            uint32_t block = 0U;
            return (region.read_block(world_x, HEIGHT, START, &block) == FT_ERR_SUCCESS
                && block == 2U);
        }) != 0
        || measure("generated-noop", [&](int32_t world_x, uint32_t) -> ft_bool
        {
            return (region.write_generated_block(world_x, HEIGHT, START, 2U) == FT_ERR_SUCCESS);
        }) != 0
        || measure("player-noop", [&](int32_t world_x, uint32_t) -> ft_bool
        {
            return (region.write_block(world_x, HEIGHT, START, 2U) == FT_ERR_SUCCESS);
        }) != 0
        || measure("generated-write", [&](int32_t world_x, uint32_t index) -> ft_bool
        {
            const uint32_t block = 3U - ((index / GAME_VOXEL_CHUNK_WIDTH) % 2U);
            return (region.write_generated_block(world_x, HEIGHT, START, block) == FT_ERR_SUCCESS);
        }) != 0
        || measure("missing-air", [&](int32_t world_x, uint32_t) -> ft_bool
        {
            return (region.write_generated_block(world_x, HEIGHT, START + GAME_VOXEL_CHUNK_DEPTH,
                GAME_VOXEL_AIR_BLOCK) == FT_ERR_SUCCESS);
        }) != 0
        || measure("outside-read", [&](int32_t world_x, uint32_t) -> ft_bool
        {
            uint32_t block = 2U;
            return (region.read_block(world_x, HEIGHT, 0, &block) == FT_ERR_OUT_OF_RANGE
                && block == 2U);
        }) != 0)
        return (1);
    uint32_t final_block = 0U;
    if (region.has_chunk(START / GAME_VOXEL_CHUNK_WIDTH, START / GAME_VOXEL_CHUNK_DEPTH + 1)
        || region.read_block(START, HEIGHT, START, &final_block) != FT_ERR_SUCCESS
        || final_block != 2U)
        return (1);
    return (0);
}

static int32_t measure_region_names(ft_bool reuse)
{
    constexpr uint32_t ITERATIONS = 32768U;
    constexpr int32_t COORDINATES[][2] = {{0, 0}, {512, -512},
        {INT32_MAX, INT32_MIN}, {-1073741824, 1073741824}};
    constexpr const char *EXPECTED[] = {"region_P0P0.dat", "region_P512N512.dat",
        "region_P2147483647N2147483648.dat", "region_N1073741824P1073741824.dat"};
    ft_string file_name;
    ft_size_t allocation_before;
    ft_size_t allocation_after;
    ft_size_t frees;
    ft_size_t current;
    ft_size_t peak;
    if (cma_get_extended_stats(&allocation_before, &frees, &current, &peak) != FT_ERR_SUCCESS)
        return (1);
    const auto start = std::chrono::steady_clock::now();
    uint32_t index = 0U;
    while (index < ITERATIONS)
    {
        const uint32_t fixture = index % (sizeof(EXPECTED) / sizeof(EXPECTED[0]));
        if (game_voxel_region_file_name_from_start(COORDINATES[fixture][0],
                COORDINATES[fixture][1], file_name) != FT_ERR_SUCCESS
            || ft_strcmp(file_name.c_str(), EXPECTED[fixture]) != 0)
            return (1);
        if (!reuse && file_name.destroy() != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const auto end = std::chrono::steady_clock::now();
    if (cma_get_extended_stats(&allocation_after, &frees, &current, &peak) != FT_ERR_SUCCESS)
        return (1);
    const double elapsed = std::chrono::duration<double, std::nano>(end - start).count();
    std::printf("reuse=%u %.2f ns/name allocations=%" PRIu64 "\n",
        static_cast<uint32_t>(reuse), elapsed / ITERATIONS, allocation_after - allocation_before);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--coordinates") == 0)
        return (measure_region_coordinates());
    if (argument_count == 2 && ft_strcmp(arguments[1], "--name") == 0)
    {
        if (measure_region_names(FT_FALSE) != 0)
            return (1);
        return (measure_region_names(FT_TRUE));
    }
    if (argument_count == 2 && ft_strcmp(arguments[1], "--dense-load") == 0)
        return (measure_region(GAME_VOXEL_REGION_CHUNK_COUNT, 1U, FT_TRUE));
    if (argument_count == 2 && ft_strcmp(arguments[1], "--copy-chunk") == 0)
    {
        if (measure_chunk_copy("empty", 0U, FT_FALSE) != 0
            || measure_chunk_copy("terrain", 0U, FT_TRUE) != 0
            || measure_chunk_copy("terrain", 2U, FT_TRUE) != 0)
            return (1);
        return (measure_chunk_copy("terrain", 4096U, FT_TRUE));
    }
    ft_bool load_only = FT_FALSE;
    if (argument_count == 2 && ft_strcmp(arguments[1], "--load-only") == 0)
        load_only = FT_TRUE;
    else if (argument_count != 1)
        return (1);
    if (measure_region(0U, 1U, load_only) != 0 || measure_region(1U, 1U, load_only) != 0
        || measure_region(16U, 1U, load_only) != 0 || measure_region(16U, 4U, load_only) != 0)
        return (1);
    return (measure_region(128U, 1U, load_only));
}
