#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"

// VMR-L51
FT_TEST(test_voxel_light_chunk_destroy_before_initialization)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    return (1);
}

// VMR-L52
FT_TEST(test_voxel_light_chunk_destroy_twice)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// VMR-L53
FT_TEST(test_voxel_light_chunk_reject_duplicate_initialization)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.initialize();
        return ;
    }));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    return (1);
}

// VMR-L54
FT_TEST(test_voxel_light_chunk_initialize_after_destroy)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    uint8_t index = 0U;
    while (index < 16U)
    {
        FT_ASSERT(source.get_section(index).is_uniform());
        FT_ASSERT_EQ(0x31U, source.get_section(index).get_uniform());
        index++;
    }
    return (1);
}

// VMR-L55
FT_TEST(test_voxel_light_chunk_get_fresh)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get(1, 2, 3);
        return ;
    }));
    return (1);
}

// VMR-L56
FT_TEST(test_voxel_light_chunk_get_destroyed)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get(1, 2, 3);
        return ;
    }));
    return (1);
}

// VMR-L57
FT_TEST(test_voxel_light_chunk_set_fresh)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.set(1, 2, 3, 4U);
        return ;
    }));
    return (1);
}

// VMR-L58
FT_TEST(test_voxel_light_chunk_set_destroyed)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.set(1, 2, 3, 4U);
        return ;
    }));
    return (1);
}

// VMR-L59
FT_TEST(test_voxel_light_chunk_mutable_section_fresh)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_section(1U);
        return ;
    }));
    return (1);
}

// VMR-L60
FT_TEST(test_voxel_light_chunk_mutable_section_destroyed)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.get_section(1U);
        return ;
    }));
    return (1);
}

// VMR-L61
FT_TEST(test_voxel_light_chunk_const_section_fresh)
{
    voxel_light_chunk source;
    const voxel_light_chunk &view = source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)view.get_section(1U);
        return ;
    }));
    return (1);
}

// VMR-L62
FT_TEST(test_voxel_light_chunk_const_section_destroyed)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const voxel_light_chunk &view = source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)view.get_section(1U);
        return ;
    }));
    return (1);
}

// VMR-L63
FT_TEST(test_voxel_light_chunk_move_fresh_source)
{
    voxel_light_chunk source;
    voxel_light_chunk destination;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.move(source);
        return ;
    }));
    return (1);
}

// VMR-L64
FT_TEST(test_voxel_light_chunk_move_destroyed_into_fresh)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_light_chunk destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._sections[1]._lights == ft_nullptr);
    return (1);
}

// VML-L41
FT_TEST(test_voxel_light_chunk_move_destroyed_into_destroyed)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_light_chunk destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._sections[1]._lights == ft_nullptr);
    return (1);
}

// VML-L42
FT_TEST(test_voxel_light_chunk_move_destroyed_into_live)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    voxel_light_chunk destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._sections[1]._lights == ft_nullptr);
    return (1);
}

// VMR-L65
FT_TEST(test_voxel_light_chunk_self_move_preserves_dense_storage)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    const uint8_t *storage = source._sections[1]._lights;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT(source._sections[1]._lights == storage);
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    return (1);
}

// VMR-L66
FT_TEST(test_voxel_light_chunk_transfer_dense_into_live)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    const uint8_t *storage = source._sections[1]._lights;
    voxel_light_chunk destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._sections[1]._lights == ft_nullptr);
    FT_ASSERT(destination._sections[1]._lights == storage);
    FT_ASSERT_EQ(0x7dU, destination.get(3, 17, 5));
    return (1);
}

// VMR-L67
FT_TEST(test_voxel_light_chunk_transfer_dense_into_destroyed)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    const uint8_t *storage = source._sections[1]._lights;
    voxel_light_chunk destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._sections[1]._lights == ft_nullptr);
    FT_ASSERT(destination._sections[1]._lights == storage);
    FT_ASSERT_EQ(0x7dU, destination.get(3, 17, 5));
    return (1);
}

// VMR-L68
FT_TEST(test_voxel_light_chunk_transfer_dense_into_fresh)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    const uint8_t *storage = source._sections[1]._lights;
    voxel_light_chunk destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._sections[1]._lights == ft_nullptr);
    FT_ASSERT(destination._sections[1]._lights == storage);
    FT_ASSERT_EQ(0x7dU, destination.get(3, 17, 5));
    return (1);
}

#endif
