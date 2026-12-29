#include "test_lifecycle_guard_fixture.hpp"
#include "test_game_allocation_fixture.hpp"
#include "../../Modules/Game/game_character_snapshot.hpp"
#include "../../Modules/Game/game_character.hpp"
#include "../../Modules/Game/game_world.hpp"

static int32_t check_checkpoint_guard(ft_string &output, const game_character &character,
    const game_inventory &inventory)
{
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t aborted = test_guard_abort([&]()
    {
        (void)game_character_save_snapshot(output, character, inventory);
        return ;
    });
    pt_recursive_mutex_lock_override_error_code.store(previous);
    return (aborted);
}

// GSNP-01
FT_TEST(test_game_checkpoint_output_fresh)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.enable_thread_safety());
    FT_ASSERT_EQ(1, check_checkpoint_guard(output, character, inventory));
    FT_ASSERT_EQ(FT_FALSE, output.is_initialised());
    return (1);
}

// GSNP-02
FT_TEST(test_game_checkpoint_output_destroyed)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.enable_thread_safety());
    FT_ASSERT_EQ(1, test_guard_destroy(output));
    FT_ASSERT_EQ(1, check_checkpoint_guard(output, character, inventory));
    FT_ASSERT_EQ(FT_FALSE, output.is_initialised());
    return (1);
}

// GSNP-03
FT_TEST(test_game_checkpoint_character_fresh)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.enable_thread_safety());
    FT_ASSERT_EQ(1, check_checkpoint_guard(output, character, inventory));
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// GSNP-04
FT_TEST(test_game_checkpoint_character_destroyed)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.enable_thread_safety());
    FT_ASSERT_EQ(1, test_guard_destroy(character));
    FT_ASSERT_EQ(1, check_checkpoint_guard(output, character, inventory));
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// GSNP-05
FT_TEST(test_game_checkpoint_inventory_fresh)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.enable_thread_safety());
    FT_ASSERT_EQ(1, check_checkpoint_guard(output, character, inventory));
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// GSNP-06
FT_TEST(test_game_checkpoint_inventory_destroyed)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.enable_thread_safety());
    FT_ASSERT_EQ(1, test_guard_destroy(inventory));
    FT_ASSERT_EQ(1, check_checkpoint_guard(output, character, inventory));
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// GSNP-07
FT_TEST(test_game_checkpoint_inventory_lock_retry)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;

    pt_recursive_mutex_fail_lock_for_test = inventory._mutex;
    const int32_t result = game_character_save_snapshot(output, character, inventory);
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_character_save_snapshot(output, character, inventory));
    FT_ASSERT(output.size() > 5U);
    return (1);
}

// GSNP-08
FT_TEST(test_game_checkpoint_character_lock_retry)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;

    pt_recursive_mutex_fail_lock_for_test = character._mutex;
    const int32_t result = game_character_save_snapshot(output, character, inventory);
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_character_save_snapshot(output, character, inventory));
    FT_ASSERT(output.size() > 5U);
    return (1);
}

// GSNP-09
FT_TEST(test_game_checkpoint_skill_lock_retry)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    game_skill skill;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, skill.initialize());
    skill.set_id(73);
    skill.set_level(5);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.add_skill(skill));
    game_skill *stored = character.get_skill(73);
    FT_ASSERT(stored != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stored->enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;

    pt_recursive_mutex_fail_lock_for_test = stored->_mutex;
    const int32_t result = game_character_save_snapshot(output, character, inventory);
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_character_save_snapshot(output, character, inventory));
    FT_ASSERT(output.size() > 5U);
    return (1);
}

