#include "test_rng_engine_snapshot.hpp"
#include "test_rng_owner_probe.hpp"

// RCF-01
FT_TEST(test_rng_core_scalar_range)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    int32_t remaining = 64;
    while (remaining > 0)
    {
        const int64_t value = ft_random_int();
        FT_ASSERT(value >= 0 && value <= INT32_MAX);
        --remaining;
    }
    return (1);
}

// RNG-20
FT_TEST(test_rng_core_numeric_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rng_stream_seed_sequence(7, 33, ft_nullptr, 3));
    return (1);
}

// RNG-21
FT_TEST(test_rng_core_text_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rng_stream_seed_from_string("seed", 3, ft_nullptr));
    return (1);
}

// RNG-22
FT_TEST(test_rng_core_sequence_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rng_stream_seed_sequence_from_string("seed", 33, ft_nullptr, 3));
    return (1);
}

// RNG-23
FT_TEST(test_rng_core_reversed_range)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    int32_t data[4] = {51, 52, 53, 54};
    const auto result = ft_random_int_vector(8, 1, data + 1, 2);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT((data[0] >= 51 && data[0] <= 51) && (data[1] >= 52 && data[1] <= 52) && (data[2] >= 53 && data[2] <= 53) && (data[3] >= 54 && data[3] <= 54));
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-24
FT_TEST(test_rng_core_integer_null)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    const auto result = ft_random_int_vector(1, 8, ft_nullptr, 2);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-25
FT_TEST(test_rng_core_float_null)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    const auto result = ft_random_float_vector(ft_nullptr, 2);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-26a
FT_TEST(test_rng_core_integer_empty)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    const auto result = ft_random_int_vector(1, 8, ft_nullptr, 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-26b
FT_TEST(test_rng_core_float_empty)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    const auto result = ft_random_float_vector(ft_nullptr, 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-27a
FT_TEST(test_rng_core_integer_locked)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    int32_t data[4] = {51, 52, 53, 54};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = ft_random_int_vector(1, 8, data + 1, 2);
    pt_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT((data[0] >= 51 && data[0] <= 51) && (data[1] >= 52 && data[1] <= 52) && (data[2] >= 53 && data[2] <= 53) && (data[3] >= 54 && data[3] <= 54));
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-27b
FT_TEST(test_rng_core_float_locked)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    float data[4] = {51, 52, 53, 54};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = ft_random_float_vector(data + 1, 2);
    pt_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT((data[0] >= 51 && data[0] <= 51) && (data[1] >= 52 && data[1] <= 52) && (data[2] >= 53 && data[2] <= 53) && (data[3] >= 54 && data[3] <= 54));
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-28
FT_TEST(test_rng_core_float_scalar_locked)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rng_enable_random_engine_thread_safety());
    const auto prior = pt_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = ft_random_float();
    pt_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(0.0f, result);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-29
FT_TEST(test_rng_core_exponential_zero)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    const auto result = ft_random_exponential(0.0f);
    FT_ASSERT_EQ(0.0f, result);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-30
FT_TEST(test_rng_core_poisson_zero)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    std::mt19937 reference(9173U);
    const auto result = ft_random_poisson(0.0);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    const auto next = ft_random_int();
    FT_ASSERT_EQ(expected_integer(reference), next);
    return (1);
}

// RNG-31
FT_TEST(test_rng_core_null_fallback)
{
    int32_t used = 3;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rng_secure_bytes_with_fallback(ft_nullptr, 5, &used));
    FT_ASSERT_EQ(0, used);
    return (1);
}

// RNG-35
FT_TEST(test_rng_core_get_random_element_empty)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    ft_deck<int32_t> deck;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.initialize());
    const auto result = deck.get_random_element();
    FT_ASSERT_EQ(FT_ERR_EMPTY, result.key);
    FT_ASSERT(!result.value);
    return (1);
}

// RNG-36
FT_TEST(test_rng_core_get_random_element_populated)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    ft_deck<int32_t> deck;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.initialize());
    int32_t cards[3] = {11, 22, 33};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.push_back(&cards[0]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.push_back(&cards[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.push_back(&cards[2]));
    const auto result = deck.get_random_element();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == &cards[0] || result.value == &cards[1] || result.value == &cards[2]);
    FT_ASSERT(rng_owner_probe::matches(deck, cards, 3U));
    return (1);
}

// RNG-37
FT_TEST(test_rng_core_pop_random_element_empty)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    ft_deck<int32_t> deck;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.initialize());
    const auto result = deck.pop_random_element();
    FT_ASSERT_EQ(FT_ERR_EMPTY, result.key);
    FT_ASSERT(!result.value);
    return (1);
}

// RNG-38
FT_TEST(test_rng_core_pop_random_element_populated)
{
    engine_snapshot guard;
    ft_seed_random_engine(9173U);
    ft_deck<int32_t> deck;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.initialize());
    int32_t cards[3] = {11, 22, 33};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.push_back(&cards[0]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.push_back(&cards[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deck.push_back(&cards[2]));
    const auto result = deck.pop_random_element();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == &cards[0] || result.value == &cards[1] || result.value == &cards[2]);
    FT_ASSERT_EQ(2U, deck.size());
    FT_ASSERT(deck[0] != deck[1]);
    ft_size_t index = 0;
    while (index < 3U)
    {
        const ft_bool present = deck[0] == &cards[index] || deck[1] == &cards[index];
        FT_ASSERT(present == (result.value != &cards[index]));
        ++index;
    }
    return (1);
}

// RNG-45
FT_TEST(test_rng_core_weight_zero)
{
    int32_t items[5]{};
    ft_loot_table<int32_t> table;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, table.add_element(&items[index], 1, 0));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, table.add_element(&items[4], 0, 0));
    FT_ASSERT(rng_owner_probe::ordered(table, items, 4U));
    return (1);
}

// RNG-45b
FT_TEST(test_rng_core_weight_negative)
{
    int32_t items[5]{};
    ft_loot_table<int32_t> table;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, table.add_element(&items[index], 1, 0));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, table.add_element(&items[4], -1, 0));
    FT_ASSERT(rng_owner_probe::ordered(table, items, 4U));
    return (1);
}

// RNG-46
FT_TEST(test_rng_core_growth_retry)
{
    int32_t items[5]{};
    ft_loot_table<int32_t> table;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, table.add_element(&items[index], 1, 0));
        ++index;
    }
    cma_set_alloc_limit(1U);
    const auto result = table.add_element(&items[4], 1, 0);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(rng_owner_probe::ordered(table, items, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.add_element(&items[4], 1, 0));
    FT_ASSERT(rng_owner_probe::ordered(table, items, 5U));
    return (1);
}

// RNG-47
FT_TEST(test_rng_core_copy_retry)
{
    int32_t items[5]{};
    ft_loot_table<int32_t> table;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.initialize());
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, table.add_element(&items[index], 1, 0));
        ++index;
    }
    ft_loot_table<int32_t> target;
    cma_set_alloc_limit(1U);
    const auto result = target.initialize(table);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::ordered(table, items, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(table));
    FT_ASSERT(rng_owner_probe::ordered(target, items, 4U));
    FT_ASSERT(rng_owner_probe::storage(target) != rng_owner_probe::storage(table));
    return (1);
}
