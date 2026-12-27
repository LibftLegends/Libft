#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_world.hpp"
#include "../../Modules/Game/game_character.hpp"
#include "../../Modules/Game/game_event_scheduler.hpp"
#include "../../Modules/Game/game_inventory.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Filesystem/filesystem.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <fcntl.h>

enum snapshot_medium
{
    SNAPSHOT_FILE,
    SNAPSHOT_STORE,
    SNAPSHOT_BUFFER
};

enum snapshot_argument
{
    INACTIVE_STORE,
    INACTIVE_CHARACTER,
    INACTIVE_INVENTORY
};

static int32_t open_snapshot_store(kv_store &store, const char *path)
{
    const char initial[] = "{\"kv_store\":{}}";
    su_file *file = su_fopen(path, O_WRONLY | O_CREAT | O_EXCL, 0600);
    FT_ASSERT(file != ft_nullptr);
    const auto written = su_fwrite(initial, 1U, sizeof(initial) - 1U, file);
    FT_ASSERT_EQ(0, su_fclose(file));
    FT_ASSERT_EQ(sizeof(initial) - 1U, written);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.initialize(path));
    return (1);
}

static int32_t check_snapshot_operand(snapshot_medium medium, ft_bool loading,
    snapshot_argument inactive, ft_bool destroyed)
{
    game_world world;
    game_character character;
    game_inventory inventory;
    kv_store store;
    ft_string path;
    ft_string buffer;
    ft_sharedptr<game_event> event(new game_event());
    int32_t error = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize(4U, 0));
    character.set_hit_points(64);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    if (medium != SNAPSHOT_BUFFER)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path(
            "libft_world_operand", ft_nullptr, &path));
    }
    // Start with a readable snapshot containing no events. A premature load
    // would clear the scheduled event or replace the live character's health.
    if (medium == SNAPSHOT_STORE)
    {
        FT_ASSERT_EQ(1, open_snapshot_store(store, path.c_str()));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, world.save_to_store(store, "slot", character, inventory));
    }
    else if (medium == SNAPSHOT_FILE)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, world.save_to_file(path.c_str(), character, inventory));
    else
        FT_ASSERT_EQ(FT_ERR_SUCCESS, world.save_to_buffer(buffer, character, inventory));
    FT_ASSERT(event.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event->initialize());
    event->set_id(15);
    event->set_duration(4);
    world.schedule_event(event);
    FT_ASSERT_EQ(1U, world.get_event_scheduler()->size());
    character.set_hit_points(32);
    game_character invalid_character;
    game_inventory invalid_inventory;
    kv_store invalid_store;
    game_character *hero = &character;
    game_inventory *bag = &inventory;
    kv_store *storage = &store;
    if (inactive == INACTIVE_CHARACTER)
    {
        hero = &invalid_character;
        if (destroyed)
            FT_ASSERT_EQ(1, test_guard_destroy(invalid_character));
    }
    else if (inactive == INACTIVE_INVENTORY)
    {
        bag = &invalid_inventory;
        if (destroyed)
            FT_ASSERT_EQ(1, test_guard_destroy(invalid_inventory));
    }
    else
    {
        storage = &invalid_store;
        if (destroyed)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, invalid_store.initialize(path.c_str()));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, invalid_store.destroy());
        }
    }
    const int32_t aborted = test_guard_abort([&]()
    {
        if (medium == SNAPSHOT_FILE && loading)
            world.load_from_file(path.c_str(), *hero, *bag);
        else if (medium == SNAPSHOT_FILE)
            world.save_to_file(path.c_str(), *hero, *bag);
        else if (medium == SNAPSHOT_STORE && loading)
            world.load_from_store(*storage, "slot", *hero, *bag);
        else if (medium == SNAPSHOT_STORE)
            world.save_to_store(*storage, "slot", *hero, *bag);
        else if (loading)
            world.load_from_buffer(buffer.c_str(), *hero, *bag);
        else
            world.save_to_buffer(buffer, *hero, *bag);
        return ;
    });
    const ft_size_t queued = world.get_event_scheduler()->size();
    const int32_t health = character.get_hit_points();
    // Read back with active destinations to detect overwritten data.
    int32_t result;
    if (medium == SNAPSHOT_FILE)
        result = world.load_from_file(path.c_str(), character, inventory);
    else if (medium == SNAPSHOT_STORE)
        result = world.load_from_store(store, "slot", character, inventory);
    else
        result = world.load_from_buffer(buffer.c_str(), character, inventory);
    if (medium == SNAPSHOT_STORE)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, store.destroy());
    if (medium != SNAPSHOT_BUFFER)
        FT_ASSERT_EQ(0, cmp_file_delete(path.c_str(), &error));
    FT_ASSERT_EQ(1, aborted);
    FT_ASSERT_EQ(1U, queued);
    FT_ASSERT_EQ(32, health);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(64, character.get_hit_points());
    FT_ASSERT_EQ(0U, world.get_event_scheduler()->size());
    return (1);
}

// GAME-RARG-49
FT_TEST(test_game_runtime_input_save_to_file_character_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_FILE, FT_FALSE,
        INACTIVE_CHARACTER, FT_FALSE));
}

