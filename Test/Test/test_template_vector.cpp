#include "../test_internal.hpp"
#include "../../Modules/Template/vector.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static int vector_expect_sigabrt(void (*operation)(void))
{
    return (test_expect_sigabrt_signal(operation));
}

static ft_bool g_vector_get_error_returned = FT_FALSE;
static int32_t g_vector_get_error_result = FT_ERR_SUCCESS;
static ft_bool g_vector_get_error_str_returned = FT_FALSE;
static const char *g_vector_get_error_str_result = ft_nullptr;

static void vector_get_error_uninitialised_operation(void)
{
    ft_vector<int> vector_value;

    g_vector_get_error_result = vector_value.get_error();
    g_vector_get_error_returned = FT_TRUE;
    return ;
}

static void vector_get_error_str_uninitialised_operation(void)
{
    ft_vector<int> vector_value;

    g_vector_get_error_str_result = vector_value.get_error_str();
    g_vector_get_error_str_returned = FT_TRUE;
    return ;
}

FT_TEST(test_ft_vector_ft_string_growth)
{
    ft_size_t allocation_count_before = 0;
    ft_size_t free_count_before = 0;
    cma_get_stats(&allocation_count_before, &free_count_before);
    {
        ft_vector<ft_string> string_vector;
        const char *sample_values[] = {
            "alpha",
            "bravo",
            "charlie",
            "delta",
            "echo",
            "foxtrot",
            "golf",
            "hotel",
            "india"
        };
        const ft_size_t sample_count = sizeof(sample_values) / sizeof(sample_values[0]);
        size_t push_index = 0;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, string_vector.initialize());
        while (push_index < sample_count)
        {
            ft_string stored_value;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, stored_value.initialize(sample_values[push_index]));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, string_vector.push_back(stored_value));
            ++push_index;
        }
        FT_ASSERT_EQ(sample_count, string_vector.size());
        FT_ASSERT(string_vector.capacity() >= sample_count);
        size_t verify_index = 0;
        while (verify_index < sample_count)
        {
            FT_ASSERT(string_vector[verify_index] == sample_values[verify_index]);
            ++verify_index;
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, string_vector.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, string_vector.destroy());
    }
    ft_size_t allocation_count_after = 0;
    ft_size_t free_count_after = 0;
    cma_get_stats(&allocation_count_after, &free_count_after);
    FT_ASSERT(allocation_count_after >= allocation_count_before);
    FT_ASSERT(free_count_after >= free_count_before);
    ft_size_t allocation_delta = allocation_count_after - allocation_count_before;
    ft_size_t free_delta = free_count_after - free_count_before;
    FT_ASSERT_EQ(allocation_delta, free_delta);
    return (1);
}

FT_TEST(test_ft_vector_small_buffer_inline_capacity)
{
    ft_size_t allocation_count_before = 0;
    ft_size_t free_count_before = 0;
    cma_get_stats(&allocation_count_before, &free_count_before);
    {
        ft_vector<int> inline_vector;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, inline_vector.initialize());
        size_t inline_capacity = inline_vector.capacity();
        FT_ASSERT(inline_capacity > 0);
        size_t push_index = 0;
        while (push_index < inline_capacity)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, inline_vector.push_back(static_cast<int>(push_index)));
            ++push_index;
        }
        ft_size_t allocation_count_mid = 0;
        ft_size_t free_count_mid = 0;
        cma_get_stats(&allocation_count_mid, &free_count_mid);
        FT_ASSERT_EQ(allocation_count_before, allocation_count_mid);
        FT_ASSERT_EQ(free_count_before, free_count_mid);
        size_t verify_index = 0;
        while (verify_index < inline_vector.size())
        {
            FT_ASSERT_EQ(static_cast<int>(verify_index), inline_vector[verify_index]);
            ++verify_index;
        }
        FT_ASSERT_EQ(inline_vector.capacity(), inline_capacity);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, inline_vector.destroy());
    }
    ft_size_t allocation_count_after = 0;
    ft_size_t free_count_after = 0;
    cma_get_stats(&allocation_count_after, &free_count_after);
    FT_ASSERT_EQ(allocation_count_before, allocation_count_after);
    FT_ASSERT_EQ(free_count_before, free_count_after);
    return (1);
}

