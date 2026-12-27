#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_generation.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Game/game_voxel_region.hpp"
#include "test_cma_failure_injection.hpp"

struct voxel_axis_allocator
{
    test_cma_failure_controller controller;

    ~voxel_axis_allocator()
    {
        test_cma_failure_controller_destroy(controller);
        return ;
    }
};

// VXP-L01
FT_TEST(test_voxel_world_coordinate_fresh_set_chunk_coordinates)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.set_chunk_coordinates("1", "2");
        return ;
    }));
    return (1);
}

// VXP-L02
FT_TEST(test_voxel_world_coordinate_destroyed_set_chunk_coordinates)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.set_chunk_coordinates("1", "2");
        return ;
    }));
    return (1);
}

// VXP-L03
FT_TEST(test_voxel_world_coordinate_fresh_chunk_x)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.chunk_x();
        return ;
    }));
    return (1);
}

// VXP-L04
FT_TEST(test_voxel_world_coordinate_destroyed_chunk_x)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.chunk_x();
        return ;
    }));
    return (1);
}

// VXP-L05
FT_TEST(test_voxel_world_coordinate_fresh_chunk_z)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.chunk_z();
        return ;
    }));
    return (1);
}

// VXP-L06
FT_TEST(test_voxel_world_coordinate_destroyed_chunk_z)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.chunk_z();
        return ;
    }));
    return (1);
}

// VXP-L07
FT_TEST(test_voxel_world_coordinate_fresh_hash)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.hash();
        return ;
    }));
    return (1);
}

// VXP-L08
FT_TEST(test_voxel_world_coordinate_destroyed_hash)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.hash();
        return ;
    }));
    return (1);
}

// VXP-L09
FT_TEST(test_voxel_world_coordinate_double_initialize)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.initialize();
        return ;
    }));
    return (1);
}

// VXP-L10
FT_TEST(test_voxel_world_coordinate_copy_fresh_source)
{
    voxel_world_chunk_coordinate source;
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("42", "7"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.initialize(source);
        return ;
    }));
    return (1);
}

// VXP-L11
FT_TEST(test_voxel_world_coordinate_copy_destroyed_into_fresh)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VXP-L12
FT_TEST(test_voxel_world_coordinate_copy_destroyed_into_destroyed)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VXP-L14
FT_TEST(test_voxel_world_coordinate_copy_live_into_destroyed)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", target.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, target.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, target.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), target.hash());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", source.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, source.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", source.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, source.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), source.hash());
    return (1);
}

// VXP-L13
FT_TEST(test_voxel_world_coordinate_copy_destroyed_into_live)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("42", "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VXP-L15
FT_TEST(test_voxel_world_coordinate_copy_live_into_live)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("42", "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", target.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, target.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, target.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), target.hash());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", source.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, source.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", source.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, source.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), source.hash());
    return (1);
}

// VXP-L16
FT_TEST(test_voxel_world_coordinate_copy_self)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", source.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, source.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", source.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, source.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), source.hash());
    return (1);
}

// VXP-L17
FT_TEST(test_voxel_world_coordinate_move_fresh_source)
{
    voxel_world_chunk_coordinate source;
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("42", "7"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.move(source);
        return ;
    }));
    return (1);
}

// VXP-L18
FT_TEST(test_voxel_world_coordinate_move_destroyed_into_fresh)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VXP-L19
FT_TEST(test_voxel_world_coordinate_move_destroyed_into_destroyed)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VXP-L21
FT_TEST(test_voxel_world_coordinate_move_live_into_destroyed)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", target.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, target.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, target.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), target.hash());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VXP-L20
FT_TEST(test_voxel_world_coordinate_move_destroyed_into_live)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("42", "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VXP-L22
FT_TEST(test_voxel_world_coordinate_move_live_into_live)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("42", "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", target.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, target.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, target.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), target.hash());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VXP-L23
FT_TEST(test_voxel_world_coordinate_move_self)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", source.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, source.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", source.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, source.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), source.hash());
    return (1);
}

