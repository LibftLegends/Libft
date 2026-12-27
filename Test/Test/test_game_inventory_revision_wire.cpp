#include "../test_internal.hpp"
#include <cstring>
#include "../../Modules/Game/game_inventory.hpp"
#include "../../Modules/Game/game_item.hpp"
#include "../../Modules/JSon/json.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

json_group *serialize_inventory(const game_inventory &inventory);

static int32_t seed_revision_inventory(game_inventory &source)
{
    ft_sharedptr<game_item> item(new game_item());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(4U, 0));
    FT_ASSERT(item.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    item->set_item_id(73);
    item->set_max_stack(5);
    item->set_stack_size(3);
    item->set_rarity(2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_item(item));
    source.set_weight_limit(70);
    return (1);
}

static int32_t check_revision_contents(const game_inventory_snapshot &snapshot)
{
    FT_ASSERT_EQ(4U, snapshot.capacity);
    FT_ASSERT_EQ(70, snapshot.weight_limit);
    FT_ASSERT_EQ(1U, snapshot.items.size());
    FT_ASSERT_EQ(73, snapshot.items[0].item_id);
    FT_ASSERT_EQ(5, snapshot.items[0].max_stack);
    FT_ASSERT_EQ(3, snapshot.items[0].stack_size);
    FT_ASSERT_EQ(2, snapshot.items[0].rarity);
    return (1);
}

static int32_t check_revision_input(const char *digits, int32_t status,
    uint64_t expected)
{
    game_inventory source;
    game_inventory restored;
    game_inventory_snapshot snapshot{};

    FT_ASSERT_EQ(1, seed_revision_inventory(source));
    json_group *group = serialize_inventory(source);
    FT_ASSERT(group != ft_nullptr);
    if (digits == ft_nullptr)
        json_remove_item(group, "revision");
    else
        json_update_item(group, "revision", digits);
    const int32_t result = deserialize_inventory(restored, group);
    json_free_groups(group);
    FT_ASSERT_EQ(status, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.get_snapshot(snapshot));
    // The loader applies item fields before parsing the optional revision.
    FT_ASSERT_EQ(1, check_revision_contents(snapshot));
    if (digits != ft_nullptr && status == FT_ERR_SUCCESS)
        FT_ASSERT_EQ(expected, snapshot.revision);
    return (1);
}

// GIP-01
FT_TEST(test_game_inventory_revision_wire_round_trip)
{
    game_inventory source;
    game_inventory restored;
    game_inventory_snapshot snapshot{};
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, seed_revision_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT(revision > 0U);
    json_group *group = serialize_inventory(source);
    FT_ASSERT(group != ft_nullptr);
    const int32_t result = deserialize_inventory(restored, group);
    json_free_groups(group);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.get_snapshot(snapshot));
    FT_ASSERT_EQ(revision, snapshot.revision);
    FT_ASSERT_EQ(1, check_revision_contents(snapshot));
    return (1);
}

// GIP-02
FT_TEST(test_game_inventory_revision_wire_legacy)
{
    return (check_revision_input(ft_nullptr,
        FT_ERR_SUCCESS, 0U));
}