FT_TEST(test_ft_vector_reuses_requested_capacity_and_releases_unused_storage)
{
    ft_size_t allocations_before = 0U;
    ft_size_t frees_before = 0U;
    cma_get_stats(&allocations_before, &frees_before);
    {
        ft_vector<uint32_t> unused_vector(64U);
        ft_vector<uint32_t> values(64U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
        FT_ASSERT(values.capacity() >= 64U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(42U));
        FT_ASSERT_EQ(42U, values[0]);
    }
    ft_size_t allocations_after = 0U;
    ft_size_t frees_after = 0U;
    cma_get_stats(&allocations_after, &frees_after);
    FT_ASSERT_EQ(2U, allocations_after - allocations_before);
    FT_ASSERT_EQ(2U, frees_after - frees_before);
    return (1);
}

FT_TEST(test_ft_vector_reserve_preserves_trivial_elements_across_heap_growth)
{
    ft_vector<uint64_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    ft_size_t index = 0U;
    while (index < 65U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(index * 17U));
        ++index;
    }
    const ft_size_t capacity = values.capacity();
    values.reserve(FT_SYSTEM_SIZE_MAX / sizeof(uint64_t) + 1U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, values.get_error());
    FT_ASSERT_EQ(capacity, values.capacity());
    FT_ASSERT_EQ(65U, values.size());
    index = 0U;
    while (index < values.size())
    {
        FT_ASSERT_EQ(index * 17U, values[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_ft_vector_append_keeps_aliased_ranges_valid_across_growth)
{
    constexpr uint32_t VALUES[] = {3U, 1U, 4U, 1U, 5U, 9U};
    ft_vector<uint32_t> vector;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector.append(VALUES, 6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector.append(vector.begin() + 1U, 6U - 1U));
    FT_ASSERT_EQ(11U, vector.size());
    FT_ASSERT_EQ(1U, vector[6]);
    FT_ASSERT_EQ(9U, vector[10]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector.append(vector.begin() + 5U, 6U));
    FT_ASSERT_EQ(17U, vector.size());
    FT_ASSERT_EQ(9U, vector[11]);
    FT_ASSERT_EQ(9U, vector[16]);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, vector.append(vector.begin() + 16U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, vector.append(ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, vector.append(VALUES, FT_SYSTEM_SIZE_MAX));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector.append(ft_nullptr, 0U));
    FT_ASSERT_EQ(17U, vector.size());
    return (1);
}

FT_TEST(test_ft_vector_push_back_keeps_aliased_scalar_on_growth_and_retry)
{
    ft_vector<uint64_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    const ft_size_t capacity = values.capacity();
    FT_ASSERT(capacity > 0U);
    while (values.size() < capacity)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(values.size() + 1U));
    const uint64_t &source = values[capacity - 1U];
    cma_set_alloc_limit(1U);
    const int32_t error = values.push_back(source);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(capacity, values.size());
    FT_ASSERT_EQ(capacity, source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(source));
    FT_ASSERT_EQ(capacity + 1U, values.size());
    FT_ASSERT_EQ(capacity, values[capacity]);
    FT_ASSERT_EQ(capacity, values[capacity - 1U]);
    return (1);
}

FT_TEST(test_ft_vector_push_back_rebases_string_copy_and_move_on_growth)
{
    constexpr const char *FIRST = "First value with independent heap-backed string storage";
    constexpr const char *SECOND = "Second value with independent heap-backed string storage";
    ft_vector<ft_string> values;
    ft_string word;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, word.initialize());
    values.reserve(6U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, word.assign(FIRST, ft_strlen_size_t(FIRST)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(word));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, word.assign(SECOND, ft_strlen_size_t(SECOND)));
    const ft_size_t copy_capacity = values.capacity();
    while (values.size() < copy_capacity)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(word));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(values[0U]));
    FT_ASSERT_EQ(copy_capacity + 1U, values.size());
    FT_ASSERT_STR_EQ(FIRST, values[0U].c_str());
    FT_ASSERT_STR_EQ(FIRST, values[copy_capacity].c_str());
    const ft_size_t move_capacity = values.capacity();
    while (values.size() < move_capacity)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(word));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(ft_move(values[0U])));
    FT_ASSERT_EQ(move_capacity + 1U, values.size());
    FT_ASSERT_STR_EQ("", values[0U].c_str());
    FT_ASSERT_STR_EQ(SECOND, values[1U].c_str());
    FT_ASSERT_STR_EQ(FIRST, values[copy_capacity].c_str());
    FT_ASSERT_STR_EQ(FIRST, values[move_capacity].c_str());
    return (1);
}

