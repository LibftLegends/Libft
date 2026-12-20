#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_collection.hpp"

#ifdef LIBFT_TEST_BUILD

static card_game_set_entry make_entry()
{
    card_game_set_entry entry{};

    entry.printing_id = 7U;
    entry.definition_id = 107U;
    entry.set_id = 1U;
    entry.rarity_mask = CARD_GAME_RARITY_COMMON;
    entry.selection_weight = 2U;
    return (entry);
}

static card_game_product_definition make_product()
{
    card_game_product_definition product{};

    product.product_id = 9U;
    product.slot_count = 1U;
    product.slots[0] = {1U, CARD_GAME_RARITY_COMMON, 0U, 1U, 1U, FT_TRUE};
    return (product);
}

static int32_t populate(card_game_collection_engine &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_set_entry(make_entry()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_product(make_product()));
    return (1);
}

FT_TEST(test_card_game_collection_engine_duplicate_initialize)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    FT_ASSERT_EQ(1U, owner.product_count());
    FT_ASSERT_EQ(1U, owner.set_entry_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reinitialize)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.product_count());
    FT_ASSERT_EQ(0U, owner.set_entry_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_destroy_fresh)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_card_game_collection_engine_destroy_twice)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_set_entry_null)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_set_entry(7U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_set_entry_unknown)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    card_game_set_entry output{};
    output.printing_id = 98U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_set_entry(51U, &output));
    FT_ASSERT_EQ(98U, output.printing_id);
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_product_null)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_product(9U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_product_unknown)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    card_game_product_definition output{};
    output.product_id = 98U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_product(51U, &output));
    FT_ASSERT_EQ(98U, output.product_id);
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_collection_null)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_collection(7U, ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_collection_unknown)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    uint32_t output = 98U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_collection(51U, &output));
    FT_ASSERT_EQ(98U, output);
    return (1);
}

FT_TEST(test_card_game_collection_engine_register_set_entry_fresh)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_set_entry(make_entry());
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_register_product_fresh)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_product(make_product());
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_set_entry_count_fresh)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_entry_count();
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_product_count_fresh)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.product_count();
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_open_product_fresh)
{
    card_game_collection_engine owner;

    card_game_pack_result pack{};
    pack.product_id = 82U;
    pack.entry_count = 31U;
    pack.printing_ids[0] = 77U;
    uint64_t seed = 41U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.open_product(9U, &seed, &pack);
        return ;
    }));
    FT_ASSERT_EQ(82U, pack.product_id);
    FT_ASSERT_EQ(31U, pack.entry_count);
    FT_ASSERT_EQ(77U, pack.printing_ids[0]);
    FT_ASSERT_EQ(41U, seed);
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_set_entry_fresh)
{
    card_game_collection_engine owner;

    card_game_set_entry output{};
    output.printing_id = 98U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_set_entry(7U, &output);
        return ;
    }));
    FT_ASSERT_EQ(98U, output.printing_id);
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_product_fresh)
{
    card_game_collection_engine owner;

    card_game_product_definition output{};
    output.product_id = 98U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_product(9U, &output);
        return ;
    }));
    FT_ASSERT_EQ(98U, output.product_id);
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_collection_fresh)
{
    card_game_collection_engine owner;

    uint32_t output = 98U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_collection(7U, &output);
        return ;
    }));
    FT_ASSERT_EQ(98U, output);
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_register_set_entry_destroyed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_set_entry(make_entry());
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_register_product_destroyed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_product(make_product());
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_set_entry_count_destroyed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_entry_count();
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_product_count_destroyed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.product_count();
        return ;
    }));
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_open_product_destroyed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_pack_result pack{};
    pack.product_id = 82U;
    pack.entry_count = 31U;
    pack.printing_ids[0] = 77U;
    uint64_t seed = 41U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.open_product(9U, &seed, &pack);
        return ;
    }));
    FT_ASSERT_EQ(82U, pack.product_id);
    FT_ASSERT_EQ(31U, pack.entry_count);
    FT_ASSERT_EQ(77U, pack.printing_ids[0]);
    FT_ASSERT_EQ(41U, seed);
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_set_entry_destroyed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_set_entry output{};
    output.printing_id = 98U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_set_entry(7U, &output);
        return ;
    }));
    FT_ASSERT_EQ(98U, output.printing_id);
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_product_destroyed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_product_definition output{};
    output.product_id = 98U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_product(9U, &output);
        return ;
    }));
    FT_ASSERT_EQ(98U, output.product_id);
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_get_collection_destroyed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t output = 98U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_collection(7U, &output);
        return ;
    }));
    FT_ASSERT_EQ(98U, output);
    FT_ASSERT_EQ(0U, owner._set_entry_count);
    FT_ASSERT_EQ(0U, owner._product_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_product_id)
{
    card_game_collection_engine owner;
    card_game_product_definition input = make_product();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.product_id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_product(input));
    FT_ASSERT_EQ(0U, owner.product_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_slot_count)
{
    card_game_collection_engine owner;
    card_game_product_definition input = make_product();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.slot_count = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_product(input));
    FT_ASSERT_EQ(0U, owner.product_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_slot_set_id)
{
    card_game_collection_engine owner;
    card_game_product_definition input = make_product();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.slots[0].set_id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_product(input));
    FT_ASSERT_EQ(0U, owner.product_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_slot_rarity_mask)
{
    card_game_collection_engine owner;
    card_game_product_definition input = make_product();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.slots[0].rarity_mask = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_product(input));
    FT_ASSERT_EQ(0U, owner.product_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_slot_card_count)
{
    card_game_collection_engine owner;
    card_game_product_definition input = make_product();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.slots[0].card_count = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_product(input));
    FT_ASSERT_EQ(0U, owner.product_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_slot_selection_weight)
{
    card_game_collection_engine owner;
    card_game_product_definition input = make_product();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.slots[0].selection_weight = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_product(input));
    FT_ASSERT_EQ(0U, owner.product_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_too_many_slots)
{
    card_game_collection_engine owner;
    card_game_product_definition input = make_product();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.slot_count = FT_CARD_GAME_MAX_PRODUCT_SLOTS + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_product(input));
    FT_ASSERT_EQ(0U, owner.product_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_duplicate_product)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    card_game_product_definition input = make_product();
    input.slots[0].card_count = 3U;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, owner.register_product(input));
    FT_ASSERT_EQ(1U, owner.product_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_product(9U, &input));
    FT_ASSERT_EQ(1U, input.slots[0].card_count);
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_printing_id)
{
    card_game_collection_engine owner;
    card_game_set_entry input = make_entry();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.printing_id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_set_entry(input));
    FT_ASSERT_EQ(0U, owner.set_entry_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_definition_id)
{
    card_game_collection_engine owner;
    card_game_set_entry input = make_entry();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.definition_id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_set_entry(input));
    FT_ASSERT_EQ(0U, owner.set_entry_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_set_id)
{
    card_game_collection_engine owner;
    card_game_set_entry input = make_entry();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.set_id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_set_entry(input));
    FT_ASSERT_EQ(0U, owner.set_entry_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_rarity_mask)
{
    card_game_collection_engine owner;
    card_game_set_entry input = make_entry();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.rarity_mask = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_set_entry(input));
    FT_ASSERT_EQ(0U, owner.set_entry_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_reject_zero_selection_weight)
{
    card_game_collection_engine owner;
    card_game_set_entry input = make_entry();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    input.selection_weight = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_set_entry(input));
    FT_ASSERT_EQ(0U, owner.set_entry_count());
    return (1);
}