// GSNP-10
FT_TEST(test_game_checkpoint_equipment_lock_retry)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    ft_sharedptr<game_item> helmet;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, helmet.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, helmet->initialize());
    helmet->set_item_id(42);
    helmet->set_max_stack(1);
    helmet->set_stack_size(1);
    helmet->set_width(1);
    helmet->set_height(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.equip_item(EQUIP_HEAD, helmet));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, helmet->enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;

    pt_recursive_mutex_fail_lock_for_test = helmet->_mutex;
    const int32_t result = game_character_save_snapshot(output, character, inventory);
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_character_save_snapshot(output, character, inventory));
    FT_ASSERT(output.size() > 5U);
    return (1);
}

// GSNP-11
FT_TEST(test_game_checkpoint_initial_reserve_retry)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto previous = game_checkpoint_fail_allocation;
    game_checkpoint_fail_allocation = CHECKPOINT_INITIAL_RESERVE;
    const int32_t result = game_character_save_snapshot(output, character, inventory);
    const auto pending = game_checkpoint_fail_allocation;
    game_checkpoint_fail_allocation = previous;
    FT_ASSERT_EQ(CHECKPOINT_NO_FAILURE, pending);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_character_save_snapshot(output, character, inventory));
    FT_ASSERT(output.size() > 5U);
    return (1);
}

// GSNP-12
FT_TEST(test_game_checkpoint_skill_record_retry)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    game_skill skill;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, skill.initialize());
    skill.set_id(73);
    skill.set_level(5);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.add_skill(skill));
    const auto previous = game_checkpoint_fail_allocation;
    game_checkpoint_fail_allocation = CHECKPOINT_SKILL_RECORD;
    const int32_t result = game_character_save_snapshot(output, character, inventory);
    const auto pending = game_checkpoint_fail_allocation;
    game_checkpoint_fail_allocation = previous;
    FT_ASSERT_EQ(CHECKPOINT_NO_FAILURE, pending);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_character_save_snapshot(output, character, inventory));
    FT_ASSERT(output.size() > 5U);
    return (1);
}

// GSNP-13
FT_TEST(test_game_checkpoint_skill_reserve_retry)
{
    game_character character;
    game_inventory inventory;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    game_skill skill;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, skill.initialize());
    skill.set_id(73);
    skill.set_level(5);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.add_skill(skill));
    const auto previous = game_checkpoint_fail_allocation;
    game_checkpoint_fail_allocation = CHECKPOINT_SKILL_RESERVE;
    const int32_t result = game_character_save_snapshot(output, character, inventory);
    const auto pending = game_checkpoint_fail_allocation;
    game_checkpoint_fail_allocation = previous;
    FT_ASSERT_EQ(CHECKPOINT_NO_FAILURE, pending);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_character_save_snapshot(output, character, inventory));
    FT_ASSERT(output.size() > 5U);
    return (1);
}

// GSNP-14
FT_TEST(test_game_checkpoint_output_growth_retry)
{
    game_character character;
    game_inventory inventory;
    ft_string output;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t seeded = output.initialize("prior");
    const int32_t armed = test_cma_failure_controller_fail_next(controller,
        TEST_CMA_FAILURE_REALLOCATE);
    const int32_t result = game_character_save_snapshot(output, character, inventory);
    const ft_size_t denied = controller.denied_size;
    const ft_bool intact = output.size() == 5U && ft_strcmp(output.c_str(), "prior") == 0;
    const int32_t retry = game_character_save_snapshot(output, character, inventory);
    const ft_size_t length = output.size();
    const int32_t destroyed = output.destroy();
    const ft_size_t live = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seeded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_TRUE, intact);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT(length > 5U);
    FT_ASSERT(denied > length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

// GSNP-29
FT_TEST(test_game_checkpoint_world_revives_destroyed_buffer)
{
    game_character character;
    game_inventory inventory;
    ft_string output;
    game_world world;
    ft_string expected;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    character.set_hit_points(77);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inventory.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.save_to_buffer(expected, character, inventory));
    FT_ASSERT_EQ(1, test_guard_destroy(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.save_to_buffer(output, character, inventory));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_EQ(expected.size(), output.size());
    FT_ASSERT_STR_EQ(expected.c_str(), output.c_str());
    return (1);
}