// GAME-RARG-50
FT_TEST(test_game_runtime_input_save_to_file_character_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_FILE, FT_FALSE,
        INACTIVE_CHARACTER, FT_TRUE));
}

// GAME-RARG-51
FT_TEST(test_game_runtime_input_save_to_file_inventory_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_FILE, FT_FALSE,
        INACTIVE_INVENTORY, FT_FALSE));
}

// GAME-RARG-52
FT_TEST(test_game_runtime_input_save_to_file_inventory_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_FILE, FT_FALSE,
        INACTIVE_INVENTORY, FT_TRUE));
}

// GAME-RARG-53
FT_TEST(test_game_runtime_input_load_from_file_character_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_FILE, FT_TRUE,
        INACTIVE_CHARACTER, FT_FALSE));
}

// GAME-RARG-54
FT_TEST(test_game_runtime_input_load_from_file_character_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_FILE, FT_TRUE,
        INACTIVE_CHARACTER, FT_TRUE));
}

// GAME-RARG-55
FT_TEST(test_game_runtime_input_load_from_file_inventory_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_FILE, FT_TRUE,
        INACTIVE_INVENTORY, FT_FALSE));
}

// GAME-RARG-56
FT_TEST(test_game_runtime_input_load_from_file_inventory_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_FILE, FT_TRUE,
        INACTIVE_INVENTORY, FT_TRUE));
}

// GAME-RARG-57
FT_TEST(test_game_runtime_input_save_to_store_store_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_FALSE,
        INACTIVE_STORE, FT_FALSE));
}

// GAME-RARG-58
FT_TEST(test_game_runtime_input_save_to_store_store_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_FALSE,
        INACTIVE_STORE, FT_TRUE));
}

// GAME-RARG-59
FT_TEST(test_game_runtime_input_save_to_store_character_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_FALSE,
        INACTIVE_CHARACTER, FT_FALSE));
}

// GAME-RARG-60
FT_TEST(test_game_runtime_input_save_to_store_character_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_FALSE,
        INACTIVE_CHARACTER, FT_TRUE));
}

// GAME-RARG-61
FT_TEST(test_game_runtime_input_save_to_store_inventory_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_FALSE,
        INACTIVE_INVENTORY, FT_FALSE));
}

// GAME-RARG-62
FT_TEST(test_game_runtime_input_save_to_store_inventory_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_FALSE,
        INACTIVE_INVENTORY, FT_TRUE));
}

// GAME-RARG-63
FT_TEST(test_game_runtime_input_load_from_store_store_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_TRUE,
        INACTIVE_STORE, FT_FALSE));
}

// GAME-RARG-64
FT_TEST(test_game_runtime_input_load_from_store_store_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_TRUE,
        INACTIVE_STORE, FT_TRUE));
}

// GAME-RARG-65
FT_TEST(test_game_runtime_input_load_from_store_character_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_TRUE,
        INACTIVE_CHARACTER, FT_FALSE));
}

// GAME-RARG-66
FT_TEST(test_game_runtime_input_load_from_store_character_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_TRUE,
        INACTIVE_CHARACTER, FT_TRUE));
}

// GAME-RARG-67
FT_TEST(test_game_runtime_input_load_from_store_inventory_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_TRUE,
        INACTIVE_INVENTORY, FT_FALSE));
}

// GAME-RARG-68
FT_TEST(test_game_runtime_input_load_from_store_inventory_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_STORE, FT_TRUE,
        INACTIVE_INVENTORY, FT_TRUE));
}

// GAME-RARG-69
FT_TEST(test_game_runtime_input_save_to_buffer_character_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_BUFFER, FT_FALSE,
        INACTIVE_CHARACTER, FT_FALSE));
}

// GAME-RARG-70
FT_TEST(test_game_runtime_input_save_to_buffer_character_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_BUFFER, FT_FALSE,
        INACTIVE_CHARACTER, FT_TRUE));
}

// GAME-RARG-71
FT_TEST(test_game_runtime_input_save_to_buffer_inventory_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_BUFFER, FT_FALSE,
        INACTIVE_INVENTORY, FT_FALSE));
}

// GAME-RARG-72
FT_TEST(test_game_runtime_input_save_to_buffer_inventory_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_BUFFER, FT_FALSE,
        INACTIVE_INVENTORY, FT_TRUE));
}

// GAME-RARG-73
FT_TEST(test_game_runtime_input_load_from_buffer_character_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_BUFFER, FT_TRUE,
        INACTIVE_CHARACTER, FT_FALSE));
}

// GAME-RARG-74
FT_TEST(test_game_runtime_input_load_from_buffer_character_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_BUFFER, FT_TRUE,
        INACTIVE_CHARACTER, FT_TRUE));
}

// GAME-RARG-75
FT_TEST(test_game_runtime_input_load_from_buffer_inventory_fresh)
{
    return (check_snapshot_operand(SNAPSHOT_BUFFER, FT_TRUE,
        INACTIVE_INVENTORY, FT_FALSE));
}

// GAME-RARG-76
FT_TEST(test_game_runtime_input_load_from_buffer_inventory_destroyed)
{
    return (check_snapshot_operand(SNAPSHOT_BUFFER, FT_TRUE,
        INACTIVE_INVENTORY, FT_TRUE));
}
