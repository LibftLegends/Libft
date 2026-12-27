#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_voxel_chunk.hpp"

// GVB-47
FT_TEST(test_game_voxel_chunk_section_get_block_owner_fresh)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_block(51U);
        return ;
    }));
    return (1);
}

// GVB-48
FT_TEST(test_game_voxel_chunk_section_get_block_owner_destroyed)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_block(51U);
        return ;
    }));
    return (1);
}

// GVB-49
FT_TEST(test_game_voxel_chunk_section_set_block_owner_fresh)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_block(51U, 42U);
        return ;
    }));
    return (1);
}

// GVB-50
FT_TEST(test_game_voxel_chunk_section_set_block_owner_destroyed)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_block(51U, 42U);
        return ;
    }));
    return (1);
}

// GVB-51
FT_TEST(test_game_voxel_chunk_section_get_error_owner_fresh)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GVB-52
FT_TEST(test_game_voxel_chunk_section_get_error_owner_destroyed)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// GVB-53
FT_TEST(test_game_voxel_chunk_section_get_error_str_owner_fresh)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// GVB-54
FT_TEST(test_game_voxel_chunk_section_get_error_str_owner_destroyed)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str());
    return (1);
}

// GVB-57
FT_TEST(test_game_voxel_chunk_section_is_uniform_owner_fresh)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_uniform();
        return ;
    }));
    return (1);
}

// GVB-58
FT_TEST(test_game_voxel_chunk_section_is_uniform_owner_destroyed)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_uniform();
        return ;
    }));
    return (1);
}

// GVB-59
FT_TEST(test_game_voxel_chunk_section_is_materialized_owner_fresh)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_materialized();
        return ;
    }));
    return (1);
}

// GVB-60
FT_TEST(test_game_voxel_chunk_section_is_materialized_owner_destroyed)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_materialized();
        return ;
    }));
    return (1);
}

// GVB-61
FT_TEST(test_game_voxel_chunk_section_get_uniform_block_owner_fresh)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_uniform_block();
        return ;
    }));
    return (1);
}

// GVB-62
FT_TEST(test_game_voxel_chunk_section_get_uniform_block_owner_destroyed)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_uniform_block();
        return ;
    }));
    return (1);
}

// GVB-63
FT_TEST(test_game_voxel_chunk_section_get_palette_size_owner_fresh)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_palette_size();
        return ;
    }));
    return (1);
}

// GVB-64
FT_TEST(test_game_voxel_chunk_section_get_palette_size_owner_destroyed)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_palette_size();
        return ;
    }));
    return (1);
}

// GVB-65
FT_TEST(test_game_voxel_chunk_section_get_palette_block_owner_fresh)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_palette_block(0U);
        return ;
    }));
    return (1);
}

// GVB-66
FT_TEST(test_game_voxel_chunk_section_get_palette_block_owner_destroyed)
{
    game_voxel_chunk_section owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_palette_block(0U);
        return ;
    }));
    return (1);
}

// GVB-67
FT_TEST(test_game_voxel_chunk_section_serialize_owner_fresh)
{
    game_voxel_chunk_section owner;
    ft_byte_buffer buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.serialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(0U, buffer.size());
    return (1);
}

// GVB-68
FT_TEST(test_game_voxel_chunk_section_serialize_owner_destroyed)
{
    game_voxel_chunk_section owner;
    ft_byte_buffer buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.serialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(0U, buffer.size());
    return (1);
}

// GVB-69
FT_TEST(test_game_voxel_chunk_section_serialize_buffer_fresh)
{
    game_voxel_chunk_section owner;
    ft_byte_buffer buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_block(51U, 42U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.serialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(42U, owner.get_block(51U));
    return (1);
}

// GVB-70
FT_TEST(test_game_voxel_chunk_section_serialize_buffer_destroyed)
{
    game_voxel_chunk_section owner;
    ft_byte_buffer buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_block(51U, 42U));
    FT_ASSERT_EQ(1, test_guard_destroy(buffer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.serialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(42U, owner.get_block(51U));
    return (1);
}

// GVB-71
FT_TEST(test_game_voxel_chunk_section_deserialize_buffer_fresh)
{
    game_voxel_chunk_section owner;
    ft_byte_buffer buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_block(51U, 42U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.deserialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(42U, owner.get_block(51U));
    return (1);
}

// GVB-72
FT_TEST(test_game_voxel_chunk_section_deserialize_buffer_destroyed)
{
    game_voxel_chunk_section owner;
    ft_byte_buffer buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_block(51U, 42U));
    FT_ASSERT_EQ(1, test_guard_destroy(buffer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.deserialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(42U, owner.get_block(51U));
    return (1);
}

// GVB-73
FT_TEST(test_game_voxel_chunk_serialize_buffer_fresh)
{
    game_voxel_chunk owner;
    ft_byte_buffer buffer;
    uint32_t block = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_generated_block(1, 23, 3, 42U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.serialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_block(1, 23, 3, &block));
    FT_ASSERT_EQ(42U, block);
    return (1);
}

// GVB-74
FT_TEST(test_game_voxel_chunk_serialize_buffer_destroyed)
{
    game_voxel_chunk owner;
    ft_byte_buffer buffer;
    uint32_t block = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_generated_block(1, 23, 3, 42U));
    FT_ASSERT_EQ(1, test_guard_destroy(buffer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.serialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_block(1, 23, 3, &block));
    FT_ASSERT_EQ(42U, block);
    return (1);
}

// GVB-75
FT_TEST(test_game_voxel_chunk_deserialize_buffer_fresh)
{
    game_voxel_chunk owner;
    ft_byte_buffer buffer;
    uint32_t block = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_generated_block(1, 23, 3, 42U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.deserialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_block(1, 23, 3, &block));
    FT_ASSERT_EQ(42U, block);
    return (1);
}

// GVB-76
FT_TEST(test_game_voxel_chunk_deserialize_buffer_destroyed)
{
    game_voxel_chunk owner;
    ft_byte_buffer buffer;
    uint32_t block = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_generated_block(1, 23, 3, 42U));
    FT_ASSERT_EQ(1, test_guard_destroy(buffer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.deserialize(buffer);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_block(1, 23, 3, &block));
    FT_ASSERT_EQ(42U, block);
    return (1);
}

// GVB-77
FT_TEST(test_game_voxel_chunk_section_deserialize_destination_destroyed)
{
    game_voxel_chunk_section source;
    game_voxel_chunk_section destination;
    ft_byte_buffer buffer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_block(51U, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_block(4095U, 79U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize(buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.reset_read_position());
    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.deserialize(buffer));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(42U, destination.get_block(51U));
    FT_ASSERT_EQ(79U, destination.get_block(4095U));
    FT_ASSERT_EQ(GAME_VOXEL_AIR_BLOCK, destination.get_block(50U));
    FT_ASSERT_EQ(0U, buffer.remaining());
    return (1);
}