FT_TEST(test_ft_vector_insert_rebases_scalar_source_after_shifts_and_growth)
{
    constexpr uint64_t ORIGINAL[] = {0U, 1U, 2U, 3U, 4U, 5U};
    constexpr uint64_t SHIFTED[] = {0U, 4U, 1U, 2U, 3U, 4U, 5U};
    ft_vector<uint64_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.append(ORIGINAL, 6U));
    const auto *inserted = values.insert(values.begin() + 1U, values[4U]);
    FT_ASSERT_EQ(values.begin() + 1U, inserted);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.get_error());
    FT_ASSERT_EQ(7U, values.size());
    FT_ASSERT_EQ(0, ft_memcmp(values.begin(), SHIFTED, sizeof(SHIFTED)));

    values.reserve(20U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.get_error());
    const ft_size_t capacity = values.capacity();
    while (values.size() < capacity)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(values.size()));
    cma_set_alloc_limit(1U);
    const auto *failed = values.insert(values.begin(), values[capacity - 1U]);
    const int32_t error = values.get_error();
    cma_set_alloc_limit(0U);

    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(values.end(), failed);
    FT_ASSERT_EQ(capacity, values.size());
    FT_ASSERT_EQ(0, ft_memcmp(values.begin(), SHIFTED, sizeof(SHIFTED)));
    inserted = values.insert(values.begin(), values[capacity - 1U]);
    FT_ASSERT_EQ(values.begin(), inserted);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.get_error());
    FT_ASSERT_EQ(capacity + 1U, values.size());
    FT_ASSERT_EQ(capacity - 1U, values[0U]);
    FT_ASSERT_EQ(0, ft_memcmp(values.begin() + 1U, SHIFTED, sizeof(SHIFTED)));
    FT_ASSERT_EQ(capacity - 1U, values[capacity]);
    return (1);
}

FT_TEST(test_ft_vector_insert_rebases_string_sources_on_both_sides)
{
    constexpr const char *FIRST = "First value with independent heap-backed string storage";
    constexpr const char *SECOND = "Second value with independent heap-backed string storage";
    ft_vector<ft_string> values;
    ft_string word;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, word.initialize());
    values.reserve(8U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, word.assign(FIRST, ft_strlen_size_t(FIRST)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(word));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, word.assign(SECOND, ft_strlen_size_t(SECOND)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(word));

    const auto *inserted = values.insert(values.begin(), values[1U]);
    FT_ASSERT_EQ(values.begin(), inserted);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.get_error());
    FT_ASSERT_STR_EQ(SECOND, values[0U].c_str());
    FT_ASSERT_STR_EQ(FIRST, values[1U].c_str());
    FT_ASSERT_STR_EQ(SECOND, values[2U].c_str());
    const ft_size_t capacity = values.capacity();
    while (values.size() < capacity)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(word));

    inserted = values.insert(values.begin() + 3U, values[1U]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.get_error());
    FT_ASSERT_EQ(capacity + 1U, values.size());
    FT_ASSERT_EQ(values.begin() + 3U, inserted);
    FT_ASSERT_STR_EQ(FIRST, values[1U].c_str());
    FT_ASSERT_STR_EQ(FIRST, inserted->c_str());
    FT_ASSERT_STR_EQ(SECOND, values[4U].c_str());
    return (1);
}

