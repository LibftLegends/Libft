#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_hooks.hpp"
#include "../../Modules/Game/game_map3d.hpp"
#include "../../Modules/Game/game_state.hpp"
#include "../../Modules/Storage/kv_store.hpp"

template <typename Owner>
static int32_t start_runtime_owner(Owner &value)
{
    return (value.initialize());
}

static int32_t start_runtime_owner(kv_store &store)
{
    return (store.initialize("Fixtures/lifecycle_store.json"));
}

template <typename Owner>
static int32_t check_runtime_reuse()
{
    Owner owner;
    const Owner &view = owner;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, view.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_runtime_owner(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, view.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, view.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_runtime_owner(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, view.get_lifecycle_state());
    return (1);
}

template <typename Owner>
static int32_t check_runtime_transfer(ft_bool retire_source)
{
    Owner source;
    Owner destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_runtime_owner(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_runtime_owner(destination));
    if (retire_source)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    else
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    if (retire_source)
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    else
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_runtime_owner(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_runtime_state_world_reuse)
{
    return (check_runtime_reuse<game_world>());
}

FT_TEST(test_game_runtime_state_world_move_from_destroyed)
{
    return (check_runtime_transfer<game_world>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_world_move_to_destroyed)
{
    return (check_runtime_transfer<game_world>(FT_FALSE));
}

FT_TEST(test_game_runtime_state_state_reuse)
{
    return (check_runtime_reuse<game_state>());
}

FT_TEST(test_game_runtime_state_state_move_from_destroyed)
{
    return (check_runtime_transfer<game_state>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_state_move_to_destroyed)
{
    return (check_runtime_transfer<game_state>(FT_FALSE));
}

FT_TEST(test_game_runtime_state_map3d_reuse)
{
    return (check_runtime_reuse<game_map3d>());
}

FT_TEST(test_game_runtime_state_map3d_move_from_destroyed)
{
    return (check_runtime_transfer<game_map3d>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_map3d_move_to_destroyed)
{
    return (check_runtime_transfer<game_map3d>(FT_FALSE));
}

FT_TEST(test_game_runtime_state_character_reuse)
{
    return (check_runtime_reuse<game_character>());
}

FT_TEST(test_game_runtime_state_character_move_from_destroyed)
{
    return (check_runtime_transfer<game_character>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_character_move_to_destroyed)
{
    return (check_runtime_transfer<game_character>(FT_FALSE));
}

FT_TEST(test_game_runtime_state_inventory_reuse)
{
    return (check_runtime_reuse<game_inventory>());
}

FT_TEST(test_game_runtime_state_inventory_move_from_destroyed)
{
    return (check_runtime_transfer<game_inventory>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_inventory_move_to_destroyed)
{
    return (check_runtime_transfer<game_inventory>(FT_FALSE));
}

FT_TEST(test_game_runtime_state_item_reuse)
{
    return (check_runtime_reuse<game_item>());
}

FT_TEST(test_game_runtime_state_item_move_from_destroyed)
{
    return (check_runtime_transfer<game_item>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_item_move_to_destroyed)
{
    return (check_runtime_transfer<game_item>(FT_FALSE));
}

FT_TEST(test_game_runtime_state_event_reuse)
{
    return (check_runtime_reuse<game_event>());
}

FT_TEST(test_game_runtime_state_event_move_from_destroyed)
{
    return (check_runtime_transfer<game_event>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_event_move_to_destroyed)
{
    return (check_runtime_transfer<game_event>(FT_FALSE));
}

FT_TEST(test_game_runtime_state_hooks_reuse)
{
    return (check_runtime_reuse<game_hooks>());
}

FT_TEST(test_game_runtime_state_hooks_move_from_destroyed)
{
    return (check_runtime_transfer<game_hooks>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_hooks_move_to_destroyed)
{
    return (check_runtime_transfer<game_hooks>(FT_FALSE));
}

FT_TEST(test_game_runtime_state_store_reuse)
{
    return (check_runtime_reuse<kv_store>());
}

FT_TEST(test_game_runtime_state_store_move_from_destroyed)
{
    return (check_runtime_transfer<kv_store>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_store_move_to_destroyed)
{
    return (check_runtime_transfer<kv_store>(FT_FALSE));
}

FT_TEST(test_game_runtime_state_handle_reuse)
{
    return (check_runtime_reuse<ft_sharedptr<game_world>>());
}

FT_TEST(test_game_runtime_state_handle_move_from_destroyed)
{
    return (check_runtime_transfer<ft_sharedptr<game_world>>(FT_TRUE));
}

FT_TEST(test_game_runtime_state_handle_move_to_destroyed)
{
    return (check_runtime_transfer<ft_sharedptr<game_world>>(FT_FALSE));
}
