#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"

static int32_t light_probe_air(void *data, int32_t, int32_t, int32_t,
    uint32_t *block_id) noexcept
{
    (*static_cast<uint32_t *>(data))++;
    *block_id = VOXEL_GENERATOR_AIR_BLOCK;
    return (FT_ERR_SUCCESS);
}

static int32_t light_probe_error(void *data, int32_t, int32_t, int32_t,
    uint32_t *) noexcept
{
    (*static_cast<uint32_t *>(data))++;
    return (FT_ERR_IO);
}

// VMR-L69
FT_TEST(test_voxel_light_operation_destroy_fresh)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, operation._initialised_state);
    return (1);
}

// VMR-L70
FT_TEST(test_voxel_light_operation_destroy_twice)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    return (1);
}

// VMR-L71
FT_TEST(test_voxel_light_operation_duplicate_init)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE);
        return ;
    }));
    return (1);
}

// VMR-L72
FT_TEST(test_voxel_light_operation_initialize_again)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    FT_ASSERT_EQ(8U, stats.scanned_cells);
    return (1);
}

// VMR-L73
FT_TEST(test_voxel_light_operation_step_fresh)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)operation.step(config, &stats, &complete);
        return ;
    }));
    return (1);
}

// VMR-L75
FT_TEST(test_voxel_light_operation_is_complete_fresh)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)operation.is_complete();
        return ;
    }));
    return (1);
}

// VMR-L77
FT_TEST(test_voxel_light_operation_get_packed_light_fresh)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint8_t sample = 17U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)operation.get_packed_light(0, 0, 0, &sample);
        return ;
    }));
    return (1);
}

// VML-L36
FT_TEST(test_voxel_light_operation_lookup_fresh)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint8_t sample = 17U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_light_build_operation_lookup(&operation, 0, 0, 0, &sample);
        return ;
    }));
    FT_ASSERT_EQ(17U, sample);
    return (1);
}

// VML-L35
FT_TEST(test_voxel_light_operation_prepare_fresh_output)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output._initialised_state);
    const voxel_light_update_config config = {65536U, 65536U, 65536U, 10000U};
    ft_bool complete = FT_FALSE;
    uint32_t steps = 0U;
    while (!complete && steps < 20U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, ft_nullptr, &complete));
        steps++;
    }
    FT_ASSERT(complete);
    FT_ASSERT_EQ(15U, voxel_light_sky(output.get(2, 4, 6)));
    return (1);
}

// VML-L31
FT_TEST(test_voxel_light_operation_voxel_light_build_chunk_fresh)
{
    voxel_light_chunk output;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_light_build_chunk(output, 0, 0, light_probe_air, &calls));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output._initialised_state);
    FT_ASSERT(calls >= 65536U);
    FT_ASSERT_EQ(15U, voxel_light_sky(output.get(5, 6, 7)));
    return (1);
}

// VML-L33
FT_TEST(test_voxel_light_operation_voxel_light_build_chunk_local_fresh)
{
    voxel_light_chunk output;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_light_build_chunk_local(output, 0, 0, light_probe_air, &calls));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output._initialised_state);
    FT_ASSERT(calls >= 65536U);
    FT_ASSERT_EQ(15U, voxel_light_sky(output.get(5, 6, 7)));
    return (1);
}

// VMR-L74
FT_TEST(test_voxel_light_operation_step_destroyed)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)operation.step(config, &stats, &complete);
        return ;
    }));
    return (1);
}

// VMR-L76
FT_TEST(test_voxel_light_operation_is_complete_destroyed)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)operation.is_complete();
        return ;
    }));
    return (1);
}

// VMR-L78
FT_TEST(test_voxel_light_operation_get_packed_light_destroyed)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    uint8_t sample = 17U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)operation.get_packed_light(0, 0, 0, &sample);
        return ;
    }));
    return (1);
}

// VML-L38
FT_TEST(test_voxel_light_operation_lookup_destroyed)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    uint8_t sample = 17U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_light_build_operation_lookup(&operation, 0, 0, 0, &sample);
        return ;
    }));
    FT_ASSERT_EQ(17U, sample);
    return (1);
}