// VXP-L24
FT_TEST(test_voxel_world_coordinate_destroy_fresh)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.initialize(source);
        return ;
    }));
    return (1);
}

// VXP-L25
FT_TEST(test_voxel_world_coordinate_repeat_destroy)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("42", "7"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    return (1);
}

// VXP-L28
FT_TEST(test_voxel_world_coordinate_fresh_generation)
{
    voxel_world_chunk_coordinate source;
    voxel_generation_config config;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_at_world_coordinate(chunk, source, "valid", config);
        return ;
    }));
    return (1);
}

// VXP-R01
FT_TEST(test_voxel_world_coordinate_null_x)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.set_chunk_coordinates(ft_nullptr, "1"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", source.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, source.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", source.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, source.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), source.hash());
    return (1);
}

// VXP-L26
FT_TEST(test_voxel_world_coordinate_copy_x_allocation_failure)
{
    voxel_axis_allocator scope = {};
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(controller, TEST_CMA_FAILURE_ALLOCATE, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, target.initialize(source));
    FT_ASSERT_EQ(30U, controller.denied_size);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", source.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, source.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", source.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, source.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), source.hash());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", target.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, target.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, target.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), target.hash());
    return (1);
}

// VXP-R02
FT_TEST(test_voxel_world_coordinate_assign_x_allocation_failure)
{
    voxel_axis_allocator scope = {};
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("42", "7"));
    const uint64_t before = target.hash();
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(controller, TEST_CMA_FAILURE_ALLOCATE, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, target.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    FT_ASSERT_EQ(30U, controller.denied_size);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(before, target.hash());
    FT_ASSERT_EQ(0, ft_strcmp("42", target.chunk_x().c_str()));
    FT_ASSERT_EQ(0, ft_strcmp("7", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", target.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, target.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, target.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), target.hash());
    return (1);
}

// VXP-L29
FT_TEST(test_voxel_world_coordinate_destroyed_generation)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_generation_config config;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_generate_chunk_at_world_coordinate(chunk, source, "valid", config);
        return ;
    }));
    return (1);
}

// VXP-R03
FT_TEST(test_voxel_world_coordinate_null_z)
{
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.set_chunk_coordinates("1", ft_nullptr));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", source.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, source.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", source.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, source.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), source.hash());
    return (1);
}

// VXP-L27
FT_TEST(test_voxel_world_coordinate_copy_z_allocation_failure)
{
    voxel_axis_allocator scope = {};
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    voxel_world_chunk_coordinate source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(controller, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, target.initialize(source));
    FT_ASSERT_EQ(31U, controller.denied_size);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", source.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, source.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", source.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, source.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), source.hash());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", target.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, target.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, target.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), target.hash());
    return (1);
}

// VXP-R04
FT_TEST(test_voxel_world_coordinate_assign_z_allocation_failure)
{
    voxel_axis_allocator scope = {};
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    voxel_world_chunk_coordinate target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("42", "7"));
    const uint64_t before = target.hash();
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(controller, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, target.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    FT_ASSERT_EQ(31U, controller.denied_size);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(before, target.hash());
    FT_ASSERT_EQ(0, ft_strcmp("42", target.chunk_x().c_str()));
    FT_ASSERT_EQ(0, ft_strcmp("7", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_chunk_coordinates("92233720368547758081234567890", "-184467440737095516161234567890"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("92233720368547758081234567890", target.chunk_x().c_str()));
    FT_ASSERT_EQ(FT_FALSE, target.chunk_x().is_negative());
    FT_ASSERT_EQ(0, ft_strcmp("184467440737095516161234567890", target.chunk_z().c_str()));
    FT_ASSERT_EQ(FT_TRUE, target.chunk_z().is_negative());
    FT_ASSERT_EQ(UINT64_C(8268974657026001941), target.hash());
    return (1);
}

#endif
