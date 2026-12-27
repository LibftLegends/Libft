#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"

// VMR-L29
FT_TEST(test_voxel_light_section_destroy_before_initialization)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// VMR-L30
FT_TEST(test_voxel_light_section_destroy_twice)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VMR-L31
FT_TEST(test_voxel_light_section_reject_duplicate_initialization)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.initialize();
        return ;
    }));
    FT_ASSERT_EQ(0x7dU, source.get(317U));
    return (1);
}

// VMR-L32
FT_TEST(test_voxel_light_section_initialize_after_destroy)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.is_uniform());
    FT_ASSERT_EQ(0U, source.get_uniform());
    FT_ASSERT_EQ(0U, source.get(317U));
    return (1);
}

// VMR-L33
FT_TEST(test_voxel_light_section_get_fresh)
{
    voxel_light_section source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get(1U);
        return ;
    }));
    return (1);
}

// VMR-L34
FT_TEST(test_voxel_light_section_get_destroyed)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get(1U);
        return ;
    }));
    return (1);
}

// VMR-L35
FT_TEST(test_voxel_light_section_set_fresh)
{
    voxel_light_section source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.set(0U, 2U);
        return ;
    }));
    return (1);
}

// VMR-L36
FT_TEST(test_voxel_light_section_set_destroyed)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.set(0U, 2U);
        return ;
    }));
    return (1);
}

// VMR-L37
FT_TEST(test_voxel_light_section_fill_fresh)
{
    voxel_light_section source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.fill(3U);
        return ;
    }));
    return (1);
}

// VMR-L38
FT_TEST(test_voxel_light_section_fill_destroyed)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.fill(3U);
        return ;
    }));
    return (1);
}

// VMR-L39
FT_TEST(test_voxel_light_section_assign_dense_fresh)
{
    voxel_light_section source;
    uint8_t values[4096] = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.assign_dense(values);
        return ;
    }));
    return (1);
}

// VMR-L40
FT_TEST(test_voxel_light_section_assign_dense_destroyed)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    uint8_t values[4096] = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.assign_dense(values);
        return ;
    }));
    return (1);
}

// VMR-L41
FT_TEST(test_voxel_light_section_is_uniform_fresh)
{
    voxel_light_section source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.is_uniform();
        return ;
    }));
    return (1);
}

// VMR-L42
FT_TEST(test_voxel_light_section_is_uniform_destroyed)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.is_uniform();
        return ;
    }));
    return (1);
}

// VMR-L43
FT_TEST(test_voxel_light_section_get_uniform_fresh)
{
    voxel_light_section source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_uniform();
        return ;
    }));
    return (1);
}

// VMR-L44
FT_TEST(test_voxel_light_section_get_uniform_destroyed)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_uniform();
        return ;
    }));
    return (1);
}

// VMR-L45
FT_TEST(test_voxel_light_section_move_fresh_source)
{
    voxel_light_section source;
    voxel_light_section destination;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.move(source);
        return ;
    }));
    return (1);
}

// VMR-L46
FT_TEST(test_voxel_light_section_move_destroyed_into_fresh)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_light_section destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._lights == ft_nullptr);
    return (1);
}

// VML-L39
FT_TEST(test_voxel_light_section_move_destroyed_into_destroyed)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_light_section destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._lights == ft_nullptr);
    return (1);
}

// VML-L40
FT_TEST(test_voxel_light_section_move_destroyed_into_live)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_light_section destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._lights == ft_nullptr);
    return (1);
}

// VMR-L47
FT_TEST(test_voxel_light_section_self_move_preserves_dense_storage)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    const uint8_t *storage = source._lights;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT(source._lights == storage);
    FT_ASSERT_EQ(0x7dU, source.get(317U));
    return (1);
}

// VMR-L48
FT_TEST(test_voxel_light_section_transfer_dense_into_live)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    const uint8_t *storage = source._lights;
    voxel_light_section destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._lights == ft_nullptr);
    FT_ASSERT(destination._lights == storage);
    FT_ASSERT_EQ(0x7dU, destination.get(317U));
    return (1);
}

// VMR-L49
FT_TEST(test_voxel_light_section_transfer_dense_into_destroyed)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    const uint8_t *storage = source._lights;
    voxel_light_section destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._lights == ft_nullptr);
    FT_ASSERT(destination._lights == storage);
    FT_ASSERT_EQ(0x7dU, destination.get(317U));
    return (1);
}

// VMR-L50
FT_TEST(test_voxel_light_section_transfer_dense_into_fresh)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    const uint8_t *storage = source._lights;
    voxel_light_section destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._lights == ft_nullptr);
    FT_ASSERT(destination._lights == storage);
    FT_ASSERT_EQ(0x7dU, destination.get(317U));
    return (1);
}

#endif