// VML-L37
FT_TEST(test_voxel_light_operation_prepare_destroyed_output)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output._initialised_state);
    const voxel_light_update_config config = {65536U, 65536U, 65536U, 10000U};
    ft_bool complete = FT_FALSE;
    uint32_t steps = 0U;
    while (!complete && steps < 20U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, ft_nullptr, &complete));
        steps++;
    }
    FT_ASSERT(complete);
    FT_ASSERT_EQ(15U, voxel_light_sky(output.get(2, 4, 6)));
    return (1);
}

// VML-L32
FT_TEST(test_voxel_light_operation_voxel_light_build_chunk_destroyed)
{
    voxel_light_chunk output;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_light_build_chunk(output, 0, 0, light_probe_air, &calls));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output._initialised_state);
    FT_ASSERT(calls >= 65536U);
    FT_ASSERT_EQ(15U, voxel_light_sky(output.get(5, 6, 7)));
    return (1);
}

// VML-L34
FT_TEST(test_voxel_light_operation_voxel_light_build_chunk_local_destroyed)
{
    voxel_light_chunk output;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_light_build_chunk_local(output, 0, 0, light_probe_air, &calls));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output._initialised_state);
    FT_ASSERT(calls >= 65536U);
    FT_ASSERT_EQ(15U, voxel_light_sky(output.get(5, 6, 7)));
    return (1);
}

// VMR-L79
FT_TEST(test_voxel_light_operation_move_fresh_source)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    voxel_light_build_operation destination;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.move(operation);
        return ;
    }));
    return (1);
}

// VMR-L80
FT_TEST(test_voxel_light_operation_move_destroyed_into_fresh)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    voxel_light_build_operation destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(operation));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._implementation == ft_nullptr);
    return (1);
}

// VML-L45
FT_TEST(test_voxel_light_operation_move_active_into_fresh)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    voxel_light_build_operation destination;
    const auto *workspace = operation._implementation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(operation));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT(destination._implementation == workspace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step(config, &stats, &complete));
    FT_ASSERT_EQ(16U, stats.scanned_cells);
    FT_ASSERT_EQ(16U, calls);
    return (1);
}

// VML-L43
FT_TEST(test_voxel_light_operation_move_destroyed_into_destroyed)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    voxel_light_build_operation destination;
    voxel_light_chunk previous;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(previous, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(operation));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._implementation == ft_nullptr);
    return (1);
}

// VML-L46
FT_TEST(test_voxel_light_operation_move_active_into_destroyed)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    voxel_light_build_operation destination;
    voxel_light_chunk previous;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(previous, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    const auto *workspace = operation._implementation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(operation));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT(destination._implementation == workspace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step(config, &stats, &complete));
    FT_ASSERT_EQ(16U, stats.scanned_cells);
    FT_ASSERT_EQ(16U, calls);
    return (1);
}

// VML-L44
FT_TEST(test_voxel_light_operation_move_destroyed_into_live)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.destroy());
    voxel_light_build_operation destination;
    voxel_light_chunk previous;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(previous, 0, 0, light_probe_air, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(operation));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._implementation == ft_nullptr);
    return (1);
}

// VMR-L82
FT_TEST(test_voxel_light_operation_move_active_into_live)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    voxel_light_build_operation destination;
    voxel_light_chunk previous;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(previous, 0, 0, light_probe_air, &calls, FT_FALSE));
    const auto *workspace = operation._implementation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(operation));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT(destination._implementation == workspace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step(config, &stats, &complete));
    FT_ASSERT_EQ(16U, stats.scanned_cells);
    FT_ASSERT_EQ(16U, calls);
    return (1);
}

// VMR-L81
FT_TEST(test_voxel_light_operation_self_move_preserves_progress)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    const auto *workspace = operation._implementation;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.move(operation));
    FT_ASSERT(operation._implementation == workspace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    FT_ASSERT_EQ(16U, stats.scanned_cells);
    return (1);
}