FT_TEST(test_ft_vector_scalar_erase_preserves_order_iterators_and_capacity)
{
    constexpr ft_size_t COUNTS[] = {4U, 20U};
    ft_size_t fixture = 0U;
    while (fixture < sizeof(COUNTS) / sizeof(COUNTS[0]))
    {
        uint32_t objects[20]{};
        ft_vector<uint32_t *> values;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.enable_thread_safety());
        const ft_size_t count = COUNTS[fixture];
        ft_size_t index = 0U;
        while (index < count)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(&objects[index]));
            ++index;
        }
        const ft_size_t capacity = values.capacity();
        const ft_size_t middle = count / 2U;
        cma_set_alloc_limit(1U);
        auto *next = values.erase(values.begin());
        const ft_bool front_matches = next == values.begin() && next != values.end()
            && *next == &objects[1];
        const int32_t middle_result = values.erase_at(middle - 1U);
        next = values.erase(values.end() - 1U);
        const ft_bool tail_matches = next == values.end();
        const int32_t invalid_result = values.erase_at(values.size());
        cma_set_alloc_limit(0U);

        FT_ASSERT_EQ(FT_TRUE, front_matches);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, middle_result);
        FT_ASSERT_EQ(FT_TRUE, tail_matches);
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, invalid_result);
        FT_ASSERT_EQ(count - 3U, values.size());
        FT_ASSERT_EQ(capacity, values.capacity());
        FT_ASSERT_EQ(FT_TRUE, values.is_thread_safe());
        ft_size_t expected = 1U;
        index = 0U;
        while (expected < count - 1U)
        {
            if (expected != middle)
            {
                FT_ASSERT_EQ(&objects[expected], values[index]);
                ++index;
            }
            ++expected;
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, values.destroy());
        ++fixture;
    }
    return (1);
}

FT_TEST(test_ft_vector_move_method_transfers_elements_and_thread_safety)
{
    ft_vector<int> source_vector;
    ft_vector<int> destination_vector;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_vector.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_vector.push_back(10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_vector.push_back(20));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source_vector.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_vector.move(source_vector));
    FT_ASSERT_EQ(2U, destination_vector.size());
    FT_ASSERT_EQ(10, destination_vector[0]);
    FT_ASSERT_EQ(20, destination_vector[1]);
    FT_ASSERT_EQ(FT_TRUE, destination_vector.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source_vector.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination_vector.destroy());
    return (1);
}

FT_TEST(test_ft_vector_error_queries_follow_lifecycle_contract)
{
    ft_vector<int> vector_value;

    g_vector_get_error_returned = FT_FALSE;
    g_vector_get_error_result = FT_ERR_SUCCESS;
    g_vector_get_error_str_returned = FT_FALSE;
    g_vector_get_error_str_result = ft_nullptr;
    FT_ASSERT_EQ(1, vector_expect_sigabrt(
        vector_get_error_uninitialised_operation));
    FT_ASSERT_EQ(FT_FALSE, g_vector_get_error_returned);
    FT_ASSERT_EQ(1, vector_expect_sigabrt(
        vector_get_error_str_uninitialised_operation));
    FT_ASSERT_EQ(FT_FALSE, g_vector_get_error_str_returned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector_value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector_value.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector_value.get_error());
    FT_ASSERT_EQ(0, ft_strcmp(vector_value.get_error_str(),
        ft_strerror(FT_ERR_SUCCESS)));
    return (1);
}