FT_TEST(test_card_game_collection_engine_duplicate_set_entry)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    card_game_set_entry input = make_entry();
    input.definition_id = 3U;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, owner.register_set_entry(input));
    FT_ASSERT_EQ(1U, owner.set_entry_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_set_entry(7U, &input));
    FT_ASSERT_EQ(107U, input.definition_id);
    return (1);
}

FT_TEST(test_card_game_collection_engine_open_null_seed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    card_game_pack_result pack{};
    pack.product_id = 82U;
    pack.entry_count = 31U;
    pack.printing_ids[0] = 77U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.open_product(9U, ft_nullptr, &pack));
    FT_ASSERT_EQ(82U, pack.product_id);
    FT_ASSERT_EQ(31U, pack.entry_count);
    FT_ASSERT_EQ(77U, pack.printing_ids[0]);
    uint32_t quantity = 77U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_collection(7U, &quantity));
    FT_ASSERT_EQ(0U, quantity);
    return (1);
}

FT_TEST(test_card_game_collection_engine_open_null_pack)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    uint64_t seed = 41U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.open_product(9U, &seed, ft_nullptr));
    FT_ASSERT_EQ(41U, seed);
    uint32_t quantity = 77U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_collection(7U, &quantity));
    FT_ASSERT_EQ(0U, quantity);
    return (1);
}

FT_TEST(test_card_game_collection_engine_open_zero_seed)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    card_game_pack_result pack{};
    pack.product_id = 82U;
    pack.entry_count = 31U;
    pack.printing_ids[0] = 77U;
    uint64_t seed = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.open_product(9U, &seed, &pack));
    FT_ASSERT_EQ(82U, pack.product_id);
    FT_ASSERT_EQ(31U, pack.entry_count);
    FT_ASSERT_EQ(77U, pack.printing_ids[0]);
    FT_ASSERT_EQ(0U, seed);
    uint32_t quantity = 77U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_collection(7U, &quantity));
    FT_ASSERT_EQ(0U, quantity);
    return (1);
}

FT_TEST(test_card_game_collection_engine_open_unknown_product)
{
    card_game_collection_engine owner;

    FT_ASSERT_EQ(1, populate(owner));
    card_game_pack_result pack{};
    pack.product_id = 82U;
    pack.entry_count = 31U;
    pack.printing_ids[0] = 77U;
    uint64_t seed = 41U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        owner.open_product(57U, &seed, &pack));
    FT_ASSERT_EQ(82U, pack.product_id);
    FT_ASSERT_EQ(31U, pack.entry_count);
    FT_ASSERT_EQ(77U, pack.printing_ids[0]);
    FT_ASSERT_EQ(41U, seed);
    uint32_t quantity = 77U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_collection(7U, &quantity));
    FT_ASSERT_EQ(0U, quantity);
    return (1);
}

FT_TEST(test_card_game_collection_engine_open_oversized_pack)
{
    card_game_collection_engine owner;
    card_game_product_definition product = make_product();
    product.slots[0].card_count = FT_CARD_GAME_MAX_PACK_ENTRIES + 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_set_entry(make_entry()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_product(product));
    card_game_pack_result pack{};
    pack.product_id = 82U;
    pack.entry_count = 31U;
    pack.printing_ids[0] = 77U;
    uint64_t seed = 41U;
    FT_ASSERT_EQ(FT_ERR_FULL,
        owner.open_product(9U, &seed, &pack));
    FT_ASSERT_EQ(82U, pack.product_id);
    FT_ASSERT_EQ(31U, pack.entry_count);
    FT_ASSERT_EQ(77U, pack.printing_ids[0]);
    FT_ASSERT_EQ(41U, seed);
    uint32_t quantity = 77U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_collection(7U, &quantity));
    FT_ASSERT_EQ(0U, quantity);
    return (1);
}

#endif