// VML-L47
FT_TEST(test_voxel_light_operation_failure_owner)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(0x51U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.set(1, 2, 3, 7U));
    g_voxel_light_failure = VOXEL_FAIL_OWNER;
    const int32_t result = operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE);
    const ft_bool consumed = (g_voxel_light_failure == VOXEL_FAIL_NONE);
    g_voxel_light_failure = VOXEL_FAIL_NONE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(7U, output.get(1, 2, 3));
    FT_ASSERT_EQ(0x51U, output.get(4, 5, 6));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    FT_ASSERT_EQ(8U, calls);
    return (1);
}

// VML-L48
FT_TEST(test_voxel_light_operation_failure_sky)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(0x51U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.set(1, 2, 3, 7U));
    g_voxel_light_failure = VOXEL_FAIL_SKY;
    const int32_t result = operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE);
    const ft_bool consumed = (g_voxel_light_failure == VOXEL_FAIL_NONE);
    g_voxel_light_failure = VOXEL_FAIL_NONE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(7U, output.get(1, 2, 3));
    FT_ASSERT_EQ(0x51U, output.get(4, 5, 6));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    FT_ASSERT_EQ(8U, calls);
    return (1);
}

// VML-L49
FT_TEST(test_voxel_light_operation_failure_block)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(0x51U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.set(1, 2, 3, 7U));
    g_voxel_light_failure = VOXEL_FAIL_BLOCK;
    const int32_t result = operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE);
    const ft_bool consumed = (g_voxel_light_failure == VOXEL_FAIL_NONE);
    g_voxel_light_failure = VOXEL_FAIL_NONE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(7U, output.get(1, 2, 3));
    FT_ASSERT_EQ(0x51U, output.get(4, 5, 6));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    FT_ASSERT_EQ(8U, calls);
    return (1);
}

// VML-L50
FT_TEST(test_voxel_light_operation_failure_cost)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(0x51U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.set(1, 2, 3, 7U));
    g_voxel_light_failure = VOXEL_FAIL_COST;
    const int32_t result = operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE);
    const ft_bool consumed = (g_voxel_light_failure == VOXEL_FAIL_NONE);
    g_voxel_light_failure = VOXEL_FAIL_NONE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(7U, output.get(1, 2, 3));
    FT_ASSERT_EQ(0x51U, output.get(4, 5, 6));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, operation._initialised_state);
    FT_ASSERT(operation._implementation == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    FT_ASSERT_EQ(8U, calls);
    return (1);
}

// VMR-O26
FT_TEST(test_voxel_light_operation_callback_error)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_error, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, operation.step(config, &stats, &complete));
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT(!complete);
    return (1);
}

// VMR-O27
FT_TEST(test_voxel_light_operation_null_callback_retry)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, operation.initialize(output, 0, 0, ft_nullptr, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    FT_ASSERT_EQ(8U, calls);
    return (1);
}

// VMR-O28
FT_TEST(test_voxel_light_operation_invalid_budget_keeps_progress)
{
    voxel_light_chunk output;
    voxel_light_build_operation operation;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.initialize(output, 0, 0, light_probe_air, &calls, FT_FALSE));
    const voxel_light_update_config config = {8U, 8U, 8U, 10000U};
    ft_bool complete = FT_FALSE;
    voxel_light_build_stats stats = {};
    voxel_light_update_config invalid = config;
    invalid.min_nodes_per_frame = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, operation.step(invalid, &stats, &complete));
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation.step(config, &stats, &complete));
    FT_ASSERT_EQ(8U, stats.scanned_cells);
    return (1);
}

// VMR-O29
FT_TEST(test_voxel_light_operation_voxel_light_build_chunk_local_null_lookup)
{
    voxel_light_chunk output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(0x23U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, voxel_light_build_chunk_local(output, 0, 0, ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(0x23U, output.get(1, 2, 3));
    return (1);
}

// VMR-O32
FT_TEST(test_voxel_light_operation_voxel_light_build_chunk_null_lookup)
{
    voxel_light_chunk output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(0x23U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, voxel_light_build_chunk(output, 0, 0, ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(0x23U, output.get(1, 2, 3));
    return (1);
}

#endif
