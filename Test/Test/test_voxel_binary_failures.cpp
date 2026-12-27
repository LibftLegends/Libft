#include "../test_internal.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_generation.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Voxel/voxel_save_test.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <filesystem>
#include <cstdio>

struct voxel_binary_fixture
{
    const char *path = "voxel_vxp_io/data.bin";
    ft_bool owned = FT_FALSE;

    voxel_binary_fixture()
    {
        std::error_code error;
        owned = std::filesystem::create_directory("voxel_vxp_io", error);
        voxel_save_trace = {};
    }

    ~voxel_binary_fixture()
    {
        voxel_save_trace = {};
        cma_set_alloc_limit(0U);
        if (owned)
        {
            std::error_code error;
            std::remove(path);
            std::filesystem::remove("voxel_vxp_io", error);
        }
    }
};

static int32_t voxel_binary_fill_templates(voxel_generation_config &config)
{
    voxel_tree_template_block blocks[32] = {};
    uint32_t index = 0U;

    while (index < 32U)
    {
        blocks[index].offset_y = static_cast<int32_t>(index);
        blocks[index].block_id = VOXEL_GENERATOR_CACTUS_BLOCK;
        index++;
    }
    const voxel_tree_template tree = {blocks, 32U};
    index = 0U;
    while (index < 16U)
    {
        uint32_t slot = 0U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_add_tree_template(config, tree, &slot));
        index++;
    }
    return (1);
}

// VXP-R05
FT_TEST(test_voxel_binary_null_save_path)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, voxel_generation_config_save_file(ft_nullptr, config));
    return (1);
}

// VXP-R07
FT_TEST(test_voxel_binary_fail_open)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    voxel_save_trace.fail_open = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(0U, voxel_save_trace.writes);
    FT_ASSERT_EQ(0U, voxel_save_trace.closes);
    return (1);
}

// VXP-R08
FT_TEST(test_voxel_binary_short_write)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    voxel_save_trace.short_write = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(1U, voxel_save_trace.writes);
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    voxel_save_trace = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_load_file(fixture.path, config));
    return (1);
}

// VXP-R09
FT_TEST(test_voxel_binary_fail_close)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    voxel_save_trace.fail_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(1U, voxel_save_trace.writes);
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    return (1);
}

// VXP-R10
FT_TEST(test_voxel_binary_null_load_path)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    const uint32_t before = voxel_generation_config_signature(config);
    const int32_t result = voxel_generation_config_load_file(ft_nullptr, config);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(0U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT_EQ(0U, voxel_save_trace.reads);
    return (1);
}

// VXP-R11
FT_TEST(test_voxel_binary_absent_file)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    const uint32_t before = voxel_generation_config_signature(config);
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(0U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT_EQ(0U, voxel_save_trace.reads);
    return (1);
}

// VXP-R12
FT_TEST(test_voxel_binary_exact_allocation)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    const uint32_t before = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT_EQ(0U, voxel_save_trace.reads);
    return (1);
}

// VXP-R13
FT_TEST(test_voxel_binary_short_read)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    const uint32_t before = voxel_generation_config_signature(config);
    voxel_save_trace.short_read = FT_TRUE;
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT_EQ(1U, voxel_save_trace.reads);
    FT_ASSERT_EQ(0U, voxel_save_trace.probes);
    return (1);
}

// VXP-R14
FT_TEST(test_voxel_binary_extra_byte)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    const uint32_t before = voxel_generation_config_signature(config);
    voxel_save_trace.extra_byte = FT_TRUE;
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT_EQ(1U, voxel_save_trace.reads);
    FT_ASSERT_EQ(1U, voxel_save_trace.probes);
    return (1);
}

// VXP-R15
FT_TEST(test_voxel_binary_probe_error)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    const uint32_t before = voxel_generation_config_signature(config);
    voxel_save_trace.stream_error = FT_TRUE;
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT_EQ(1U, voxel_save_trace.reads);
    FT_ASSERT_EQ(1U, voxel_save_trace.probes);
    return (1);
}

