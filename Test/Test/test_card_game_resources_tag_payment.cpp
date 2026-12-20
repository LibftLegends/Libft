#include "../test_internal.hpp"
#include "../../Modules/CardGame/card_game.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// The eight tag combinations each occur exactly once. The ownership mask
// assigns the marked stacks to either player, interleaving foreign units.
static int32_t check_tag_payment(uint32_t foreign, uint32_t required,
    uint32_t amount)
{
    card_game_resource_ledger ledger;
    card_game_resource_pool pool{};
    card_game_resource_unit unit{};
    card_game_resource_requirement cost{};
    card_game_payment_plan plan{};
    uint32_t ids[8];
    uint32_t balances[2] = {};
    uint32_t remaining[8];
    uint32_t pool_id;
    uint32_t index = 0U;
    uint32_t eligible = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.register_pool(1U, 1U, 32U, &pool_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.register_pool(2U, 1U, 32U, &pool_id));
    // Exclude tag 4 for untagged costs.
    cost.forbidden_tags = 0U;
    if (required == 0U)
        cost.forbidden_tags = 4U;
    cost.required_tags = required;
    cost.resource_type_id = 1U;
    cost.amount = amount;
    while (index < 8U)
    {
        const uint32_t player = (foreign >> index) & 1U;
        remaining[index] = 1U + index % 3U;
        balances[player] += remaining[index];
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.add_units(player + 1U, 1U,
            remaining[index], index, 0U, FT_FALSE, &ids[index]));
        if (player == 0U && (index & (required | cost.forbidden_tags)) == required)
            eligible += remaining[index];
        ++index;
    }
    plan.total_amount = 99U;
    const int32_t result = ledger.create_payment_plan(1U, cost, &plan);
    if (eligible < amount)
    {
        FT_ASSERT_EQ(FT_ERR_FULL, result);
        FT_ASSERT_EQ(99U, plan.total_amount);
        FT_ASSERT_EQ(0U, plan.count);
    }
    else
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
        FT_ASSERT_EQ(amount, plan.total_amount);
        uint32_t unpaid = amount;
        uint32_t part = 0U;
        index = 0U;
        while (index < 8U && unpaid != 0U)
        {
            if ((foreign & (1U << index)) == 0U
                && (index & (required | cost.forbidden_tags)) == required)
            {
                FT_ASSERT(part < plan.count);
                const uint32_t use = std::min(unpaid, remaining[index]);
                FT_ASSERT_EQ(ids[index], plan.units[part].unit_id);
                FT_ASSERT_EQ(use, plan.units[part].amount);
                remaining[index] -= use;
                unpaid -= use;
                ++part;
            }
            ++index;
        }
        FT_ASSERT_EQ(0U, unpaid);
        FT_ASSERT_EQ(part, plan.count);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.spend(plan));
        balances[0] -= amount;
    }
    index = 0U;
    while (index < 8U)
    {
        const int32_t found = ledger.get_unit(ids[index], &unit);
        if (remaining[index] == 0U)
            FT_ASSERT_EQ(FT_ERR_NOT_FOUND, found);
        else
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, found);
            FT_ASSERT_EQ(remaining[index], unit.amount);
            FT_ASSERT_EQ(index, unit.tags);
            FT_ASSERT_EQ(1U + ((foreign >> index) & 1U), unit.owner_id);
        }
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.get_pool(1U, 1U, &pool));
    FT_ASSERT_EQ(balances[0], pool.current_amount);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.get_pool(2U, 1U, &pool));
    FT_ASSERT_EQ(balances[1], pool.current_amount);
    return (1);
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_0_pay_1)
{
    return (check_tag_payment(0U, 0U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_0_pay_2)
{
    return (check_tag_payment(0U, 0U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_0_pay_3)
{
    return (check_tag_payment(0U, 0U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_0_pay_5)
{
    return (check_tag_payment(0U, 0U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_1_pay_1)
{
    return (check_tag_payment(0U, 1U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_1_pay_2)
{
    return (check_tag_payment(0U, 1U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_1_pay_3)
{
    return (check_tag_payment(0U, 1U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_1_pay_5)
{
    return (check_tag_payment(0U, 1U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_2_pay_1)
{
    return (check_tag_payment(0U, 2U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_2_pay_2)
{
    return (check_tag_payment(0U, 2U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_2_pay_3)
{
    return (check_tag_payment(0U, 2U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_2_pay_5)
{
    return (check_tag_payment(0U, 2U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_3_pay_1)
{
    return (check_tag_payment(0U, 3U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_3_pay_2)
{
    return (check_tag_payment(0U, 3U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_3_pay_3)
{
    return (check_tag_payment(0U, 3U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_3_pay_5)
{
    return (check_tag_payment(0U, 3U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_4_pay_1)
{
    return (check_tag_payment(0U, 4U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_4_pay_2)
{
    return (check_tag_payment(0U, 4U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_4_pay_3)
{
    return (check_tag_payment(0U, 4U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_4_pay_5)
{
    return (check_tag_payment(0U, 4U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_5_pay_1)
{
    return (check_tag_payment(0U, 5U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_5_pay_2)
{
    return (check_tag_payment(0U, 5U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_5_pay_3)
{
    return (check_tag_payment(0U, 5U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_5_pay_5)
{
    return (check_tag_payment(0U, 5U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_6_pay_1)
{
    return (check_tag_payment(0U, 6U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_6_pay_2)
{
    return (check_tag_payment(0U, 6U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_6_pay_3)
{
    return (check_tag_payment(0U, 6U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_6_pay_5)
{
    return (check_tag_payment(0U, 6U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_7_pay_1)
{
    return (check_tag_payment(0U, 7U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_7_pay_2)
{
    return (check_tag_payment(0U, 7U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_7_pay_3)
{
    return (check_tag_payment(0U, 7U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_0_need_7_pay_5)
{
    return (check_tag_payment(0U, 7U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_0_pay_1)
{
    return (check_tag_payment(128U, 0U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_0_pay_2)
{
    return (check_tag_payment(128U, 0U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_0_pay_3)
{
    return (check_tag_payment(128U, 0U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_0_pay_5)
{
    return (check_tag_payment(128U, 0U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_1_pay_1)
{
    return (check_tag_payment(128U, 1U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_1_pay_2)
{
    return (check_tag_payment(128U, 1U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_1_pay_3)
{
    return (check_tag_payment(128U, 1U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_1_pay_5)
{
    return (check_tag_payment(128U, 1U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_2_pay_1)
{
    return (check_tag_payment(128U, 2U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_2_pay_2)
{
    return (check_tag_payment(128U, 2U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_2_pay_3)
{
    return (check_tag_payment(128U, 2U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_2_pay_5)
{
    return (check_tag_payment(128U, 2U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_3_pay_1)
{
    return (check_tag_payment(128U, 3U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_3_pay_2)
{
    return (check_tag_payment(128U, 3U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_3_pay_3)
{
    return (check_tag_payment(128U, 3U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_3_pay_5)
{
    return (check_tag_payment(128U, 3U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_4_pay_1)
{
    return (check_tag_payment(128U, 4U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_4_pay_2)
{
    return (check_tag_payment(128U, 4U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_4_pay_3)
{
    return (check_tag_payment(128U, 4U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_4_pay_5)
{
    return (check_tag_payment(128U, 4U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_5_pay_1)
{
    return (check_tag_payment(128U, 5U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_5_pay_2)
{
    return (check_tag_payment(128U, 5U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_5_pay_3)
{
    return (check_tag_payment(128U, 5U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_5_pay_5)
{
    return (check_tag_payment(128U, 5U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_6_pay_1)
{
    return (check_tag_payment(128U, 6U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_6_pay_2)
{
    return (check_tag_payment(128U, 6U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_6_pay_3)
{
    return (check_tag_payment(128U, 6U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_6_pay_5)
{
    return (check_tag_payment(128U, 6U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_7_pay_1)
{
    return (check_tag_payment(128U, 7U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_7_pay_2)
{
    return (check_tag_payment(128U, 7U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_7_pay_3)
{
    return (check_tag_payment(128U, 7U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_128_need_7_pay_5)
{
    return (check_tag_payment(128U, 7U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_0_pay_1)
{
    return (check_tag_payment(64U, 0U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_0_pay_2)
{
    return (check_tag_payment(64U, 0U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_0_pay_3)
{
    return (check_tag_payment(64U, 0U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_0_pay_5)
{
    return (check_tag_payment(64U, 0U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_1_pay_1)
{
    return (check_tag_payment(64U, 1U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_1_pay_2)
{
    return (check_tag_payment(64U, 1U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_1_pay_3)
{
    return (check_tag_payment(64U, 1U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_1_pay_5)
{
    return (check_tag_payment(64U, 1U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_2_pay_1)
{
    return (check_tag_payment(64U, 2U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_2_pay_2)
{
    return (check_tag_payment(64U, 2U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_2_pay_3)
{
    return (check_tag_payment(64U, 2U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_2_pay_5)
{
    return (check_tag_payment(64U, 2U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_3_pay_1)
{
    return (check_tag_payment(64U, 3U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_3_pay_2)
{
    return (check_tag_payment(64U, 3U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_3_pay_3)
{
    return (check_tag_payment(64U, 3U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_3_pay_5)
{
    return (check_tag_payment(64U, 3U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_4_pay_1)
{
    return (check_tag_payment(64U, 4U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_4_pay_2)
{
    return (check_tag_payment(64U, 4U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_4_pay_3)
{
    return (check_tag_payment(64U, 4U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_4_pay_5)
{
    return (check_tag_payment(64U, 4U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_5_pay_1)
{
    return (check_tag_payment(64U, 5U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_5_pay_2)
{
    return (check_tag_payment(64U, 5U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_5_pay_3)
{
    return (check_tag_payment(64U, 5U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_5_pay_5)
{
    return (check_tag_payment(64U, 5U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_6_pay_1)
{
    return (check_tag_payment(64U, 6U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_6_pay_2)
{
    return (check_tag_payment(64U, 6U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_6_pay_3)
{
    return (check_tag_payment(64U, 6U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_6_pay_5)
{
    return (check_tag_payment(64U, 6U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_7_pay_1)
{
    return (check_tag_payment(64U, 7U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_7_pay_2)
{
    return (check_tag_payment(64U, 7U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_7_pay_3)
{
    return (check_tag_payment(64U, 7U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_64_need_7_pay_5)
{
    return (check_tag_payment(64U, 7U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_0_pay_1)
{
    return (check_tag_payment(32U, 0U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_0_pay_2)
{
    return (check_tag_payment(32U, 0U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_0_pay_3)
{
    return (check_tag_payment(32U, 0U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_0_pay_5)
{
    return (check_tag_payment(32U, 0U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_1_pay_1)
{
    return (check_tag_payment(32U, 1U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_1_pay_2)
{
    return (check_tag_payment(32U, 1U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_1_pay_3)
{
    return (check_tag_payment(32U, 1U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_1_pay_5)
{
    return (check_tag_payment(32U, 1U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_2_pay_1)
{
    return (check_tag_payment(32U, 2U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_2_pay_2)
{
    return (check_tag_payment(32U, 2U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_2_pay_3)
{
    return (check_tag_payment(32U, 2U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_2_pay_5)
{
    return (check_tag_payment(32U, 2U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_3_pay_1)
{
    return (check_tag_payment(32U, 3U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_3_pay_2)
{
    return (check_tag_payment(32U, 3U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_3_pay_3)
{
    return (check_tag_payment(32U, 3U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_3_pay_5)
{
    return (check_tag_payment(32U, 3U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_4_pay_1)
{
    return (check_tag_payment(32U, 4U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_4_pay_2)
{
    return (check_tag_payment(32U, 4U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_4_pay_3)
{
    return (check_tag_payment(32U, 4U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_4_pay_5)
{
    return (check_tag_payment(32U, 4U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_5_pay_1)
{
    return (check_tag_payment(32U, 5U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_5_pay_2)
{
    return (check_tag_payment(32U, 5U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_5_pay_3)
{
    return (check_tag_payment(32U, 5U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_5_pay_5)
{
    return (check_tag_payment(32U, 5U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_6_pay_1)
{
    return (check_tag_payment(32U, 6U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_6_pay_2)
{
    return (check_tag_payment(32U, 6U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_6_pay_3)
{
    return (check_tag_payment(32U, 6U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_6_pay_5)
{
    return (check_tag_payment(32U, 6U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_7_pay_1)
{
    return (check_tag_payment(32U, 7U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_7_pay_2)
{
    return (check_tag_payment(32U, 7U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_7_pay_3)
{
    return (check_tag_payment(32U, 7U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_32_need_7_pay_5)
{
    return (check_tag_payment(32U, 7U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_0_pay_1)
{
    return (check_tag_payment(8U, 0U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_0_pay_2)
{
    return (check_tag_payment(8U, 0U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_0_pay_3)
{
    return (check_tag_payment(8U, 0U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_0_pay_5)
{
    return (check_tag_payment(8U, 0U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_1_pay_1)
{
    return (check_tag_payment(8U, 1U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_1_pay_2)
{
    return (check_tag_payment(8U, 1U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_1_pay_3)
{
    return (check_tag_payment(8U, 1U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_1_pay_5)
{
    return (check_tag_payment(8U, 1U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_2_pay_1)
{
    return (check_tag_payment(8U, 2U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_2_pay_2)
{
    return (check_tag_payment(8U, 2U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_2_pay_3)
{
    return (check_tag_payment(8U, 2U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_2_pay_5)
{
    return (check_tag_payment(8U, 2U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_3_pay_1)
{
    return (check_tag_payment(8U, 3U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_3_pay_2)
{
    return (check_tag_payment(8U, 3U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_3_pay_3)
{
    return (check_tag_payment(8U, 3U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_3_pay_5)
{
    return (check_tag_payment(8U, 3U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_4_pay_1)
{
    return (check_tag_payment(8U, 4U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_4_pay_2)
{
    return (check_tag_payment(8U, 4U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_4_pay_3)
{
    return (check_tag_payment(8U, 4U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_4_pay_5)
{
    return (check_tag_payment(8U, 4U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_5_pay_1)
{
    return (check_tag_payment(8U, 5U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_5_pay_2)
{
    return (check_tag_payment(8U, 5U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_5_pay_3)
{
    return (check_tag_payment(8U, 5U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_5_pay_5)
{
    return (check_tag_payment(8U, 5U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_6_pay_1)
{
    return (check_tag_payment(8U, 6U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_6_pay_2)
{
    return (check_tag_payment(8U, 6U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_6_pay_3)
{
    return (check_tag_payment(8U, 6U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_6_pay_5)
{
    return (check_tag_payment(8U, 6U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_7_pay_1)
{
    return (check_tag_payment(8U, 7U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_7_pay_2)
{
    return (check_tag_payment(8U, 7U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_7_pay_3)
{
    return (check_tag_payment(8U, 7U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_8_need_7_pay_5)
{
    return (check_tag_payment(8U, 7U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_0_pay_1)
{
    return (check_tag_payment(85U, 0U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_0_pay_2)
{
    return (check_tag_payment(85U, 0U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_0_pay_3)
{
    return (check_tag_payment(85U, 0U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_0_pay_5)
{
    return (check_tag_payment(85U, 0U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_1_pay_1)
{
    return (check_tag_payment(85U, 1U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_1_pay_2)
{
    return (check_tag_payment(85U, 1U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_1_pay_3)
{
    return (check_tag_payment(85U, 1U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_1_pay_5)
{
    return (check_tag_payment(85U, 1U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_2_pay_1)
{
    return (check_tag_payment(85U, 2U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_2_pay_2)
{
    return (check_tag_payment(85U, 2U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_2_pay_3)
{
    return (check_tag_payment(85U, 2U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_2_pay_5)
{
    return (check_tag_payment(85U, 2U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_3_pay_1)
{
    return (check_tag_payment(85U, 3U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_3_pay_2)
{
    return (check_tag_payment(85U, 3U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_3_pay_3)
{
    return (check_tag_payment(85U, 3U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_3_pay_5)
{
    return (check_tag_payment(85U, 3U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_4_pay_1)
{
    return (check_tag_payment(85U, 4U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_4_pay_2)
{
    return (check_tag_payment(85U, 4U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_4_pay_3)
{
    return (check_tag_payment(85U, 4U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_4_pay_5)
{
    return (check_tag_payment(85U, 4U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_5_pay_1)
{
    return (check_tag_payment(85U, 5U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_5_pay_2)
{
    return (check_tag_payment(85U, 5U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_5_pay_3)
{
    return (check_tag_payment(85U, 5U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_5_pay_5)
{
    return (check_tag_payment(85U, 5U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_6_pay_1)
{
    return (check_tag_payment(85U, 6U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_6_pay_2)
{
    return (check_tag_payment(85U, 6U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_6_pay_3)
{
    return (check_tag_payment(85U, 6U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_6_pay_5)
{
    return (check_tag_payment(85U, 6U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_7_pay_1)
{
    return (check_tag_payment(85U, 7U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_7_pay_2)
{
    return (check_tag_payment(85U, 7U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_7_pay_3)
{
    return (check_tag_payment(85U, 7U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_85_need_7_pay_5)
{
    return (check_tag_payment(85U, 7U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_0_pay_1)
{
    return (check_tag_payment(170U, 0U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_0_pay_2)
{
    return (check_tag_payment(170U, 0U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_0_pay_3)
{
    return (check_tag_payment(170U, 0U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_0_pay_5)
{
    return (check_tag_payment(170U, 0U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_1_pay_1)
{
    return (check_tag_payment(170U, 1U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_1_pay_2)
{
    return (check_tag_payment(170U, 1U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_1_pay_3)
{
    return (check_tag_payment(170U, 1U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_1_pay_5)
{
    return (check_tag_payment(170U, 1U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_2_pay_1)
{
    return (check_tag_payment(170U, 2U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_2_pay_2)
{
    return (check_tag_payment(170U, 2U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_2_pay_3)
{
    return (check_tag_payment(170U, 2U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_2_pay_5)
{
    return (check_tag_payment(170U, 2U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_3_pay_1)
{
    return (check_tag_payment(170U, 3U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_3_pay_2)
{
    return (check_tag_payment(170U, 3U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_3_pay_3)
{
    return (check_tag_payment(170U, 3U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_3_pay_5)
{
    return (check_tag_payment(170U, 3U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_4_pay_1)
{
    return (check_tag_payment(170U, 4U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_4_pay_2)
{
    return (check_tag_payment(170U, 4U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_4_pay_3)
{
    return (check_tag_payment(170U, 4U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_4_pay_5)
{
    return (check_tag_payment(170U, 4U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_5_pay_1)
{
    return (check_tag_payment(170U, 5U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_5_pay_2)
{
    return (check_tag_payment(170U, 5U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_5_pay_3)
{
    return (check_tag_payment(170U, 5U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_5_pay_5)
{
    return (check_tag_payment(170U, 5U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_6_pay_1)
{
    return (check_tag_payment(170U, 6U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_6_pay_2)
{
    return (check_tag_payment(170U, 6U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_6_pay_3)
{
    return (check_tag_payment(170U, 6U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_6_pay_5)
{
    return (check_tag_payment(170U, 6U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_7_pay_1)
{
    return (check_tag_payment(170U, 7U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_7_pay_2)
{
    return (check_tag_payment(170U, 7U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_7_pay_3)
{
    return (check_tag_payment(170U, 7U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_170_need_7_pay_5)
{
    return (check_tag_payment(170U, 7U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_0_pay_1)
{
    return (check_tag_payment(255U, 0U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_0_pay_2)
{
    return (check_tag_payment(255U, 0U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_0_pay_3)
{
    return (check_tag_payment(255U, 0U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_0_pay_5)
{
    return (check_tag_payment(255U, 0U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_1_pay_1)
{
    return (check_tag_payment(255U, 1U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_1_pay_2)
{
    return (check_tag_payment(255U, 1U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_1_pay_3)
{
    return (check_tag_payment(255U, 1U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_1_pay_5)
{
    return (check_tag_payment(255U, 1U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_2_pay_1)
{
    return (check_tag_payment(255U, 2U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_2_pay_2)
{
    return (check_tag_payment(255U, 2U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_2_pay_3)
{
    return (check_tag_payment(255U, 2U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_2_pay_5)
{
    return (check_tag_payment(255U, 2U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_3_pay_1)
{
    return (check_tag_payment(255U, 3U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_3_pay_2)
{
    return (check_tag_payment(255U, 3U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_3_pay_3)
{
    return (check_tag_payment(255U, 3U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_3_pay_5)
{
    return (check_tag_payment(255U, 3U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_4_pay_1)
{
    return (check_tag_payment(255U, 4U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_4_pay_2)
{
    return (check_tag_payment(255U, 4U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_4_pay_3)
{
    return (check_tag_payment(255U, 4U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_4_pay_5)
{
    return (check_tag_payment(255U, 4U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_5_pay_1)
{
    return (check_tag_payment(255U, 5U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_5_pay_2)
{
    return (check_tag_payment(255U, 5U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_5_pay_3)
{
    return (check_tag_payment(255U, 5U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_5_pay_5)
{
    return (check_tag_payment(255U, 5U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_6_pay_1)
{
    return (check_tag_payment(255U, 6U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_6_pay_2)
{
    return (check_tag_payment(255U, 6U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_6_pay_3)
{
    return (check_tag_payment(255U, 6U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_6_pay_5)
{
    return (check_tag_payment(255U, 6U, 5U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_7_pay_1)
{
    return (check_tag_payment(255U, 7U, 1U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_7_pay_2)
{
    return (check_tag_payment(255U, 7U, 2U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_7_pay_3)
{
    return (check_tag_payment(255U, 7U, 3U));
}

FT_TEST(test_card_game_resources_tag_payment_foreign_255_need_7_pay_5)
{
    return (check_tag_payment(255U, 7U, 5U));
}
