#include "test_lifecycle_guard_fixture.hpp"
#include "test_game_allocation_fixture.hpp"
#include "../../Modules/Game/game_character_snapshot.hpp"
#include "../../Modules/Game/game_character.hpp"
#include "../../Modules/Game/game_world.hpp"
#include "../../Modules/JSon/json.hpp"
#include <new>

json_group *serialize_inventory(const game_inventory &inventory);
json_group *serialize_equipment(const game_character &character);
json_group *serialize_quest(const game_quest &quest);
int32_t deserialize_equipment(game_character &character, json_group *group);
int32_t deserialize_quest(game_quest &quest, json_group *group);

static int32_t make_restore_item(ft_sharedptr<game_item> &item, int32_t identifier)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    item->set_item_id(identifier);
    item->set_max_stack(1);
    item->set_stack_size(1);
    item->set_width(1);
    item->set_height(1);
    return (1);
}

static int32_t check_inventory_field(const char *field)
{
    game_inventory source;
    game_inventory restored;
    ft_sharedptr<game_item> item;

    FT_ASSERT_EQ(1, make_restore_item(item, 73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_item(item));
    json_group *group = serialize_inventory(source);
    FT_ASSERT(group != ft_nullptr);
    const ft_bool present = json_find_item(group, field) != ft_nullptr;
    json_remove_item(group, field);
    const int32_t result = deserialize_inventory(restored, group);
    json_free_groups(group);
    FT_ASSERT_EQ(FT_TRUE, present);
    FT_ASSERT_EQ(FT_ERR_GAME_GENERAL_ERROR, result);
    FT_ASSERT_EQ(0U, restored.get_items().size());
    FT_ASSERT_EQ(0, restored.count_item(73));
    return (1);
}

static int32_t check_inventory_acquisition(ft_size_t call, ft_size_t expected_size)
{
    game_inventory source;
    game_inventory restored;
    ft_sharedptr<game_item> item;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(1, make_restore_item(item, 73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_item(item));
    json_group *group = serialize_inventory(source);
    FT_ASSERT(group != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, call));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    int32_t result;
    try
    {
        result = deserialize_inventory(restored, group);
    }
    catch (const std::bad_alloc &)
    {
        result = FT_ERR_INVALID_OPERATION;
    }
    const ft_size_t items = restored.get_items().size();
    const ft_size_t denied = controller.denied_size;
    const int32_t destroyed = restored.destroy();
    const ft_size_t live = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    const int32_t retry = deserialize_inventory(restored, group);
    json_free_groups(group);
    FT_ASSERT_EQ(expected_size, denied);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(0U, items);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(1, restored.count_item(73));
    return (1);
}

static int32_t check_equipment_acquisition(ft_size_t call, ft_size_t expected_size)
{
    game_character source;
    game_character restored;
    ft_sharedptr<game_item> helmet;
    ft_sharedptr<game_item> previous;
    ft_sharedptr<game_item> observed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.initialize());
    FT_ASSERT_EQ(1, make_restore_item(helmet, 73));
    FT_ASSERT_EQ(1, make_restore_item(previous, 17));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.equip_item(EQUIP_HEAD, helmet));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.equip_item(EQUIP_HEAD, previous));
    json_group *group = serialize_equipment(source);
    FT_ASSERT(group != ft_nullptr);
    const int32_t matched = check_game_allocation_failure(call, [&]()
    {
        return (deserialize_equipment(restored, group));
    }, expected_size);
    const int32_t read = restored.read_equipped_item(EQUIP_HEAD, observed);
    const int32_t retry = deserialize_equipment(restored, group);
    json_free_groups(group);
    FT_ASSERT_EQ(1, matched);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read);
    FT_ASSERT_EQ(previous.get(), observed.get());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    ft_sharedptr<game_item> replacement;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.read_equipped_item(EQUIP_HEAD, replacement));
    FT_ASSERT(replacement.get() != ft_nullptr);
    FT_ASSERT_EQ(73, replacement->get_item_id());
    return (1);
}

// GSNP-15
FT_TEST(test_game_checkpoint_inventory_object)
{
    FT_ASSERT_EQ(1, check_inventory_acquisition(2U, sizeof(game_item)));
    return (1);
}