// GIP-03
FT_TEST(test_game_inventory_revision_wire_empty)
{
    return (check_revision_input("",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// GIP-04
FT_TEST(test_game_inventory_revision_wire_trailing_letter)
{
    return (check_revision_input("12x",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// GIP-05
FT_TEST(test_game_inventory_revision_wire_overflow)
{
    return (check_revision_input("18446744073709551616",
        FT_ERR_OUT_OF_RANGE, 0U));
}

// GIP-06
FT_TEST(test_game_inventory_revision_wire_maximum)
{
    return (check_revision_input("18446744073709551615",
        FT_ERR_SUCCESS, 18446744073709551615ULL));
}

FT_TEST(test_game_inventory_revision_wire_power_0)
{
    return (check_revision_input("1",
        FT_ERR_SUCCESS, 1ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_0)
{
    return (check_revision_input("0000",
        FT_ERR_SUCCESS, 0ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_0)
{
    return (check_revision_input("x8446744073709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_1)
{
    return (check_revision_input("10",
        FT_ERR_SUCCESS, 10ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_1)
{
    return (check_revision_input("0009",
        FT_ERR_SUCCESS, 9ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_1)
{
    return (check_revision_input("1x446744073709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_2)
{
    return (check_revision_input("100",
        FT_ERR_SUCCESS, 100ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_2)
{
    return (check_revision_input("00099",
        FT_ERR_SUCCESS, 99ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_2)
{
    return (check_revision_input("18x46744073709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_3)
{
    return (check_revision_input("1000",
        FT_ERR_SUCCESS, 1000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_3)
{
    return (check_revision_input("000999",
        FT_ERR_SUCCESS, 999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_3)
{
    return (check_revision_input("184x6744073709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_4)
{
    return (check_revision_input("10000",
        FT_ERR_SUCCESS, 10000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_4)
{
    return (check_revision_input("0009999",
        FT_ERR_SUCCESS, 9999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_4)
{
    return (check_revision_input("1844x744073709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_5)
{
    return (check_revision_input("100000",
        FT_ERR_SUCCESS, 100000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_5)
{
    return (check_revision_input("00099999",
        FT_ERR_SUCCESS, 99999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_5)
{
    return (check_revision_input("18446x44073709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_6)
{
    return (check_revision_input("1000000",
        FT_ERR_SUCCESS, 1000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_6)
{
    return (check_revision_input("000999999",
        FT_ERR_SUCCESS, 999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_6)
{
    return (check_revision_input("184467x4073709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_7)
{
    return (check_revision_input("10000000",
        FT_ERR_SUCCESS, 10000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_7)
{
    return (check_revision_input("0009999999",
        FT_ERR_SUCCESS, 9999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_7)
{
    return (check_revision_input("1844674x073709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_8)
{
    return (check_revision_input("100000000",
        FT_ERR_SUCCESS, 100000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_8)
{
    return (check_revision_input("00099999999",
        FT_ERR_SUCCESS, 99999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_8)
{
    return (check_revision_input("18446744x73709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_9)
{
    return (check_revision_input("1000000000",
        FT_ERR_SUCCESS, 1000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_9)
{
    return (check_revision_input("000999999999",
        FT_ERR_SUCCESS, 999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_9)
{
    return (check_revision_input("184467440x3709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_10)
{
    return (check_revision_input("10000000000",
        FT_ERR_SUCCESS, 10000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_10)
{
    return (check_revision_input("0009999999999",
        FT_ERR_SUCCESS, 9999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_10)
{
    return (check_revision_input("1844674407x709551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_11)
{
    return (check_revision_input("100000000000",
        FT_ERR_SUCCESS, 100000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_11)
{
    return (check_revision_input("00099999999999",
        FT_ERR_SUCCESS, 99999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_11)
{
    return (check_revision_input("18446744073x09551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_12)
{
    return (check_revision_input("1000000000000",
        FT_ERR_SUCCESS, 1000000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_12)
{
    return (check_revision_input("000999999999999",
        FT_ERR_SUCCESS, 999999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_12)
{
    return (check_revision_input("184467440737x9551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_13)
{
    return (check_revision_input("10000000000000",
        FT_ERR_SUCCESS, 10000000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_13)
{
    return (check_revision_input("0009999999999999",
        FT_ERR_SUCCESS, 9999999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_13)
{
    return (check_revision_input("1844674407370x551615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_14)
{
    return (check_revision_input("100000000000000",
        FT_ERR_SUCCESS, 100000000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_14)
{
    return (check_revision_input("00099999999999999",
        FT_ERR_SUCCESS, 99999999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_14)
{
    return (check_revision_input("18446744073709x51615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_15)
{
    return (check_revision_input("1000000000000000",
        FT_ERR_SUCCESS, 1000000000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_15)
{
    return (check_revision_input("000999999999999999",
        FT_ERR_SUCCESS, 999999999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_15)
{
    return (check_revision_input("184467440737095x1615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_16)
{
    return (check_revision_input("10000000000000000",
        FT_ERR_SUCCESS, 10000000000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_16)
{
    return (check_revision_input("0009999999999999999",
        FT_ERR_SUCCESS, 9999999999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_16)
{
    return (check_revision_input("1844674407370955x615",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_17)
{
    return (check_revision_input("100000000000000000",
        FT_ERR_SUCCESS, 100000000000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_17)
{
    return (check_revision_input("00099999999999999999",
        FT_ERR_SUCCESS, 99999999999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_17)
{
    return (check_revision_input("18446744073709551x15",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_18)
{
    return (check_revision_input("1000000000000000000",
        FT_ERR_SUCCESS, 1000000000000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_18)
{
    return (check_revision_input("000999999999999999999",
        FT_ERR_SUCCESS, 999999999999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_18)
{
    return (check_revision_input("184467440737095516x5",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

FT_TEST(test_game_inventory_revision_wire_power_19)
{
    return (check_revision_input("10000000000000000000",
        FT_ERR_SUCCESS, 10000000000000000000ULL));
}

FT_TEST(test_game_inventory_revision_wire_padded_19)
{
    return (check_revision_input("0009999999999999999999",
        FT_ERR_SUCCESS, 9999999999999999999ULL));
}

FT_TEST(test_game_inventory_revision_wire_bad_digit_19)
{
    return (check_revision_input("1844674407370955161x",
        FT_ERR_INVALID_ARGUMENT, 0U));
}

// GIP-07
FT_TEST(test_game_inventory_revision_wire_writer_exact_digits)
{
    game_inventory source;

    FT_ASSERT_EQ(1, seed_revision_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.restore_revision(12345678901234567890ULL));
    json_group *group = serialize_inventory(source);
    FT_ASSERT(group != ft_nullptr);
    const json_item *field = json_find_item(group, "revision");
    const ft_bool matches = field != ft_nullptr && field->value != ft_nullptr
        && std::strcmp(field->value, "12345678901234567890") == 0;
    json_free_groups(group);
    FT_ASSERT_EQ(FT_TRUE, matches);
    return (1);
}
