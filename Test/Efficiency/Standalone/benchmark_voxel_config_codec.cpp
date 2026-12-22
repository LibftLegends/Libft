#include "../../../Modules/Voxel/voxel_api.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

static int32_t configure_features(voxel_generation_config &config)
{
    if (config.set_feature_count(VOXEL_MAX_FEATURE_RULES) != FT_ERR_SUCCESS)
        return (1);
    uint32_t index = 0U;
    while (index < VOXEL_MAX_FEATURE_RULES)
    {
        voxel_feature_rule &feature = config.features[index];
        if (feature.set_biome_range(-1, -8, 160) != FT_ERR_SUCCESS
            || feature.set_chance(index + 1U) != FT_ERR_SUCCESS)
            return (1);
        if ((index & 1U) != 0U
            && feature.set_template(&voxel_small_cactus_tree_template()) != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    return (0);
}

static ft_bool features_match(const voxel_generation_config &source,
    const voxel_generation_config &destination)
{
    if (source.feature_count != destination.feature_count)
        return (FT_FALSE);
    uint32_t index = 0U;
    while (index < source.feature_count)
    {
        const voxel_feature_rule &expected = source.features[index];
        const voxel_feature_rule &actual = destination.features[index];
        if (expected.biome_index != actual.biome_index || expected.minimum_height != actual.minimum_height
            || expected.maximum_height != actual.maximum_height || expected.chance_percent != actual.chance_percent
            || expected.requires_dry_land != actual.requires_dry_land)
            return (FT_FALSE);
        if (expected.template_data == ft_nullptr)
        {
            if (actual.template_data != ft_nullptr)
                return (FT_FALSE);
        }
        else if (actual.template_data == ft_nullptr
            || actual.template_data->block_count != expected.template_data->block_count
            || actual.template_data->blocks[0].block_id != expected.template_data->blocks[0].block_id)
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

static int32_t configure_template_indices(voxel_generation_config &config)
{
    while (config.tree_template_count < VOXEL_MAX_BIOME_TREE_TEMPLATES)
    {
        uint32_t index;
        if (voxel_generation_config_add_tree_template(config, voxel_small_cactus_tree_template(), &index)
            != FT_ERR_SUCCESS)
            return (1);
    }
    uint32_t biome_index = 0U;
    while (biome_index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        voxel_biome_definition &biome = config.biomes[biome_index];
        biome.tree_template_count = VOXEL_MAX_BIOME_TREE_TEMPLATES;
        uint32_t index = 0U;
        while (index < VOXEL_MAX_BIOME_TREE_TEMPLATES)
        {
            biome.tree_template_indices[index] = VOXEL_MAX_BIOME_TREE_TEMPLATES - index - 1U;
            ++index;
        }
        ++biome_index;
    }
    return (0);
}

static int32_t benchmark_invalid_version(ft_byte_buffer &buffer,
    voxel_generation_config &destination)
{
    constexpr uint32_t ITERATIONS = 32768U;
    if (buffer.append_u32_le(UINT32_C(0x54434F4E)) != FT_ERR_SUCCESS
        || buffer.append_u32_le(UINT32_MAX) != FT_ERR_SUCCESS)
        return (1);
    uint32_t index = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (voxel_generation_config_deserialize(destination, buffer) != FT_ERR_INVALID_ARGUMENT
            || buffer.read_position() != 2U * sizeof(uint32_t))
            return (1);
        ++index;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    if (destination.is_initialised() != FT_FALSE)
        return (1);
    std::printf("invalid version %.3f us/config\n", elapsed / ITERATIONS);
    return (0);
}

static int32_t benchmark_default_config_lifecycle(voxel_generation_config &config)
{
    constexpr uint32_t ITERATIONS = 16384U;
    uint32_t index = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (voxel_default_generation_config(config) != FT_ERR_SUCCESS
            || config.destroy() != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    if (voxel_default_generation_config(config) != FT_ERR_SUCCESS)
        return (1);
    std::printf("default lifecycle %.3f us/config signature=%" PRIu32 "\n",
        elapsed / ITERATIONS, voxel_generation_config_signature(config));
    return (0);
}

static int32_t benchmark_generation_context(const voxel_generation_config &config)
{
    constexpr uint32_t ITERATIONS = 2048U;
    voxel_generation_context context;
    uint64_t checksum = 0U;
    uint32_t index = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (context.initialize(config) != FT_ERR_SUCCESS)
            return (1);
        checksum = checksum * 31U + context.configuration_signature();
        checksum = checksum * 31U + context.region_configuration_signature();
        if (context.destroy() != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("generation context %.3f us/config checksum=%" PRIu64 "\n",
        elapsed / ITERATIONS, checksum);
    return (0);
}

static int32_t benchmark_template_removal(voxel_generation_config &config)
{
    constexpr uint32_t ITERATIONS = 8192U;
    const voxel_tree_template &tree_template = voxel_small_cactus_tree_template();
    uint32_t slot;
    while (config.tree_template_count < VOXEL_MAX_TREE_TEMPLATES)
    {
        if (voxel_generation_config_add_tree_template(config, tree_template, &slot)
            != FT_ERR_SUCCESS)
            return (1);
    }
    uint32_t index = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (voxel_generation_config_remove_tree_template(config, 0U) != FT_ERR_SUCCESS
            || voxel_generation_config_add_tree_template(config, tree_template, &slot)
                != FT_ERR_SUCCESS
            || slot != VOXEL_MAX_TREE_TEMPLATES - 1U)
            return (1);
        ++index;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("remove first template %.3f us/pair signature=%" PRIu32 "\n",
        elapsed / ITERATIONS, voxel_generation_config_signature(config));
    return (0);
}

static int32_t benchmark_template_clear(voxel_generation_config &config)
{
    constexpr uint32_t ITERATIONS = 2048U;
    const voxel_tree_template &tree_template = voxel_large_oak_tree_template();
    std::chrono::steady_clock::duration elapsed{};
    uint32_t iteration = 0U;
    while (iteration < ITERATIONS)
    {
        uint32_t slot = 0U;
        while (config.tree_template_count < VOXEL_MAX_TREE_TEMPLATES)
        {
            if (voxel_generation_config_add_tree_template(config, tree_template, &slot)
                != FT_ERR_SUCCESS)
                return (1);
        }
        const auto start = std::chrono::steady_clock::now();
        const int32_t error_code = voxel_generation_config_clear_tree_templates(config);
        elapsed += std::chrono::steady_clock::now() - start;
        if (error_code != FT_ERR_SUCCESS || config.tree_template_count != 0U
            || config.tree_templates[slot].blocks != ft_nullptr
            || config.tree_template_blocks[slot][0].block_id != 0U)
            return (1);
        ++iteration;
    }
    std::printf("clear full template table %.3f us/clear signature=%" PRIu32 "\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS,
        voxel_generation_config_signature(config));
    return (0);
}

static int32_t benchmark_config_copy(voxel_generation_config &source,
    voxel_generation_config &destination)
{
    constexpr uint32_t ITERATIONS = 1024U;
    const voxel_tree_template &external = voxel_small_cactus_tree_template();
    uint32_t fixture = 0U;
    while (fixture < 2U)
    {
        if (fixture == 1U)
        {
            uint32_t final_slot = 0U;
            while (source.tree_template_count < VOXEL_MAX_TREE_TEMPLATES)
            {
                if (voxel_generation_config_add_tree_template(source, external, &final_slot)
                    != FT_ERR_SUCCESS)
                    return (1);
            }
            if (source.set_feature_count(VOXEL_MAX_FEATURE_RULES) != FT_ERR_SUCCESS)
                return (1);
            uint32_t index = 0U;
            while (index < source.feature_count)
            {
                const voxel_tree_template *reference = &source.tree_templates[final_slot - index];
                if ((index & 1U) != 0U)
                    reference = &external;
                if (source.features[index].set_template(reference) != FT_ERR_SUCCESS)
                    return (1);
                ++index;
            }
            source.biomes[0].tree_template = &source.tree_templates[final_slot];
            source.biomes[1].tree_template = &external;
        }
        uint32_t index = 0U;
        const auto start = std::chrono::steady_clock::now();
        while (index < ITERATIONS)
        {
            if (destination.initialize(source) != FT_ERR_SUCCESS)
                return (1);
            ++index;
        }
        const double elapsed = std::chrono::duration<double, std::micro>(
            std::chrono::steady_clock::now() - start).count();
        const uint32_t signature = voxel_generation_config_signature(destination);
        if (signature != voxel_generation_config_signature(source)
            || features_match(source, destination) == FT_FALSE)
            return (1);
        std::printf("copy fixture=%" PRIu32 " %.3f us/config signature=%" PRIu32 "\n",
            fixture, elapsed / ITERATIONS, signature);
        ++fixture;
    }
    return (0);
}

static int32_t unused_cross_chunk_writer(int32_t, int32_t, int32_t, uint32_t, void *) noexcept
{
    return (FT_ERR_INVALID_OPERATION);
}

static int32_t benchmark_signature_policies(voxel_generation_config &config)
{
    constexpr uint32_t CONTEXT_PASSES = 512U;
    constexpr uint32_t SIGNATURE_PASSES = 4096U;
    voxel_generation_context context;
    uint32_t fixture = 0U;
    while (fixture < 2U)
    {
        if (fixture == 1U && configure_features(config) != 0)
            return (1);
        if (config.set_cross_chunk_features_enabled(FT_TRUE) != FT_ERR_SUCCESS
            || config.set_cross_chunk_writer(unused_cross_chunk_writer, ft_nullptr) != FT_ERR_SUCCESS)
            return (1);
        const uint32_t region_signature = voxel_generation_config_signature(config);
        uint32_t policy = 0U;
        while (policy < 4U)
        {
            voxel_cross_chunk_block_writer writer = ft_nullptr;
            if ((policy & 2U) != 0U)
                writer = unused_cross_chunk_writer;
            if (config.set_cross_chunk_features_enabled(static_cast<ft_bool>(policy & 1U))
                    != FT_ERR_SUCCESS
                || config.set_cross_chunk_writer(writer, ft_nullptr) != FT_ERR_SUCCESS)
                return (1);
            const uint32_t direct_signature = voxel_generation_config_signature(config);
            uint32_t pass = 0U;
            uint64_t checksum = 0U;
            const auto signature_start = std::chrono::steady_clock::now();
            while (pass < SIGNATURE_PASSES)
            {
                checksum += voxel_generation_config_signature(config);
                ++pass;
            }
            const double signature_time = std::chrono::duration<double, std::micro>(
                std::chrono::steady_clock::now() - signature_start).count() / SIGNATURE_PASSES;
            if (checksum != static_cast<uint64_t>(direct_signature) * SIGNATURE_PASSES)
                return (1);
            pass = 0U;
            const auto context_start = std::chrono::steady_clock::now();
            while (pass < CONTEXT_PASSES)
            {
                if (context.initialize(config) != FT_ERR_SUCCESS
                    || context.configuration_signature() != direct_signature
                    || context.region_configuration_signature() != region_signature
                    || context.destroy() != FT_ERR_SUCCESS)
                    return (1);
                ++pass;
            }
            const double context_time = std::chrono::duration<double, std::micro>(
                std::chrono::steady_clock::now() - context_start).count() / CONTEXT_PASSES;
            std::printf("fixture=%" PRIu32 " policy=%" PRIu32
                " direct=%.3f context=%.3f standalone=%" PRIu32 " region=%" PRIu32 "\n",
                fixture, policy, signature_time, context_time, direct_signature, region_signature);
            ++policy;
        }
        ++fixture;
    }
    return (0);
}

static int32_t benchmark_template_update(const char *fixture, ft_bool feature_update,
    ft_bool full_table, ft_bool early_reference, ft_bool indexed_reference)
{
    constexpr uint32_t ITERATIONS = 32768U;
    constexpr voxel_tree_template_block FIRST_BLOCK{0, 1, 0, VOXEL_GENERATOR_CACTUS_BLOCK};
    constexpr voxel_tree_template_block SECOND_BLOCK{0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template templates[] = {{&FIRST_BLOCK, 1U}, {&SECOND_BLOCK, 1U}};
    const ft_bool shared = early_reference || indexed_reference;
    voxel_generation_config config;
    voxel_feature_rule feature;
    if (config.initialize() != FT_ERR_SUCCESS || feature.initialize() != FT_ERR_SUCCESS
        || config.set_feature_count(VOXEL_MAX_FEATURE_RULES) != FT_ERR_SUCCESS)
        return (1);
    uint32_t template_count = config.tree_template_count + 1U;
    if (full_table)
        template_count = VOXEL_MAX_TREE_TEMPLATES;
    uint32_t template_index = 0U;
    while (config.tree_template_count < template_count)
    {
        if (voxel_generation_config_add_tree_template(config, templates[0], &template_index)
            != FT_ERR_SUCCESS)
            return (1);
    }
    const voxel_tree_template *const original = &config.tree_templates[template_index];
    if (feature_update)
        config.features[0].template_data = original;
    else
        config.biomes[0].tree_template = original;
    if (early_reference)
        config.biomes[1].tree_template = original;
    if (indexed_reference && voxel_generation_config_assign_tree_template_to_biome(
            config, VOXEL_MAX_CUSTOM_BIOMES - 1U, template_index) != FT_ERR_SUCCESS)
        return (1);
    int32_t expected = FT_ERR_SUCCESS;
    if (shared)
        expected = FT_ERR_FULL;
    uint32_t update_index = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (update_index < ITERATIONS)
    {
        const voxel_tree_template *replacement = &templates[1];
        if (!shared)
            replacement = &templates[(update_index + 1U) & 1U];
        int32_t status;
        if (feature_update)
        {
            feature.template_data = replacement;
            status = config.set_feature(0U, feature);
        }
        else
            status = config.set_biome_tree_template_override(0U, replacement);
        if (status != expected)
            return (1);
        ++update_index;
    }
    const auto end = std::chrono::steady_clock::now();
    if (config.tree_template_count != template_count
        || original->block_count != 1U || original->blocks[0].block_id != FIRST_BLOCK.block_id
        || (feature_update && config.features[0].template_data != original)
        || (!feature_update && config.biomes[0].tree_template != original))
        return (1);
    const double elapsed = std::chrono::duration<double, std::nano>(end - start).count();
    std::printf("%s update=%.3f checksum=%" PRIu32 "\n",
        fixture, elapsed / ITERATIONS, voxel_generation_config_signature(config));
    return (0);
}

static int32_t benchmark_template_updates()
{
    if (benchmark_template_update("biome-default", FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE) != 0
        || benchmark_template_update("feature-default", FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE) != 0
        || benchmark_template_update("biome-unique", FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE) != 0
        || benchmark_template_update("biome-early", FT_FALSE, FT_TRUE, FT_TRUE, FT_FALSE) != 0
        || benchmark_template_update("biome-indexed", FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE) != 0
        || benchmark_template_update("feature-unique", FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE) != 0
        || benchmark_template_update("feature-early", FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE) != 0
        || benchmark_template_update("feature-indexed", FT_TRUE, FT_TRUE, FT_FALSE, FT_TRUE) != 0)
        return (1);
    return (0);
}

int main(int argument_count, char **arguments)
{
    constexpr uint32_t ITERATIONS = 1024U;
    voxel_generation_config source;
    voxel_generation_config destination;
    ft_byte_buffer buffer;
    if (voxel_default_generation_config(source) != FT_ERR_SUCCESS
        || source.set_biome_size_range_for_biome(0U, 32, 128) != FT_ERR_SUCCESS
        || buffer.initialize() != FT_ERR_SUCCESS)
        return (1);
    if (argument_count == 2 && ft_strcmp(arguments[1], "--invalid-version") == 0)
        return (benchmark_invalid_version(buffer, destination));
    if (argument_count == 2 && ft_strcmp(arguments[1], "--default-lifecycle") == 0)
        return (benchmark_default_config_lifecycle(destination));
    if (argument_count == 2 && ft_strcmp(arguments[1], "--generation-context") == 0)
        return (benchmark_generation_context(source));
    if (argument_count == 2 && ft_strcmp(arguments[1], "--signature-policies") == 0)
        return (benchmark_signature_policies(source));
    if (argument_count == 2 && ft_strcmp(arguments[1], "--template-removal") == 0)
        return (benchmark_template_removal(source));
    if (argument_count == 2 && ft_strcmp(arguments[1], "--template-clear") == 0)
        return (benchmark_template_clear(source));
    if (argument_count == 2 && ft_strcmp(arguments[1], "--template-updates") == 0)
        return (benchmark_template_updates());
    if (argument_count == 2 && ft_strcmp(arguments[1], "--copy") == 0)
        return (benchmark_config_copy(source, destination));
    if (argument_count == 2 && ft_strcmp(arguments[1], "--features") == 0
        && configure_features(source) != 0)
        return (1);
    const ft_bool decode_tree_indices = argument_count == 2
        && ft_strcmp(arguments[1], "--decode-tree-indices") == 0;
    if ((decode_tree_indices || (argument_count == 2
            && ft_strcmp(arguments[1], "--tree-indices") == 0))
        && configure_template_indices(source) != 0)
        return (1);
    uint32_t encode_iterations = ITERATIONS;
    if (decode_tree_indices)
        encode_iterations = 1U;
    uint32_t index = 0U;
    const auto encode_start = std::chrono::steady_clock::now();
    while (index < encode_iterations)
    {
        if (voxel_generation_config_serialize(source, buffer) != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const double encode_time = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - encode_start).count();

    index = 0U;
    const auto decode_start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (voxel_generation_config_deserialize(destination, buffer) != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const double decode_time = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - decode_start).count();
    if (source.feature_count != 0U && features_match(source, destination) == FT_FALSE)
        return (1);
    if (source.feature_count == 0U
        && voxel_generation_config_signature(destination) != voxel_generation_config_signature(source))
        return (1);
    const ft_size_t size = buffer.size();
    const uint8_t *bytes = buffer.data();
    uint64_t checksum = 0U;
    ft_size_t offset = 0U;
    while (offset < size)
        checksum = checksum * 31U + bytes[offset++];
    if (!decode_tree_indices)
        std::printf("encode %.2f us/config ", encode_time / encode_iterations);
    std::printf("decode %.2f us/config bytes=%" PRIu64 " checksum=%" PRIu64 "\n",
        decode_time / ITERATIONS, static_cast<uint64_t>(size), checksum);
    return (0);
}