// GSNP-16
FT_TEST(test_game_checkpoint_inventory_control)
{
    FT_ASSERT_EQ(1, check_inventory_acquisition(3U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GSNP-17
FT_TEST(test_game_checkpoint_equipment_object)
{
    FT_ASSERT_EQ(1, check_equipment_acquisition(1U, sizeof(game_item)));
    return (1);
}

// GSNP-18
FT_TEST(test_game_checkpoint_equipment_control)
{
    FT_ASSERT_EQ(1, check_equipment_acquisition(2U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GSNP-22
FT_TEST(test_game_checkpoint_inventory_no_capacity)
{
    FT_ASSERT_EQ(1, check_inventory_field("capacity"));
    return (1);
}

// GSNP-23
FT_TEST(test_game_checkpoint_inventory_no_weight_limit)
{
    FT_ASSERT_EQ(1, check_inventory_field("weight_limit"));
    return (1);
}

// GSNP-24
FT_TEST(test_game_checkpoint_inventory_no_current_weight)
{
    FT_ASSERT_EQ(1, check_inventory_field("current_weight"));
    return (1);
}

// GSNP-25
FT_TEST(test_game_checkpoint_inventory_no_used_slots)
{
    FT_ASSERT_EQ(1, check_inventory_field("used_slots"));
    return (1);
}

// GSNP-26
FT_TEST(test_game_checkpoint_inventory_no_item_count)
{
    FT_ASSERT_EQ(1, check_inventory_field("item_count"));
    return (1);
}

static int32_t check_reward_acquisition(ft_size_t call, ft_size_t expected_size,
    ft_bool grow)
{
    game_quest source;
    game_quest restored;
    ft_string text;
    ft_sharedptr<game_item> reward;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("prior quest text"));
    restored.set_description(text);
    restored.set_objective(text);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.assign("camp", 4U));
    source.set_description(text);
    source.set_objective(text);
    FT_ASSERT_EQ(1, make_restore_item(reward, 73));
    const ft_size_t capacity = restored.get_reward_items().capacity();
    ft_size_t count = 1U;
    if (grow)
    {
        count = capacity + 1U;
        // Two temporary strings and a pair of allocations for every reward.
        call = 2U + 2U * count + 1U;
        expected_size = 2U * capacity * sizeof(ft_sharedptr<game_item>);
    }
    while (source.get_reward_items().size() < count)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_reward_items().push_back(reward));
    json_group *group = serialize_quest(source);
    FT_ASSERT(group != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, call));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    int32_t result;
    try
    {
        result = deserialize_quest(restored, group);
    }
    catch (const std::bad_alloc &)
    {
        result = FT_ERR_INVALID_OPERATION;
    }
    const ft_size_t published = restored.get_reward_items().size();
    const ft_size_t denied = controller.denied_size;
    const int32_t destroyed = restored.destroy();
    const ft_size_t live = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    const int32_t initialized = restored.initialize();
    const int32_t retry = deserialize_quest(restored, group);
    json_free_groups(group);
    FT_ASSERT_EQ(expected_size, denied);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(0U, published);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialized);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(count, restored.get_reward_items().size());
    FT_ASSERT_EQ(73, restored.get_reward_items()[count - 1U]->get_item_id());
    return (1);
}

static int32_t check_quest_text_failure(ft_size_t call, ft_size_t expected_size)
{
    game_quest source;
    game_quest restored;
    ft_string text;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("prior quest text"));
    restored.set_description(text);
    restored.set_objective(text);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.assign("camp", 4U));
    source.set_description(text);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.assign("find water", 10U));
    source.set_objective(text);
    json_group *group = serialize_quest(source);
    FT_ASSERT(group != ft_nullptr);
    const int32_t matched = check_game_allocation_failure(call, [&]()
    {
        return (deserialize_quest(restored, group));
    }, expected_size);
    const ft_bool old_description = ft_strcmp(restored.get_description().c_str(),
        "prior quest text") == 0;
    const ft_bool old_objective = ft_strcmp(restored.get_objective().c_str(),
        "prior quest text") == 0;
    const int32_t retry = deserialize_quest(restored, group);
    json_free_groups(group);
    FT_ASSERT_EQ(1, matched);
    if (call == 1U)
        FT_ASSERT_EQ(FT_TRUE, old_description);
    FT_ASSERT_EQ(FT_TRUE, old_objective);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_STR_EQ("camp", restored.get_description().c_str());
    FT_ASSERT_STR_EQ("find water", restored.get_objective().c_str());
    return (1);
}

// GSNP-19
FT_TEST(test_game_checkpoint_reward_object)
{
    FT_ASSERT_EQ(1, check_reward_acquisition(3U, sizeof(game_item), FT_FALSE));
    return (1);
}

// GSNP-20
FT_TEST(test_game_checkpoint_reward_control)
{
    FT_ASSERT_EQ(1, check_reward_acquisition(4U, sizeof(std::atomic<ft_size_t>), FT_FALSE));
    return (1);
}

// GSNP-21
FT_TEST(test_game_checkpoint_reward_growth)
{
    FT_ASSERT_EQ(1, check_reward_acquisition(0U, 0U, FT_TRUE));
    return (1);
}

// GSNP-27
FT_TEST(test_game_checkpoint_quest_description)
{
    FT_ASSERT_EQ(1, check_quest_text_failure(1U, 9U));
    return (1);
}

// GSNP-28
FT_TEST(test_game_checkpoint_quest_objective)
{
    FT_ASSERT_EQ(1, check_quest_text_failure(2U, 21U));
    return (1);
}