// VXP-R16
FT_TEST(test_voxel_binary_stream_success)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    voxel_save_trace.stream_only = FT_TRUE;
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(saved, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(1U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT(voxel_save_trace.reads > 1U);
    FT_ASSERT_EQ(voxel_save_trace.discovered, voxel_save_trace.streamed);
    return (1);
}

// VXP-R17
FT_TEST(test_voxel_binary_stream_first_allocation)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    const uint32_t before = voxel_generation_config_signature(config);
    voxel_save_trace.stream_only = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT_EQ(1U, voxel_save_trace.reads);
    FT_ASSERT_EQ(0U, voxel_save_trace.streamed);
    return (1);
}

// VXP-R18
FT_TEST(test_voxel_binary_stream_growth)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    const uint32_t before = voxel_generation_config_signature(config);
    voxel_save_trace.stream_only = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(4096U));
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT_EQ(2U, voxel_save_trace.reads);
    FT_ASSERT_EQ(4096U, voxel_save_trace.streamed);
    return (1);
}

// VXP-R19
FT_TEST(test_voxel_binary_stream_error)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    const uint32_t before = voxel_generation_config_signature(config);
    voxel_save_trace.stream_only = FT_TRUE;
    voxel_save_trace.stream_error = FT_TRUE;
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT(voxel_save_trace.reads > 1U);
    FT_ASSERT_EQ(voxel_save_trace.discovered, voxel_save_trace.streamed);
    return (1);
}

// VXP-R20
FT_TEST(test_voxel_binary_read_close_failure)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    const uint32_t before = voxel_generation_config_signature(config);
    voxel_save_trace.fail_close = FT_TRUE;
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT_EQ(1U, voxel_save_trace.reads);
    return (1);
}

// VXP-R21
FT_TEST(test_voxel_binary_allocation_before_close)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    const uint32_t saved = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_save_file(fixture.path, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(51));
    FT_ASSERT(saved != voxel_generation_config_signature(config));
    voxel_save_trace = {};
    const uint32_t before = voxel_generation_config_signature(config);
    voxel_save_trace.fail_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = voxel_generation_config_load_file(fixture.path, config);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(1U, voxel_save_trace.closes);
    FT_ASSERT_EQ(0U, voxel_save_trace.decodes);
    FT_ASSERT(voxel_save_trace.discovered > 4096U);
    FT_ASSERT_EQ(0U, voxel_save_trace.reads);
    return (1);
}

// VXP-R22
FT_TEST(test_voxel_binary_unsupported_version)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.append_u32_le(UINT32_C(0x54434F4E)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.append_u32_le(UINT32_MAX));
    const uint32_t before = voxel_generation_config_signature(config);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, voxel_generation_config_deserialize(config, bytes));
    FT_ASSERT_EQ(before, voxel_generation_config_signature(config));
    FT_ASSERT_EQ(8U, bytes.read_position());
    return (1);
}

// VXP-R23
FT_TEST(test_voxel_binary_header_growth)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = voxel_generation_config_serialize(config, bytes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_TRUE, bytes.is_initialised());
    FT_ASSERT_EQ(0U, bytes.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_serialize(config, bytes));
    FT_ASSERT(bytes.size() > 8U);
    return (1);
}

// VXP-R24
FT_TEST(test_voxel_binary_template_growth)
{
    voxel_binary_fixture fixture;
    FT_ASSERT(fixture.owned);
    voxel_generation_config config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.set_sea_level(64));
    FT_ASSERT_EQ(1, voxel_binary_fill_templates(config));
    ft_byte_buffer bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(4096U));
    const int32_t result = voxel_generation_config_serialize(config, bytes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_TRUE, bytes.is_initialised());
    FT_ASSERT(voxel_save_trace.templates > 1U);
    FT_ASSERT(bytes.size() > voxel_save_trace.template_start);
    FT_ASSERT(bytes.size() <= 4096U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_serialize(config, bytes));
    FT_ASSERT(bytes.size() > 8U);
    return (1);
}

#endif
